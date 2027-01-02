/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	The Battle for Middle-earth(tm)
**	Copyright 2025 Electronic Arts Inc.
**	Copyright 2026 Stephan Vedder
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "_Apt.h"
#include "AptCharacter/AptCharacter.h"
#include "MainInline.h"
#include "_AptFileConvert.h"

// This follows what AptCharacterAnimation::Fixup, AptMovie::resolve and
// AptActionInterpreter::_parseStream resolve. Who adds a pointer to a structure of the files
// has to add it here as well.

namespace
{

// The structures in the actions are aligned to the size of a pointer.
const size_t FILE_ALIGNMENT = 4;
const size_t ALIGNMENT = sizeof(void *);

// Values of 32 bits instead of pointers that are only known later.
const int FUNCTION_POOL_ITEMS = 0x98765432;
const uint32_t FUNCTION_POOL_ARRAY = 0x12345678;

inline size_t AlignUp(size_t nValue, size_t nAlignment)
{
    return (nValue + nAlignment - 1) & ~(nAlignment - 1);
}

// The value of a pointer slot that is not resolved yet.
template <class T>
inline void SetSlot(T *&pSlot, size_t nValue)
{
    pSlot = reinterpret_cast<T *>(static_cast<uintptr_t>(nValue));
}

// Reads the fields of a 32-bit structure one after the other.
class Reader
{
public:
    Reader(const unsigned char *pBase, size_t nOffset) : mpBase(pBase), mnOffset(nOffset) {}

    template <class T>
    void Read(T &value)
    {
        memcpy(&value, mpBase + mnOffset, sizeof(T));
        mnOffset += sizeof(T);
    }

    template <class T>
    T Read()
    {
        T value;
        Read(value);
        return value;
    }

    uint32_t ReadSlot() { return Read<uint32_t>(); }

    void Align() { mnOffset = AlignUp(mnOffset, FILE_ALIGNMENT); }
    size_t GetOffset() const { return mnOffset; }

private:
    const unsigned char *mpBase;
    size_t mnOffset;
};

class Converter
{
public:
    Converter(const unsigned char *pSource, AptFileImage &target) : mpSource(pSource), mTarget(target), mbFailed(false) {}

    size_t ConvertMainCharacter(uint32_t nOffset);
    bool HasFailed() const { return mbFailed; }

private:
    Reader ReadAt(size_t nOffset) const { return Reader(mpSource, nOffset); }

    // Every call of Allocate invalidates the pointers that At returned before.
    template <class T>
    T *At(size_t nOffset) { return reinterpret_cast<T *>(&mTarget[nOffset]); }

    size_t Allocate(size_t nSize, size_t nAlignment = ALIGNMENT);
    size_t Copy(uint32_t nOffset, size_t nSize, size_t nAlignment);
    size_t CopyString(uint32_t nOffset);
    size_t ConvertSlots(uint32_t nOffset, int nSlots);

    size_t ConvertCharacter(uint32_t nOffset);
    void ConvertButton(Reader &reader, size_t nCharacter);
    void ConvertStaticText(Reader &reader, size_t nCharacter);
    AptMovie ConvertMovie(Reader &reader);
    size_t ConvertControl(uint32_t nOffset);
    size_t ConvertEventActions(uint32_t nOffset);
    size_t ConvertActions(uint32_t nOffset);

    void Fail(const char *szReason);

    const unsigned char *mpSource;
    AptFileImage &mTarget;
    bool mbFailed;
};

// A stream of actions in the new layout. Its structures have other sizes than in the file, so
// every distance in the stream changes. They are put in at the end, when all places are known.
class ActionWriter
{
public:
    void AddPlace(size_t nOld) { mPlaces.push_back(Place(nOld, mData.size())); }

    template <class T>
    void Write(const T &value) { WriteBytes(&value, sizeof(T)); }

    void WriteBytes(const void *pData, size_t nSize)
    {
        const unsigned char *pBytes = static_cast<const unsigned char *>(pData);
        mData.insert(mData.end(), pBytes, pBytes + nSize);
    }

