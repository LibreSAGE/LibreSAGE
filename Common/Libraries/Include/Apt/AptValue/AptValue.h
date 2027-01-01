// (c) 2004 Electronic Arts Inc.

// Defines the building block objects used in apt. This includes the AptValue and the base types
// direcly inheriting from it. It also defined the basic data types needed by AptValue.

#ifndef __APTVALUE_H__
#define __APTVALUE_H__

#include "Apt.h"
#include "AptString/EAString.h"
#include "AptDefine.h"

// these indices are exported from Perl (as noted in comments below). Do not change values used by the exporter!!!
// These values also need to match up with AptValueSizesByVType define from Apt.cpp in order for dogma to work properly.
// Another array tied to these is gVFTNameStrings in Apt.cpp thish is used in debug prints.
enum AptVirtualFunctionTable_Indices
{
    AptVFT_xxx                          =  0,
    AptVFT_StringValue                  =  1, // Used in AptOutput.pm
    AptVFT_Property                     =  2, // Used in AptOutput.pm
    AptVFT_None                         =  3, // Used in AptOutput.pm
    AptVFT_Register                     =  4, // Used in AptOutput.pm
    AptVFT_Boolean                      =  5, // Used in AptOutput.pm
    AptVFT_Float                        =  6, // Used in AptOutput.pm
    AptVFT_Integer                      =  7, // Used in AptOutput.pm
    AptVFT_Lookup                       =  8, // Used in AptOutput.pm
    AptVFT_NativeFunction               =  9,
    AptVFT_FrameStack                   = 10,
    AptVFT_Extern                       = 11, // Used in AptOutput.pm
    AptVFT_CharacterInstHandle          ,    // The Rest can be changed as needed.
    AptVFT_Sound                        ,
    AptVFT_Array                        ,
    AptVFT_Math                         ,
    AptVFT_Key                          ,
    AptVFT_Global                       ,
    AptVFT_ScriptColour                 ,
    AptVFT_Object                       ,
    AptVFT_Prototype                    ,
    AptVFT_Date                         ,
    AptVFT_MovieClip                    ,
    AptVFT_Mouse                        ,
    AptVFT_XmlNode                      ,
    AptVFT_Xml                          ,
    AptVFT_XmlAttributes                ,
    AptVFT_LoadVars                     ,
    AptVFT_TextFormat                   ,
    AptVFT_Extension                    ,
    AptVFT_GlobalExtension              ,
    AptVFT_Stage                        ,
    AptVFT_Error                        ,
    AptVFT_StringObject                 ,
    AptVFT_ScriptFunction1              ,
    AptVFT_ScriptFunction2              ,
    AptVFT_ScriptFunctionByteCodeBlock  ,
    AptVFT_CIHNone                      ,
    AptVFT_ExternalFunction             ,
    AptVFT_NumVFTs
};

// Forward declarations.
class  AptCharacterInst;
class  AptCharacterShapeInst;
class  AptCharacterSpriteInst;
class  AptCharacterTextInst;
class  AptCharacterStaticTextInst;
class  AptCharacterMorphInst;
class  AptCharacterButtonInst;
class  AptCharacterAnimationInst;
class  AptCharacterSpriteInstBase;
class  AptCharacterLevelInst;

struct AptRenderingContext;
struct AptRect;
struct AptDisplayListState;

class AptCIH;
class AptFrameStack;
class AptObject;
class AptNativeHash;
class AptString;
class AptBoolean;
class AptExternalFunction;
class AptNativeFunction;
class AptScriptFunction;
class AptScriptFunctionBase;
class AptLookup;
class AptInteger;
class AptRegister;
class AptFloat;
class AptNativeHash;
class AptArray;
class AptSound;
class AptKey;
class AptMouse;
class AptMathObj;
class AptNone;
class AptCIHNone;
class AptScriptColour;
class AptObject;
class AptPrototype;
class AptDate;
class AptGlobal;
class AptTextFormat;
class AptMovieClip;
class AptXmlNode;
class AptXml;
class AptXmlAttributes;
class AptValueVector;
class AptLoadVars;
class AptStage;

