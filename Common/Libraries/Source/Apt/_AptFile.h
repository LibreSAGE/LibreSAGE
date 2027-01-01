// (c) 2005 Electronic Arts Inc.

#ifndef __APTFILE_H__
#define __APTFILE_H__

struct AptConstantTable
{
    AptVirtualFunctionTable_Indices eType;
    union {
        char *szString;
        float fFloat;
        int nInteger;
        int nRegister;
        int bBoolean;
        unsigned int nLookup;
    };
};
struct AptCharacter;
// !! this structure is created as a direct memory image by swfc
// !! the exporter and importer must be in sync
struct AptConstFile
{
    char aMagic[20];

    // relative to base of .apt file
    AptCharacter *pMainCharacter;

    // constants used in the streams
    int nConstants;
    AptConstantTable *aConstants;
};
#endif