    // Returns where the structure is.
    template <class T>
    size_t WriteAligned(const T &value)
    {
        mData.resize(AlignUp(mData.size(), ALIGNMENT));
        size_t nOffset = mData.size();
        Write(value);
        return nOffset;
    }

    // The field at nField has the distance between two places in the file.
    void AddDistance(size_t nField, size_t nFieldSize, size_t nOldFrom, size_t nOldTo)
    {
        Distance distance = { nField, nFieldSize, nOldFrom, nOldTo };
        mDistances.push_back(distance);
    }

    // pSource is the file, which the old places are offsets in.
    bool SetDistances(const unsigned char *pSource)
    {
        for (size_t i = 0; i < mDistances.size(); i++)
        {
            const Distance &distance = mDistances[i];
            size_t nFrom, nTo;
            if (!FindPlace(distance.nOldFrom, &nFrom))
            {
                return false;
            }
            if (!FindPlace(distance.nOldTo, &nTo))
            {
                // The main menu of the Edain mod has a branch to a zero byte behind its actions.
                // The original reads that as AptActionEnd, so it leads to the end of the actions.
                if (pSource[distance.nOldTo] != AptActionEnd)
                {
                    return false;
                }
                // The last place is behind the end, the one before it is the end.
                nTo = mPlaces[mPlaces.size() - 2].nNew;
            }

            // The size is that of an int or of a pointer.
            intptr_t nDistance = static_cast<intptr_t>(nTo) - static_cast<intptr_t>(nFrom);
            int32_t nShortDistance = static_cast<int32_t>(nDistance);
            const void *pDistance = &nDistance;
            if (distance.nFieldSize == sizeof(nShortDistance))
            {
                pDistance = &nShortDistance;
            }
            memcpy(&mData[distance.nField], pDistance, distance.nFieldSize);
        }
        return true;
    }

    const AptFileImage &GetData() const { return mData; }

private:
    struct Place
    {
        Place(size_t old, size_t now) : nOld(old), nNew(now) {}
        size_t nOld;
        size_t nNew;
    };

    struct Distance
    {
        size_t nField;
        size_t nFieldSize;
        size_t nOldFrom;
        size_t nOldTo;
    };

    // The places are added in the order of the file.
    bool FindPlace(size_t nOld, size_t *pnNew) const
    {
        size_t nFirst = 0;
        size_t nEnd = mPlaces.size();
        while (nFirst < nEnd)
        {
            size_t nMiddle = (nFirst + nEnd) / 2;
            if (mPlaces[nMiddle].nOld < nOld)
            {
                nFirst = nMiddle + 1;
            }
            else
            {
                nEnd = nMiddle;
            }
        }
        if (nFirst == mPlaces.size() || mPlaces[nFirst].nOld != nOld)
        {
            return false;
        }
        *pnNew = mPlaces[nFirst].nNew;
        return true;
    }

    AptFileImage mData;
    std::vector<Place> mPlaces;
    std::vector<Distance> mDistances;
};

void Converter::Fail(const char *szReason)
{
    if (!mbFailed)
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_WARNING_LVL, "AptFileConvert: %s\n", szReason);
    }
    mbFailed = true;
}

// Appends zeroed memory and returns its offset.
size_t Converter::Allocate(size_t nSize, size_t nAlignment)
{
    size_t nOffset = AlignUp(mTarget.size(), nAlignment);
    mTarget.resize(nOffset + nSize);
    return nOffset;
}

// For data that is the same in both layouts.
size_t Converter::Copy(uint32_t nOffset, size_t nSize, size_t nAlignment)
{
    if (nOffset == 0 || nSize == 0)
    {
        return 0;
    }
    size_t nNew = Allocate(nSize, nAlignment);
    memcpy(&mTarget[nNew], mpSource + nOffset, nSize);
    return nNew;
}