class AptValue
{
public:

    // Public functions. These are the functions available for external use.

    // Conversions to native Types
    void  toString(char *szBuf) const;
    void  toString(AptNativeString & sBuf) const;
    int   toInteger() const;
    float toFloat() const;
    bool  toBool() const;    // Standardizes the conversion to booleans.

    const AptNativeString *Get_ToString(AptNativeString &sPotentialBuffer);
    void                   Append_ToString(AptNativeString &sString) const;

    // Users, please do not call these functions directly, use the APT_INC and APT_DEC macros
    // to ensure the correct parameters are passed in all builds!
    virtual void    AddRef();
    virtual void    Release();

    // Basic Getter / Setters

    // Get the reference count
    APT_FORCE_INLINE uint32_t                         getRefCount() const
    {
        return mValueBitfield.mnReferenceCount;
    }

    // Get the vtbl index (type) of the AptValue object
    APT_FORCE_INLINE AptVirtualFunctionTable_Indices  getVtblIndex() const
    {
        return mValueBitfield.meValueType;
    }

    // Returns whether or not the object is defined
    APT_FORCE_INLINE bool                             getIsDefined() const
    {
        return mValueBitfield.mbIsDefined != 0;
    }

    // returns true if the object is marked for garbage collection
    APT_FORCE_INLINE bool                             getGCMark() const
    {
        return  mValueBitfield.mbHasRegisterReferenceMark != 0;
    }

    // Get the value of the GCRoot counter
    APT_FORCE_INLINE uint32_t                         getGCRoot() const
    {
        return  mValueBitfield.mnGCRootCount;
    }

    // Checks if the flag that MaxRef was hit
    APT_FORCE_INLINE bool                             GetMaxRefCountHit() const
    {
        return mValueBitfield.mnMaxRefCountHit != 0;
    }

    // Sets the flag that MaxRef was hit
    APT_FORCE_INLINE void                             SetMaxRefCountHit(bool bFlag)
    {
        mValueBitfield.mnMaxRefCountHit = (uint32_t)(bFlag ? 1 : 0);
    }

    // returns true if the object is in the deffered vector
    APT_FORCE_INLINE bool                             IsReleaseAtEnd() const
    {
        return mValueBitfield.mbIsInDeferredVector != 0;
    }

    void                             setRefCount(uint32_t n);
    void                             setVtblIndex(AptVirtualFunctionTable_Indices n);
    void                             setIsDefined(bool bDefined);
    void                             setGCMark(bool bMark);
    void                             setGCRoot(uint32_t nRoot);
    void                             SetReleaseAtEnd();
    void                             ClearReleaseAtEnd();
    void                             incGCRoot();
    void                             decGCRoot();

    // Typecasts (these do type checking)
    // These cannot be implemented here because then we would need to expose all of the types.
    // Instead, we have them in a .inl file.
    APT_INLINE AptLookup*            c_lookup() const;
    APT_INLINE AptInteger*           c_integer() const;
    APT_INLINE AptRegister*          c_register() const;
    APT_INLINE AptFloat*             c_float() const;
               AptString*            c_string() const;  // - Not Inlined because non-trivial
    APT_INLINE AptBoolean*           c_boolean() const;
    APT_INLINE AptScriptFunctionBase*c_scriptfunction() const;
    APT_INLINE AptNativeFunction*    c_nativefunction() const;
    APT_INLINE AptExternalFunction*  c_externalfunction() const;
    APT_INLINE AptCIH*               c_cih(bool bUndefOK = false) const;

    AptArray*                        c_array() const
    {
        APT_ASSERT(isArray());
        return (AptArray *)this;
    }

