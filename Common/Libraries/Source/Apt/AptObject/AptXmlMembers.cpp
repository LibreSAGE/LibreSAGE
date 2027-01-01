// (c) Electronic Arts Inc.

#include "_Apt.h"
#include "AptXmlMembers.h"
#include "MainInline.h"

static unsigned char XmlMemberIndex_asso_values[] =
{
    77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 10, 10, 77,
        77, 77, 77, 77, 77, 77, 10, 77, 15, 77,
        77, 77, 77, 77, 10, 77, 77, 77, 15, 77,
        77, 77, 77, 77, 77, 77, 77, 25, 20, 77,
        0,  0, 77, 20,  0,  0, 77, 77,  0, 77,
        0, 31,  5, 77, 30,  0,  0,  5, 77, 77,
        77, 10, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
        77, 77, 77, 77, 77, 77
};

inline unsigned int
XmlMemberIndex::hash (const char *str, unsigned int len)
{
  int hval = len;

  switch (hval)
    {
      default:
      case 8:
        hval += XmlMemberIndex_asso_values[(unsigned char)str[7]];
        // fall through
      case 7:
      case 6:
        hval += XmlMemberIndex_asso_values[(unsigned char)str[5]];
        // fall through
      case 5:
      case 4:
      case 3:
      case 2:
        hval += XmlMemberIndex_asso_values[(unsigned char)str[1]];
        break;
    }
  return hval;
}

struct XmlMembers *
XmlMemberIndex::in_word_set (const char *str, unsigned int len)
{
  enum
    {
      TOTAL_KEYWORDS = 29,
      MIN_WORD_LENGTH = 4,
      MAX_WORD_LENGTH = 15,
      MIN_HASH_VALUE = 4,
      MAX_HASH_VALUE = 76
    };

  static struct XmlMembers wordlist[] =
    {
      {"",0}, {"",0}, {"",0}, {"",0},
      {"send", 110},
      {"",0},
      {"status", 112},
      {"",0}, {"",0}, {"",0}, {"",0},
      {"nextSibling", 9},
      {"insertBefore", 7},
      {"getBytesTotal", 104},
      {"getBytesLoaded", 105},
      {"",0},
      {"appendChild", 1},
      {"",0}, {"",0}, {"",0},
      {"firstChild", 5},
      {"sendAndLoad", 111},
      {"",0}, {"",0},
      {"cloneNode", 4},
      {"childNodes", 3},
      {"",0}, {"",0}, {"",0}, {"",0},
      {"attributes", 2},
      {"ignoreWhite", 106},
      {"",0}, {"",0},
      {"lastChild", 8},
      {"load", 107},
      {"",0},
      {"loaded", 108},
      {"hasChildNodes", 6},
      {"",0}, {"",0},
      {"removeNode", 15},
      {"",0},
      {"createElement", 101},
      {"createTextNode", 102},
      {"",0}, {"",0}, {"",0},
      {"parseXml", 109},
      {"nodeType", 11},
      {"",0}, {"",0},
      {"contentType", 100},
      {"",0}, {"",0}, {"",0}, {"",0},
      {"docTypeDecl", 103},
      {"",0},
      {"toString", 16},
      {"",0}, {"",0}, {"",0}, {"",0},
      {"nodeName", 10},
      {"",0},
      {"parentNode", 13},
      {"",0}, {"",0}, {"",0},
      {"nodeValue", 12},
      {"",0}, {"",0}, {"",0}, {"",0}, {"",0},
      {"previousSibling", 14}
    };

  if (len <= MAX_WORD_LENGTH && len >= MIN_WORD_LENGTH)
    {
      int key = hash (str, len);

      if (key <= MAX_HASH_VALUE && key >= 0)
        {
          const char *s = wordlist[key].szName;

          if (*str == *s && !strcmp (str + 1, s + 1))
            return &wordlist[key];
        }
    }
  return 0;
}