size_t Converter::CopyString(uint32_t nOffset)
{
    if (nOffset == 0)
    {
        return 0;
    }
    return Copy(nOffset, strlen(reinterpret_cast<const char *>(mpSource + nOffset)) + 1, 1);
}

// An array of numbers in place of pointers.
size_t Converter::ConvertSlots(uint32_t nOffset, int nSlots)
{
    if (nOffset == 0)
    {
        return 0;
    }
    size_t nNew = Allocate(nSlots * sizeof(void *));
    Reader reader = ReadAt(nOffset);
    for (int i = 0; i < nSlots; i++)
    {
        SetSlot(At<void *>(nNew)[i], reader.ReadSlot());
    }
    return nNew;
}

size_t Converter::ConvertActions(uint32_t nOffset)
{
    if (nOffset == 0)
    {
        return 0;
    }

    ActionWriter writer;
    Reader reader = ReadAt(nOffset);
    unsigned char nAction;

    do
    {
        writer.AddPlace(reader.GetOffset());
        reader.Read(nAction);
        writer.Write(nAction);

        switch (nAction)
        {
            // These have their operand directly behind them.
            case AptActionDictCallFuncPop:
            case AptActionDictCallFuncSetVar:
            case AptActionDictCallMethodPop:
            case AptActionDictCallMethodSetVar:
            case AptActionPushByte:
            case AptActionStringDictByteGetVar:
            case AptActionStringDictByteGetMember:
            case AptActionPushStringDictByte:
            case AptActionPushRegister:
                writer.Write(reader.Read<uint8_t>());
                break;

            case AptActionPushWord:
            case AptActionPushStringDictWord:
                writer.Write(reader.Read<uint16_t>());
                break;

            case AptActionPushDWord:
            case AptActionPushFloat:
            case AptActionTraceStart:
                writer.Write(reader.Read<uint32_t>());
                break;

            // The others have a structure.
            case AptActionGotoFrame:
            case AptActionGotoFrame2:
            case AptActionStoreRegister:
                reader.Align();
                writer.WriteAligned(reader.Read<int32_t>());
                break;

            case AptActionPushString:
            case AptActionPushStringGetVar:
            case AptActionPushStringGetMember:
            case AptActionPushStringSetVar:
            case AptActionPushStringSetMember:
            case AptActionSetTarget:
            case AptActionGotoLabel:
                reader.Align();
                writer.WriteAligned<uintptr_t>(CopyString(reader.ReadSlot()));
                break;

            case AptActionGetUrl:
            {
                reader.Align();
                AptAction_GetUrl getUrl = {};
                SetSlot(getUrl.szUrl, CopyString(reader.ReadSlot()));
                SetSlot(getUrl.szWin, CopyString(reader.ReadSlot()));
                writer.WriteAligned(getUrl);
                break;
            }

            case AptActionPush:
            case AptActionDefineDictionary:
            {
                reader.Align();
                AptAction_Push push = {};
                reader.Read(push.items.nItems);
                SetSlot(push.items.apItems, ConvertSlots(reader.ReadSlot(), push.items.nItems));
                writer.WriteAligned(push);
                break;
            }

            case AptActionBranchIfTrue:
            case AptActionBranchAlways:
            case AptActionBranchIfFalse:
            {
                reader.Align();
                int32_t nDelta = reader.Read<int32_t>();
                size_t nField = writer.WriteAligned(nDelta);
                writer.AddDistance(nField, sizeof(nDelta), reader.GetOffset(), reader.GetOffset() + nDelta);
                break;
            }

            case AptActionWith:
            {
                reader.Align();
                int32_t nDelta = reader.Read<int32_t>();
                size_t nField = writer.WriteAligned<intptr_t>(nDelta);
                writer.AddDistance(nField, sizeof(intptr_t), reader.GetOffset(), reader.GetOffset() + nDelta);
                break;
            }

            case AptActionDefineFunction:
            {
                reader.Align();
                AptAction_DefineFunction function = {};
                SetSlot(function.szName, CopyString(reader.ReadSlot()));
                reader.Read(function.nParams);
                uint32_t nOldParams = reader.ReadSlot();
                reader.Read(function.nCodeSize);
                reader.ReadSlot();
                reader.ReadSlot();
                function.constantPool.nItems = FUNCTION_POOL_ITEMS;
                SetSlot(function.constantPool.apItems, FUNCTION_POOL_ARRAY);

                if (nOldParams != 0)
                {
                    size_t nParams = Allocate(function.nParams * sizeof(char *));
                    Reader params = ReadAt(nOldParams);
                    for (int i = 0; i < function.nParams; i++)
                    {
                        size_t nName = CopyString(params.ReadSlot());
                        SetSlot(At<char *>(nParams)[i], nName);
                    }
                    SetSlot(function.aszParams, nParams);
                }

                size_t nField = writer.WriteAligned(function) + offsetof(AptAction_DefineFunction, nCodeSize);
                writer.AddDistance(nField, sizeof(int), reader.GetOffset(), reader.GetOffset() + function.nCodeSize);
                break;
            }

            case AptActionDefineFunction2:
            {
                reader.Align();
                AptAction_DefineFunction2 function = {};
                SetSlot(function.szName, CopyString(reader.ReadSlot()));
                reader.Read(function.nParams);
                reader.Read(function.nRegisterCount);
                reader.Read(function.nFlags);
                uint32_t nOldParams = reader.ReadSlot();
                reader.Read(function.nCodeSize);
                reader.ReadSlot();
                reader.ReadSlot();
                function.constantPool.nItems = FUNCTION_POOL_ITEMS;
                SetSlot(function.constantPool.apItems, FUNCTION_POOL_ARRAY);

                if (nOldParams != 0)
                {
                    size_t nParams = Allocate(function.nParams * sizeof(AptRegisterParam));
                    Reader params = ReadAt(nOldParams);
                    for (int i = 0; i < function.nParams; i++)
                    {
                        uint32_t nRegister = params.Read<uint32_t>();
                        size_t nName = CopyString(params.ReadSlot());
                        AptRegisterParam &param = At<AptRegisterParam>(nParams)[i];
                        param.nRegister = nRegister;
                        SetSlot(param.szParamName, nName);
                    }
                    SetSlot(function.aszParams, nParams);
                }

                size_t nField = writer.WriteAligned(function) + offsetof(AptAction_DefineFunction2, nCodeSize);
                writer.AddDistance(nField, sizeof(int), reader.GetOffset(), reader.GetOffset() + function.nCodeSize);
                break;
            }

            case AptActionTry:
            {
                // The sizes of the three blocks, four bytes of flags and the name of the caught variable
                reader.Align();
                uint32_t aSizes[3];
                reader.Read(aSizes);
                uint32_t nFlags = reader.Read<uint32_t>();
                uint32_t nOldName = reader.ReadSlot();

                // The name is not valid if the object is caught in a register.
                bool bHasName = (nFlags & TCFB_PutCaughtObjectInRegister) == 0;
                size_t nName = bHasName ? CopyString(nOldName) : nOldName;

                size_t nField = writer.WriteAligned(aSizes);
                writer.Write(nFlags);
                writer.Write<uintptr_t>(nName);

                size_t nFrom = reader.GetOffset();
                for (int i = 0; i < 3; i++)
                {
                    writer.AddDistance(nField + i * sizeof(uint32_t), sizeof(uint32_t), nFrom, nFrom + aSizes[i]);
                    nFrom += aSizes[i];
                }
                break;
            }

            default:
                if (nAction >= LastAptAction)
                {
                    Fail("unknown action");
                }
                break;
        }

        // Distances are counted from behind the structures, which is the next action.
    }
    while (nAction != AptActionEnd && !mbFailed);

    writer.AddPlace(reader.GetOffset());

    if (!mbFailed && !writer.SetDistances(mpSource))
    {
        Fail("a branch does not lead to an action");
    }

    const AptFileImage &data = writer.GetData();
    size_t nNew = Allocate(data.size());
    memcpy(&mTarget[nNew], &data[0], data.size());
    return nNew;
}