    APT_INLINE AptSound*             c_sound() const;
    APT_INLINE AptKey*               c_key() const;
    APT_INLINE AptMouse*             c_mouse() const;
    APT_INLINE AptGlobal*            c_global() const;
    APT_INLINE AptMathObj*           c_math() const;
    APT_INLINE AptScriptColour*      c_scriptcolour() const;
    APT_INLINE AptObject*            c_object() const;
    APT_INLINE AptPrototype*         c_prototype() const;
    APT_INLINE AptDate*              c_date() const;
    APT_INLINE AptTextFormat*        c_textformat() const;
    APT_INLINE AptMovieClip*         c_movieClip() const;
    APT_INLINE AptXmlNode*           c_xmlnode() const;
    APT_INLINE AptXml*               c_xml() const;
    APT_INLINE AptXmlAttributes*     c_xmlattributes() const;
    APT_INLINE AptLoadVars*          c_loadvars() const;
    APT_INLINE AptStage*             c_stage() const;

    // these return true if the object is of the specified type.

    APT_FORCE_INLINE bool isXmlNode() const
    {
        return getVtblIndex() == AptVFT_XmlNode;
    }
    APT_FORCE_INLINE bool isXml() const
    {
        return (getVtblIndex() == AptVFT_Xml);
    }
    APT_FORCE_INLINE bool isXmlAttributes() const
    {
        return (getVtblIndex() == AptVFT_XmlAttributes);
    }
    APT_FORCE_INLINE bool isLoadVars() const
    {
        return (getVtblIndex() == AptVFT_LoadVars);
    }
    APT_FORCE_INLINE bool isNone() const
    {
        return getVtblIndex() == AptVFT_None;
    }
    APT_FORCE_INLINE bool isUndefined() const
    {
        return !getIsDefined();
    }
    APT_FORCE_INLINE bool isLookup() const
    {
        return getVtblIndex() == AptVFT_Lookup && !isUndefined();
    }
    APT_FORCE_INLINE bool isString() const
    {
        AptVirtualFunctionTable_Indices t = getVtblIndex();
        return ( (t == AptVFT_StringValue) || (t == AptVFT_StringObject) ) && !isUndefined();
    }
    APT_FORCE_INLINE bool isBoolean() const
    {
        return getVtblIndex() == AptVFT_Boolean && !isUndefined();
    }
    APT_FORCE_INLINE bool isInteger() const
    {
        return getVtblIndex() == AptVFT_Integer && !isUndefined();
    }
    APT_FORCE_INLINE bool isRegister() const
    {
        return getVtblIndex() == AptVFT_Register && !isUndefined();
    }
    APT_FORCE_INLINE bool isFloat() const
    {
        return getVtblIndex() == AptVFT_Float && !isUndefined();
    }
    APT_FORCE_INLINE bool isNativeFunction() const
    {
        return getVtblIndex() == AptVFT_NativeFunction && !isUndefined();
    }
    APT_FORCE_INLINE bool isScriptFunction() const
    {
        AptVirtualFunctionTable_Indices eType = getVtblIndex();
        return eType >= AptVFT_ScriptFunction1 && eType <= AptVFT_ScriptFunctionByteCodeBlock && !isUndefined();
    }
    APT_FORCE_INLINE bool isExternalFunction() const
    {
        return getVtblIndex() == AptVFT_ExternalFunction && !isUndefined();
    }
    APT_FORCE_INLINE bool isFunction() const
    {
        return isScriptFunction() || isNativeFunction() || isExternalFunction();
    }
    APT_FORCE_INLINE bool isExtern() const
    {
        return getVtblIndex() == AptVFT_Extern && !isUndefined();
    }
    APT_FORCE_INLINE bool isFrameStack() const
    {
        return getVtblIndex() == AptVFT_FrameStack && !isUndefined();
    }
    APT_FORCE_INLINE bool isArray() const
    {
        return getVtblIndex() == AptVFT_Array && !isUndefined();
    }
    APT_FORCE_INLINE bool isSound() const
    {
        return getVtblIndex() == AptVFT_Sound && !isUndefined();
    }
    APT_FORCE_INLINE bool isKey() const
    {
        return getVtblIndex() == AptVFT_Key && !isUndefined();
    }
    APT_FORCE_INLINE bool isMouse() const
    {
        return getVtblIndex() == AptVFT_Mouse && !isUndefined();
    }
    APT_FORCE_INLINE bool isMath() const
    {
        return getVtblIndex() == AptVFT_Math && !isUndefined();
    }
    APT_FORCE_INLINE bool isScriptColour() const
    {
        return getVtblIndex() == AptVFT_ScriptColour && !isUndefined();
    }
    APT_FORCE_INLINE bool isCIH(bool bUndefOK = false) const
    {
        AptVirtualFunctionTable_Indices eType = getVtblIndex();
        return ((eType == AptVFT_CharacterInstHandle) && (bUndefOK || (!isUndefined()))) || eType == AptVFT_CIHNone;
    }
    APT_FORCE_INLINE bool isObject() const
    {
        return getVtblIndex() == AptVFT_Object && !isUndefined();
    }
    APT_FORCE_INLINE bool isPrototype() const
    {
        return getVtblIndex() == AptVFT_Prototype && !isUndefined();
    }
    APT_FORCE_INLINE bool isDate() const
    {
        return getVtblIndex() == AptVFT_Date && !isUndefined();
    }
    APT_FORCE_INLINE bool isTextFormat() const
    {
        return getVtblIndex() == AptVFT_TextFormat && !isUndefined();
    }
    APT_FORCE_INLINE bool isMovieClip() const
    {
        return getVtblIndex() == AptVFT_MovieClip && !isUndefined();
    }
    APT_FORCE_INLINE bool isStage() const
    {
        return getVtblIndex() == AptVFT_Stage && !isUndefined();
    }

