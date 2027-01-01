// (c) 2005 Electronic Arts Inc.

#ifndef _Apt_AptObject_AptStageMembers_h
#define _Apt_AptObject_AptStageMembers_h

/* C++ code produced by gperf version 2.7.2 */
/* Command-line: '..\\..\\bin\\util\\gperf.exe' -D -l -t -K szName -E -L C++ -Z StageMembersIndex -k 2,4,8 stagemembers.gperf  */
struct StageMembers { const char *szName; int nIndex; };
/* maximum key range = 10, duplicates = 0 */

class StageMembersIndex
{
private:
    static inline unsigned int hash (const char *str, unsigned int len);
public:
    static struct StageMembers *in_word_set (const char *str, unsigned int len);
};

#endif