size_t Converter::ConvertEventActions(uint32_t nOffset)
{
    if (nOffset == 0)
    {
        return 0;
    }

    Reader reader = ReadAt(nOffset);
    int nEvents = reader.Read<int>();
    Reader events = ReadAt(reader.ReadSlot());

    size_t nNew = Allocate(sizeof(AptEventActionSet));
    size_t nNewEvents = Allocate(nEvents * sizeof(AptEventActionBlock));
    At<AptEventActionSet>(nNew)->nEventActions = nEvents;
    SetSlot(At<AptEventActionSet>(nNew)->aEventActions, nNewEvents);

    for (int i = 0; i < nEvents; i++)
    {
        int nTriggers = events.Read<int>();
        int nKeyCode = events.Read<int>();
        size_t nActions = ConvertActions(events.ReadSlot());

        AptEventActionBlock &event = At<AptEventActionBlock>(nNewEvents)[i];
        event.nTriggers = nTriggers;
        event.nKeyCode = nKeyCode;
        SetSlot(event.actions.aActionStream, nActions);
    }
    return nNew;
}

size_t Converter::ConvertControl(uint32_t nOffset)
{
    Reader reader = ReadAt(nOffset);
    AptControl control = {};
    reader.Read(control.eType);

    switch (control.eType)
    {
        case AptControlType_DoAction:
            SetSlot(control.action.actions.aActionStream, ConvertActions(reader.ReadSlot()));
            break;

        case AptControlType_DoInitAction:
            reader.Read(control.initAction.nSpriteID);
            SetSlot(control.initAction.actions.aActionStream, ConvertActions(reader.ReadSlot()));
            break;

        case AptControlType_FrameLabel:
            SetSlot(control.frameLabel.szLabel, CopyString(reader.ReadSlot()));
            break;

        case AptControlType_PlaceObject2:
        {
            AptControlPlaceObject2 &place = control.placeObject2;
            reader.Read(place.eFlags);
            reader.Read(place.nDepth);
            reader.Read(place.nCharacterID);
            reader.Read(place.matrix);
            reader.Read(place.ncxform);
            reader.Read(place.fRatio);
            SetSlot(place.szName, CopyString(reader.ReadSlot()));
            reader.Read(place.nClipDepth);
            SetSlot(place.pActions, ConvertEventActions(reader.ReadSlot()));
            break;
        }

        case AptControlType_RemoveObject2:
            reader.Read(control.removeObject2.nDepth);
            break;

        case AptControlType_BackgroundColour:
            reader.Read(control.backgroundColour.nColour);
            break;

        case AptControlType_StartSound:
            reader.Read(control.startSound.nID);
            break;

        case AptControlType_StartSoundStream:
            reader.Read(control.startSoundStream.nID);
            break;

        default:
            Fail("unknown control");
            break;
    }

    size_t nNew = Allocate(sizeof(AptControl));
    *At<AptControl>(nNew) = control;
    return nNew;
}

