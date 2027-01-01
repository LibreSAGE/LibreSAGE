// (c) Electronic Arts Inc.

/* C++ code produced by gperf version 2.7.2 */
/* Command-line: 'F:\\TibStudio\\IonCore\\IonCoreV1\\ML\\owner\\Apt\\dev\\bin\\util\\gperf-2.7.2-bin\\bin\\gperf.exe' -t -K szName -E -L C++ -Z TextFormatMembersIndex -k 1,6,8 'F:\\TibStudio\\IonCore\\IonCoreV1\\ML\\owner\\Apt\\dev\\bin\\util\\..\\..\\source\\Apt\\AptObject\\TextFormat.gperf'  */
struct TextFormatMembers { const char *szName; int nIndex; };
/* maximum key range = 44, duplicates = 0 */

class TextFormatMembersIndex
{
private:
  static inline unsigned int hash (const char *str, unsigned int len);
public:
  static struct TextFormatMembers *in_word_set (const char *str, unsigned int len);
};

static unsigned char TextFormatMembersIndex_asso_values[] =
{
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47,  0, 47, 47, 47,  0, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47,  5, 10, 20,
       0, 47, 15,  0, 47, 20, 47, 47,  0, 47,
       0,  0, 47, 47,  0,  0,  0,  0, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47, 47, 47, 47, 47,
      47, 47, 47, 47, 47, 47
};

inline unsigned int
TextFormatMembersIndex::hash (const char *str, unsigned int len)
{
  int hval = len;

  switch (hval)
    {
      default:
      case 8:
        hval += TextFormatMembersIndex_asso_values[(unsigned char)str[7]];
        // fall through
      case 7:
      case 6:
        hval += TextFormatMembersIndex_asso_values[(unsigned char)str[5]];
        // fall through
      case 5:
      case 4:
      case 3:
      case 2:
      case 1:
        hval += TextFormatMembersIndex_asso_values[(unsigned char)str[0]];
        break;
    }
  return hval;
}

struct TextFormatMembers *
TextFormatMembersIndex::in_word_set (const char *str, unsigned int len)
{
  enum
    {
      TOTAL_KEYWORDS = 17,
      MIN_WORD_LENGTH = 3,
      MAX_WORD_LENGTH = 11,
      MIN_HASH_VALUE = 3,
      MAX_HASH_VALUE = 46
    };

  static struct TextFormatMembers wordlist[] =
    {
      {"",0}, {"",0}, {"",0},
      {"url",16},
      {"size",14},
      {"",0},
      {"target",13},
      {"leading",9},
      {"tabStops",12},
      {"underline",15},
      {"align",1},
      {"rightMargin",11},
      {"",0}, {"",0},
      {"bold",3},
      {"leftMargin",10},
      {"bullet",4},
      {"",0}, {"",0},
      {"font",6},
      {"",0},
      {"blockIndent",2},
      {"",0}, {"",0}, {"",0},
      {"color",5},
      {"indent",7},
      {"",0},
      {"",0},
      {"",0}, {"",0}, {"",0}, {"",0}, {"",0}, {"",0}, {"",0}, {"",0}, {"",0},
      {"",0}, {"",0}, {"",0}, {"",0}, {"",0}, {"",0}, {"",0}, {"",0},
      {"italic",8}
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