    APT_FORCE_INLINE bool isNumber() const
    {
        return isFloat() || isInteger();
    }

    void dumpToString(AptNativeString & sBuf);

    // These exist for opt call stack scope information

    // The following functions are present for internal use. Please do not use them in your games!
    // The functionality of these functions can change from apt one version to another.
    // public translates into "public" when building the apt library and "protected" in other cases.
public:

    // Common Native Hash Functions (Inherited Types can override)
    virtual AptNativeHash * GetNativeHashVirtual()
    {
        return  (NULL);
    }

    virtual bool            ContainsNativeHashVirtual() const
    {
        return  (false);
    }

    // Common Class functionality (Inherited Types can override)
    virtual bool  GetHasClass()        const
    {
        return false;
    }

    // Common Class functionality (Inherited Types can override)
    virtual void SetHasClass(int )
    {
        return;
    }

    bool CanCreateScriptObject() const;

    // Common Class functionality (Inherited Types can override)

    AptValue *      findChild(const AptNativeString * pName, AptValue * pWith);

    virtual AptValue *  objectMemberLookup(AptValue * const , const AptNativeString * const ) const
    {
        return  (NULL);
    }
    virtual bool        objectMemberSet(AptValue * const , const AptNativeString * const , AptValue * const )
    {
        return  (false);
    }

    // Misc functions.
    int             isMCInParentChain() const;  // check if MovieClip.prototype is in hierarchy chain
    AptNativeString urlEncode() ;
    AptNativeString urlEncodeCustomRender() ;

    // This tells us whether or not the object should be put on the deferred vector.
    void         SetAllowDelayedDeletion(bool bAllowed);

    // returns whether or not to place on deferred vector or delete immediately
    bool        GetAllowDelayedDeletion()
    {
        return  mValueBitfield.mbAllowsDelayedDeletion!=0;
    }

    // Does necessary cleanup and deletes, allows certain object to delete actuall
    // deletion and pool themselves.
    virtual void    DeleteThis()
    {
        delete this;
    }

    // This is usually called before DestroyGC pointers, I don't see why it is
    // needed personally, but it is here.
    virtual void    PreDestroy()
    {
        //  Do nothing...
    }