AptMovie Converter::ConvertMovie(Reader &reader)
{
    AptMovie movie = {};
    reader.Read(movie.nFrames);
    uint32_t nOldFrames = reader.ReadSlot();
    reader.ReadSlot();      // phLabels, which is made when the movie is resolved

    Reader frames = ReadAt(nOldFrames);
    size_t nFrames = Allocate(movie.nFrames * sizeof(AptFrame));
    SetSlot(movie.aFrames, nFrames);

    for (int i = 0; i < movie.nFrames && !mbFailed; i++)
    {
        int nControls = frames.Read<int>();
        Reader controls = ReadAt(frames.ReadSlot());

        size_t nNewControls = Allocate(nControls * sizeof(AptControl *));
        At<AptFrame>(nFrames)[i].nControls = nControls;
        SetSlot(At<AptFrame>(nFrames)[i].apControls, nNewControls);

        for (int j = 0; j < nControls && !mbFailed; j++)
        {
            size_t nControl = ConvertControl(controls.ReadSlot());
            SetSlot(At<AptControl *>(nNewControls)[j], nControl);
        }
    }
    return movie;
}

void Converter::ConvertButton(Reader &reader, size_t nCharacter)
{
    AptCharacterButton button = {};
    reader.Read(button.bIsMenu);
    reader.Read(button.mHitTestBoundingRect);
    reader.Read(button.mHitTestTriangles);
    reader.Read(button.mHitTestVertexCount);
    SetSlot(button.mHitTestVertexTable, Copy(reader.ReadSlot(), button.mHitTestVertexCount * 2 * sizeof(float), ALIGNMENT));
    SetSlot(button.mHitTestIndexTable, Copy(reader.ReadSlot(), button.mHitTestTriangles * 3 * sizeof(short), ALIGNMENT));

    reader.Read(button.nButtonRecords);
    Reader oldRecords = ReadAt(reader.ReadSlot());
    size_t nRecords = Allocate(button.nButtonRecords * sizeof(AptCharacterButtonRecord));
    SetSlot(button.aButtonRecords, nRecords);
    for (int i = 0; i < button.nButtonRecords; i++)
    {
        AptCharacterButtonRecord &record = At<AptCharacterButtonRecord>(nRecords)[i];
        oldRecords.Read(record.eStates);
        SetSlot(record.pCharacter, oldRecords.ReadSlot());      // the number of the character
        oldRecords.Read(record.nLayer);
        oldRecords.Read(record.matrix);
        oldRecords.Read(record.cxform);
    }

    reader.Read(button.nActionConditions);
    Reader oldConditions = ReadAt(reader.ReadSlot());
    size_t nConditions = Allocate(button.nActionConditions * sizeof(AptActionConditionBlock));
    SetSlot(button.aActionConditions, nConditions);
    for (int i = 0; i < button.nActionConditions; i++)
    {
        int nCondition = oldConditions.Read<int>();
        size_t nActions = ConvertActions(oldConditions.ReadSlot());

        AptActionConditionBlock &condition = At<AptActionConditionBlock>(nConditions)[i];
        condition.nConditions = nCondition;
        SetSlot(condition.actions.aActionStream, nActions);
    }

    // The sounds are numbers of characters.
    SetSlot(button.pButtonSound, ConvertSlots(reader.ReadSlot(), sizeof(AptCharacterButtonSound) / sizeof(AptCharacter *)));

    At<AptCharacter>(nCharacter)->button = button;
}

