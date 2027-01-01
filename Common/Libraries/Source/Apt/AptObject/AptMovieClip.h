// (c) 2004 Electronic Arts Inc.

#ifndef __APTMOVIECLIP_H__
#define __APTMOVIECLIP_H__

class AptMovieClip : public AptObject
{
public:
    APT_VALUE_GC_NEW_DELETE_OPERATORS

    AptMovieClip() : AptObject(AptVFT_MovieClip)
    {
    }

protected:
    APT_INLINE
    virtual
    ~AptMovieClip() {}
};

#endif