    // This is called before we delete the object (but only if we want it to
    // clean up it's pointers)
    virtual void    DestroyGCPointers()
    {
    }

    //  Method called for global object not reference counted
    virtual void        ForceDelete()
    {
        PreDestroy();
        DestroyGCPointers();
        delete  this;
    }

    int32_t IncrementAptValue();
    int32_t DecrementAptValue();

    static void       (*sReferenceRegistrationCb) (const AptValue * pFromRef, AptValue * &pToRef, const char * pReferenceName, int32_t bFlag);

    virtual bool        IsGarbageCollected() const = 0;
    virtual void        RegisterReferences() = 0;

    const static uint32_t    MAX_REFCOUNT = 0xfff;
    const static uint32_t    MAX_GCROOT   = 0x3f;

    union{
        struct{
            uint32_t mbIsAllocated:1; // This MUST match up with the bit in AptValueGC_MemItem or bad things will happen!
            uint32_t mbHasRegisterReferenceMark:1;
            uint32_t mbIsInDeferredVector:1;
            uint32_t mbDestroyedGC:1;
            uint32_t mbIsDefined:1;                 // Used for debugging purposes
            uint32_t mbAllowsDelayedDeletion:1;     // true = Object can be placed on the Deferred Vector.
            uint32_t mnReferenceCount:12;
            uint32_t mnGCRootCount:6;
            uint32_t mnMaxRefCountHit:1;
            enum AptVirtualFunctionTable_Indices meValueType:7;
        }mValueBitfield;

        uint32_t mnValueData;
    };

protected:

    enum CIH_ONLY
    {
        CO_CIH,
    };

    AptValue(AptVirtualFunctionTable_Indices eType);
    AptValue(AptVirtualFunctionTable_Indices eType, const CIH_ONLY eCIH);

    APT_INLINE virtual ~AptValue()
    {
    }

private:

    static bool   sbSuspendRefcountDeletions;
    friend class AptGC;

    void _ForceDeleteIfNecessary(); // Helper function for Release() to allow the compiler to optimize better.
};

#include "AptValueGCAllocator.h"

//
// Class AptValueGC is a base class for all garbage collected items.
// This keeps us from duplicating a bunch of functions everywhere.
class AptValueGC : public AptValue
{
public:

    // The pool marks the memory as allocated before the constructor runs, but what was written there
    // is undefined from then on, and GCC makes use of that. So the mark is set here again.
    AptValueGC(AptVirtualFunctionTable_Indices eType) : AptValue(eType)
    {
        mValueBitfield.mbIsAllocated = 1;
    };

    AptValueGC(AptVirtualFunctionTable_Indices eType, const CIH_ONLY eCIH) : AptValue(eType, eCIH)
    {
        mValueBitfield.mbIsAllocated = 1;
    };

    virtual bool        IsGarbageCollected() const
    {
        return  (true);
    }

protected:
    virtual ~AptValueGC() {};
    // Called by derived classes to ensure they are based on AptValueGC. should be optimized out in release.
    static void VerifyAptValueGC()
    {
    }
};

//
// Class AptValueNoGC is a base class for all non garbage collected items.
// This keeps us from duplicating a bunch of functions everywhere.
class AptValueNoGC : public AptValue
{
public:

    AptValueNoGC(AptVirtualFunctionTable_Indices eType) : AptValue(eType)
    {
    };

    // Not Garbage Collected.
    virtual bool        IsGarbageCollected() const
    {
        return  (false);
    }

    // Does nothing.
    virtual void        RegisterReferences()
    {
        return;
    }

protected:
    // Called by derived classes to ensure they are based on AptValueGC. should be optimized out in release.
    static void VerifyAptValueNoGC()
    {
    }
};

#define TO_STRING(VALUE, PSTR) AptNativeString PSTR##_buf_; const AptNativeString *PSTR = VALUE->Get_ToString(PSTR##_buf_);

#endif