void Converter::ConvertStaticText(Reader &reader, size_t nCharacter)
{
    AptCharacterStaticText text = {};
    reader.Read(text.rBounds);
    reader.Read(text.matrix);
    reader.Read(text.nFontRecords);

    Reader oldRecords = ReadAt(reader.ReadSlot());
    size_t nRecords = Allocate(text.nFontRecords * sizeof(AptCharacterStaticTextRecords));
    SetSlot(text.aRecords, nRecords);
    for (int i = 0; i < text.nFontRecords; i++)
    {
        AptCharacterStaticTextRecords record = {};
        oldRecords.Read(record.nFontID);
        oldRecords.Read(record.cxform);
        oldRecords.Read(record.fXOffset);
        oldRecords.Read(record.fYOffset);
        oldRecords.Read(record.fScale);
        oldRecords.Read(record.nGlyphs);
        SetSlot(record.aGlyphs, Copy(oldRecords.ReadSlot(), record.nGlyphs * sizeof(AptCharacterGlyphEntry), ALIGNMENT));
        At<AptCharacterStaticTextRecords>(nRecords)[i] = record;
    }

    At<AptCharacter>(nCharacter)->statictext = text;
}

size_t Converter::ConvertCharacter(uint32_t nOffset)
{
    size_t nNew = Allocate(sizeof(AptCharacter));
    Reader reader = ReadAt(nOffset);

    AptCharacterType eType = reader.Read<AptCharacterType>();
    At<AptCharacter>(nNew)->eType = eType;
    SetSlot(At<AptCharacter>(nNew)->pParentAnim, reader.ReadSlot());

    switch (eType)
    {
        case AptCharacterType_Shape:
        {
            AptCharacterShape &shape = At<AptCharacter>(nNew)->shape;
            reader.Read(shape.rBounds);
            SetSlot(shape.pRenderUnit, reader.ReadSlot());      // the number of the shape
            break;
        }

        case AptCharacterType_Text:
        {
            AptCharacterText text = {};
            reader.Read(text.rBounds);
            reader.Read(text.nFontID);
            reader.Read(text.eAlignment);
            reader.Read(text.nColour);
            reader.Read(text.fFontHeight);
            reader.Read(text.bReadOnly);
            reader.Read(text.bMultiLine);
            reader.Read(text.bWordWrap);
            SetSlot(text.szInitialText, CopyString(reader.ReadSlot()));
            SetSlot(text.szVariable, CopyString(reader.ReadSlot()));
            At<AptCharacter>(nNew)->text = text;
            break;
        }

        case AptCharacterType_Font:
        {
            AptCharacterFont font = {};
            SetSlot(font.szName, CopyString(reader.ReadSlot()));
            reader.Read(font.nGlyphs);
            SetSlot(font.apGlyphs, ConvertSlots(reader.ReadSlot(), font.nGlyphs));      // numbers of characters
            At<AptCharacter>(nNew)->font = font;
            break;
        }

        case AptCharacterType_Button:
            ConvertButton(reader, nNew);
            break;

        case AptCharacterType_Sprite:
        {
            AptMovie movie = ConvertMovie(reader);
            At<AptCharacter>(nNew)->sprite.movie = movie;
            break;
        }

        // The numbers of the sound, of the bitmap and of the two shapes
        case AptCharacterType_Sound:
            SetSlot(At<AptCharacter>(nNew)->sound.zID, reader.ReadSlot());
            break;

        case AptCharacterType_Bitmap:
            SetSlot(At<AptCharacter>(nNew)->bitmap.zID, reader.ReadSlot());
            break;

        case AptCharacterType_Morph:
            SetSlot(At<AptCharacter>(nNew)->morph.pStartCharacter, reader.ReadSlot());
            SetSlot(At<AptCharacter>(nNew)->morph.pEndCharacter, reader.ReadSlot());
            break;

        case AptCharacterType_StaticText:
            ConvertStaticText(reader, nNew);
            break;

        case AptCharacterType_None:
        case AptCharacterType_Video:
            break;

        default:
            Fail("unknown character");
            break;
    }
    return nNew;
}

// The movie itself, which has all other characters.
size_t Converter::ConvertMainCharacter(uint32_t nOffset)
{
    Reader reader = ReadAt(nOffset);
    AptCharacterType eType = reader.Read<AptCharacterType>();
    if (eType != AptCharacterType_Animation)
    {
        Fail("the main character is not an animation");
        return 0;
    }
    uint32_t nParent = reader.ReadSlot();

    size_t nNew = Allocate(sizeof(AptCharacter));

    AptCharacterAnimation animation = {};
    animation.movie = ConvertMovie(reader);

    reader.Read(animation.nCharacters);
    Reader oldCharacters = ReadAt(reader.ReadSlot());
    size_t nCharacters = Allocate(animation.nCharacters * sizeof(AptCharacter *));
    SetSlot(animation.apCharacters, nCharacters);
    for (int i = 0; i < animation.nCharacters && !mbFailed; i++)
    {
        // The first character is the movie. Those that are imported are 0.
        uint32_t nOldCharacter = oldCharacters.ReadSlot();
        size_t nCharacter = 0;
        if (nOldCharacter == nOffset)
        {
            nCharacter = nNew;
        }
        else if (nOldCharacter != 0)
        {
            nCharacter = ConvertCharacter(nOldCharacter);
        }
        SetSlot(At<AptCharacter *>(nCharacters)[i], nCharacter);
    }

    reader.Read(animation.nWidth);
    reader.Read(animation.nHeight);
    reader.Read(animation.nMillisecondsPerFrame);

    reader.Read(animation.nImports);
    Reader oldImports = ReadAt(reader.ReadSlot());
    size_t nImports = Allocate(animation.nImports * sizeof(AptImport));
    SetSlot(animation.aImports, nImports);
    for (int i = 0; i < animation.nImports; i++)
    {
        size_t nFile = CopyString(oldImports.ReadSlot());
        size_t nName = CopyString(oldImports.ReadSlot());
        AptImport &import = At<AptImport>(nImports)[i];
        SetSlot(import.szFile, nFile);
        SetSlot(import.szName, nName);
        oldImports.Read(import.nID);
        oldImports.ReadSlot();      // the imported file, which is set when it is loaded
    }

    reader.Read(animation.nExports);
    Reader oldExports = ReadAt(reader.ReadSlot());
    size_t nExports = Allocate(animation.nExports * sizeof(AptExport));
    SetSlot(animation.aExports, nExports);
    for (int i = 0; i < animation.nExports; i++)
    {
        size_t nName = CopyString(oldExports.ReadSlot());
        AptExport &exported = At<AptExport>(nExports)[i];
        SetSlot(exported.szName, nName);
        oldExports.Read(exported.nID);
    }

    AptCharacter &character = *At<AptCharacter>(nNew);
    character.eType = eType;
    SetSlot(character.pParentAnim, nParent);
    character.animation = animation;
    return nNew;
}

// The constants are AptConstantTable: a type, and a value or the offset of a string.
void ConvertConstants(const unsigned char *pSource, size_t nMainCharacter, AptFileImage &target)
{
    AptConstFile file = {};
    Reader reader(pSource, 0);
    reader.Read(file.aMagic);
    reader.ReadSlot();
    SetSlot(file.pMainCharacter, nMainCharacter);
    reader.Read(file.nConstants);
    Reader constants(pSource, reader.ReadSlot());

    const size_t nTable = AlignUp(sizeof(AptConstFile), ALIGNMENT);
    SetSlot(file.aConstants, nTable);
    target.assign(nTable + file.nConstants * sizeof(AptConstantTable), 0);
    memcpy(&target[0], &file, sizeof(file));

    for (int i = 0; i < file.nConstants; i++)
    {
        AptConstantTable constant = {};
        constants.Read(constant.eType);
        if (constant.eType == AptVFT_StringValue)
        {
            const unsigned char *pString = pSource + constants.ReadSlot();
            size_t nString = target.size();
            target.insert(target.end(), pString, pString + strlen(reinterpret_cast<const char *>(pString)) + 1);
            SetSlot(constant.szString, nString);
        }
        else
        {
            constants.Read(constant.nInteger);
        }
        memcpy(&target[nTable + i * sizeof(AptConstantTable)], &constant, sizeof(constant));
    }
}

} // namespace

bool AptFileConvert(const void *pAptData, const void *pConstFile, AptFileImage *pNewAptData, AptFileImage *pNewConstFile)
{
    const unsigned char *pApt = static_cast<const unsigned char *>(pAptData);
    const unsigned char *pConst = static_cast<const unsigned char *>(pConstFile);

    // The file begins with a tag that has the version of Flash.
    const size_t TAG_SIZE = 16;
    pNewAptData->assign(pApt, pApt + TAG_SIZE);

    // The main character is behind the tag of the other file.
    uint32_t nMainCharacter;
    memcpy(&nMainCharacter, pConst + sizeof(AptConstFile().aMagic), sizeof(nMainCharacter));

    Converter converter(pApt, *pNewAptData);
    size_t nNewMainCharacter = converter.ConvertMainCharacter(nMainCharacter);
    if (converter.HasFailed())
    {
        return false;
    }

    ConvertConstants(pConst, nNewMainCharacter, *pNewConstFile);
    return true;
}
