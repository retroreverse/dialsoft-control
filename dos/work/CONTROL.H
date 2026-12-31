#include "gcomm.h"
#include "majorbbs.h"
#include "fsdbbs.h"
#include "gme.h"
#include "dialctrl.h"

static char main_fmt[] =
    "ACT=%s%cSYS=%s%cLOG=%s%cLPKEY=%s%cCPKEY=%s%cIPKEY=%s%cINVKEY=%s%cPRTK=%s%c"
    "PRT=%s%cDB=%s%cMULT=%d%cBMPT=%s%cBMP=%d%cLCK=%d%cUNGST=%s%cAD=%s%cLGN=%s%c"
    "LGF=%s%cIP=%s%cBO=%s%c";
static char main_spec[] =
    "ACT SYS(MIN=1) LOG(ALT=NO ALT=YES MULTICHOICE) LPKEY(MIN=1) CPKEY(MIN=1) "
    "IPKEY(MIN=1) INVKEY PRTK(MIN=1) PRT(ALT=NO ALT=YES MULTICHOICE) DB "
    "MULT(MIN=1 MAX=4) BMPT(ALT=Time/Call ALT=Time/Day MULTICHOICE) "
    "BMP(MIN=0 MAX=255) LCK(MIN=0 MAX=60) UNGST(ALT=NO ALT=YES MULTICHOICE) "
    "AD(MIN=4) LGN(ALT=NO ALT=YES MULTICHOICE) LGF(ALT=NO ALT=YES MULTICHOICE) "
    "IP(ALT=None ALT=Company ALT=StreetAddress ALT=City/State ALT=Country ALT=PhoneNumber MULTICHOICE) "
    "BO(ALT=NO ALT=YES MULTICHOICE) DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char commands_fmt[] =
    "CCMD=%s%cCKEY=%s%cICMD=%s%cIKEY=%s%cBCMD=%s%cBKEY=%s%cBCMD2=%s%cBKEY2=%s%c"
    "TCMD=%s%cTKEY=%s%cMCMD=%s%cMKEY=%s%cM2CMD=%s%cM2KEY=%s%cLCMD=%s%cLKEY=%s%c";
static char commands_spec[] =
    "CCMD(MIN=2) CKEY ICMD(MIN=2) IKEY BCMD(MIN=2) BKEY BCMD2(MIN=2) BKEY2 "
    "TCMD(MIN=2) TKEY MCMD(MIN=2) MKEY M2CMD(MIN=2) M2KEY LCMD(MIN=2) LKEY "
    "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char newuser_fmt[] =
    "RUL=%s%cPUN=%s%cNAM=%s%cADR=%s%cALP=%s%cAGE=%s%cMNAG=%d%cMXAG=%d%cPID=%s%c"
    "PNAM=%s%cPAD1=%s%cPAD2=%s%cPAD3=%s%cPAD4=%s%cPPW=%s%cE1=%s%cE2=%s%cE3=%s%c"
    "E4=%s%cE5=%s%cEML=%s%cDB=%s%cDBPUN=%s%c";
static char newuser_spec[] =
    "RUL(ALT=NO ALT=YES MULTICHOICE) "
    "PUN(ALT=Hangup ALT=Suspend ALT=Delete MULTICHOICE) "
    "NAM(ALT=NO ALT=YES MULTICHOICE) ADR(ALT=NO ALT=YES MULTICHOICE) "
    "ALP(ALT=NO ALT=YES MULTICHOICE) AGE(ALT=NO ALT=YES MULTICHOICE) "
    "MNAG(MIN=0 MAX=200) MXAG(MIN=1 MAX=200) PID(ALT=NO ALT=YES MULTICHOICE) "
    "PNAM(ALT=NO ALT=YES MULTICHOICE) PAD1(ALT=NO ALT=YES MULTICHOICE) "
    "PAD2(ALT=NO ALT=YES MULTICHOICE) PAD3(ALT=NO ALT=YES MULTICHOICE) "
    "PAD4(ALT=NO ALT=YES MULTICHOICE) PPW(ALT=NO ALT=YES MULTICHOICE) E1 E2 E3 "
    "E4 E5 EML(ALT=NO ALT=YES MULTICHOICE) DB(NOSPACES) "
    "DBPUN(ALT=NO ALT=YES MULTICHOICE) "
    "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char line_fmt[] =
    "GRP=%s%cACT=%s%cDSC=%s%cLIN=%s%cKY1=%s%cKY2=%s%cFULL=%s%cCCTRL=%s%cCS=%s%c"
    "PK1=%s%cPK2=%s%cPK3=%s%cMNBD=%d%cMXTM=%d%cMNTM=%d%cIDLE=%d%cCRDRAT=%d%c"
    "FULLPERC=%d%c";
static char line_spec[] =
    "GRP(MIN=3 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) DSC LIN(MIN=1) KY1 KY2 "
    "FULL(ALT=NO ALT=YES MULTICHOICE) CCTRL(ALT=NO ALT=YES MULTICHOICE) "
    "CS(ALT=NO ALT=YES MULTICHOICE) PK1 PK2 PK3 MNBD(MIN=0 MAX=57600) "
    "MXTM(MIN=0 MAX=32767) MNTM(MIN=0 MAX=32767) IDLE(MIN=0 MAX=32767) "
    "CRDRAT(MIN=-32768 MAX=32767) FULLPERC(MIN=0 MAX=99) "
    "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char class_fmt[] =
    "CLS=%s%cACT=%s%cDESC=%s%cULCK=%d%cLCK=%d%cFULL=%d%cSUN=%s%cMON=%s%cTUE=%s%c"
    "WED=%s%cTHU=%s%cFRI=%s%cSAT=%s%c";
static char class_spec[] =
    "CLS(MIN=1 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) DESC "
    "ULCK(MIN=0 MAX=255) LCK(MIN=0 MAX=255) FULL(MIN=0 MAX=255) SUN MON TUE WED "
    "THU FRI SAT DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char rodent_fmt[] =
    "TBOM=%s%cTMOD=%s%cIBOMB=%d%cIENT=%d%cIPUN=%s%cPBOMB=%d%cPPUN=%s%cLEN=%d%c"
    "PBUSY=%s%cPOK=%s%cPSW=%s%cSUS=%s%cBPSW=%d%cPSWL=%d%cNAM=%s%cAD1=%s%cAD2=%s%c"
    "AD3=%s%cAD4=%s%cPHO=%s%cBDAY=%s%cPW=%s%cEXACT=%s%c";
static char rodent_spec[] =
    "TBOM(ALT=NO ALT=YES MULTICHOICE) TMOD IBOMB(MIN=0 MAX=32767) "
    "IENT(MIN=0 MAX=255) IPUN(ALT=Hangup ALT=Suspend Alt=LockOut MULTICHOICE) "
    "PBOMB(MIN=0 MAX=255) "
    "PPUN(ALT=Hangup ALT=Suspend Alt=LockOut ALT=NoMore/P's MULTICHOICE) "
    "LEN(MIN=0 MAX=60) PBUSY(ALT=NO ALT=YES MULTICHOICE) "
    "POK(ALT=NO ALT=YES MULTICHOICE) PSW(ALT=NO ALT=YES MULTICHOICE) "
    "SUS(ALT=NO ALT=YES MULTICHOICE) BPSW(MIN=0 MAX=32767) PSWL(MIN=0 MAX=60) "
    "NAM(ALT=NO ALT=YES MULTICHOICE) AD1(ALT=NO ALT=YES MULTICHOICE) "
    "AD2(ALT=NO ALT=YES MULTICHOICE) AD3(ALT=NO ALT=YES MULTICHOICE) "
    "AD4(ALT=NO ALT=YES MULTICHOICE) PHO(ALT=NO ALT=YES MULTICHOICE) "
    "BDAY(ALT=NO ALT=YES MULTICHOICE) PW(ALT=NO ALT=YES MULTICHOICE) "
    "EXACT(ALT=NO ALT=YES MULTICHOICE) "
    "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char ip_fmt[] = "CLASSC=%s%cACT=%s%cACC=%s%cSCOPE=%s%cNAME=%s%cDMN=%s%cIP=%s%cIGN=%s%c"
                       "STRT=%s%cGIV=%s%cPRM=%s%cPRMCLS=%s%cINV=%s%cKEY1=%s%cKEY2=%s%cKEY3=%s%c"
                       "FREE=%ld%cPAID=%ld%c";
static char ip_spec[] = "CLASSC(MIN=7 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) "
                        "ACC(ALT=NO ALT=YES MULTICHOICE) SCOPE NAME(MIN=1) DMN(MIN=1) IP(MIN=7) "
                        "IGN(MIN=1) STRT GIV PRM(ALT=NO ALT=YES MULTICHOICE) PRMCLS "
                        "INV(ALT=NO ALT=YES MULTICHOICE) KEY1 KEY2 KEY3 FREE(MIN=0 MAX=2000000) "
                        "PAID(MIN=0 MAX=2000000) DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char key_fmt[] =
    "KEY=%s%cACT=%s%cDSC=%s%cPRI=%s%cRAD=%d%cCRDRAT=%d%cSUN=%s%cMON=%s%cTUE=%s%c"
    "WED=%s%cTHU=%s%cFRI=%s%cSAT=%s%c";
static char key_spec[] =
    "KEY(MIN=1 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) DSC "
    "PRI(ALT=None ALT=Low ALT=Medium ALT=High ALT=Top MULTICHOICE) "
    "RAD(MIN=0 MAX=32767) CRDRAT(MIN=-32768 MAX=32767) SUN MON TUE WED THU FRI "
    "SAT DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char grant_fmt[] = "GNT=%s%cACT=%s%cDSC=%s%cGC=%s%cGK1=%s%cGK2=%s%cGK3=%s%cSUN=%s%cMON=%s%c"
                          "TUE=%s%cWED=%s%cTHU=%s%cFRI=%s%cSAT=%s%c";
static char grant_spec[] =
    "GNT(MIN=1 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) DSC GC GK1 GK2 GK3 SUN "
    "MON TUE WED THU FRI SAT DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char lock_fmt[] = "LCK=%s%cEXP=%s%cSHW=%s%cDAT=%s%cTIM=%s%c";
static char lock_spec[] =
    "LCK(MIN=3) EXP(ALT=NO ALT=YES MULTICHOICE) SHW(ALT=NO ALT=YES MULTICHOICE) "
    "DAT TIM DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char words_fmt[] =
    "ID=%s%cNAM=%s%cAD1=%s%cAD2=%s%cAD3=%s%cAD4=%s%cPW=%s%cW1=%s%cW2=%s%cW3=%s%c"
    "W4=%s%cW5=%s%cW6=%s%cKNUM=%s%cN1=%s%cN2=%s%cN3=%s%cN4=%s%cN5=%s%cN6=%s%c";
static char words_spec[] = "ID(ALT=NO ALT=YES MULTICHOICE) NAM(ALT=NO ALT=YES MULTICHOICE) "
                           "AD1(ALT=NO ALT=YES MULTICHOICE) AD2(ALT=NO ALT=YES MULTICHOICE) "
                           "AD3(ALT=NO ALT=YES MULTICHOICE) AD4(ALT=NO ALT=YES MULTICHOICE) "
                           "PW(ALT=NO ALT=YES MULTICHOICE) W1 W2 W3 W4 W5 W6 "
                           "KNUM(ALT=NO ALT=YES MULTICHOICE) N1 N2 N3 N4 N5 N6 "
                           "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char spy_fmt[] = "SNG=%s%cU1=%s%cU2=%s%cU3=%s%cU4=%s%cU5=%s%cU6=%s%cU7=%s%cU8=%s%cU9=%s%c"
                        "U10=%s%cU11=%s%cU12=%s%cU13=%s%cU14=%s%cU15=%s%cU16=%s%cU17=%s%cU18=%s%c"
                        "U19=%s%cU20=%s%cU21=%s%cU22=%s%cU23=%s%cU24=%s%cU25=%s%cU26=%s%cU27=%s%c"
                        "U28=%s%cU29=%s%cU30=%s%c";
static char spy_spec[] =
    "SNG(ALT=NO ALT=YES MULTICHOICE) U1 U2 U3 U4 U5 U6 U7 U8 U9 U10 U11 U12 U13 "
    "U14 U15 U16 U17 U18 U19 U20 U21 U22 U23 U24 U25 U26 U27 U28 U29 U30 "
    "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char pseudo_fmt[] =
    "SEX=%s%cANS=%s%cAGE=%s%cIP=%s%cNOT=%s%cTOT=%s%cPAD=%s%cFRE=%s%cANT=%s%c";
static char pseudo_spec[] =
    "SEX(MIN=2) ANS(MIN=2) AGE(MIN=2) IP(MIN=2) NOT(MIN=2) TOT(MIN=2) PAD(MIN=2) "
    "FRE(MIN=2) ANT(MIN=2) DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char guest_fmt[] = "KY1=%s%cKY2=%s%c";
static char guest_spec[] = "KY1 KY2 DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";

struct config_rec {
  char userid[30];
  char module_name[25];
#ifdef GCWINNT
  SHORT demo_start;
  SHORT demo_last;
  SHORT demo_days;
#else
  int demo_start;
  int demo_last;
  int demo_days;
#endif
  char actcod[8];
#ifdef GCWINNT
  SHORT options;
#else
  int options;
#endif
  char master_key[16];
  long newuser;
  char min_age;
  char max_age;
  char newuser_punish;
  char bad_words[467];
  char bad_phones[467];
  char forward_to[5][30];
  char page_limit;
  char page_punish;
  char class_cmd[16];
  char class_free_key[16];
  char line_free_key[16];
  char idle_free_key[16];
  char invisible_key[16];
  char max_logons;
  char bump_minutes;
  char idle_cmd[16];
  char idle_key[16];
  long rodent;
  char spy_users[30][30];
  char baud_cmd[16];
  char baud_key[16];
  char class_key[16];
  char email_fields[20];
  char dup_fields[30];
  char baud2_cmd[16];
  char baud2_key[16];
#ifdef GCWINNT
  SHORT lockout_len;
  SHORT input_limit;
#else
  int lockout_len;
  int input_limit;
#endif
  char input_punish;
  char enter_limit;
  char sex_key[9];
  char ansi_key[9];
  char age_key[9];
  char spare_key[9];
  char tele_module[25];
  char spare_word[2];
#ifdef GCWINNT
  SHORT lock_minutes;
#else
  int lock_minutes;
#endif
  char protect_key[16];
  char ad_file[13];
  char ip_key[9];
  char guest_keys[77];
  char guest_keys2[77];
  char time_cmd[16];
  char time_key[16];
#ifdef GCWINNT
  SHORT bump_type;
#else
  int bump_type;
#endif
  char mail_cmd[16];
  char mail_key[16];
#ifdef GCWINNT
  SHORT ip_field;
  SHORT bad_pswd_max;
  SHORT pswd_lock_len;
#else
  int ip_field;
  int bad_pswd_max;
  int pswd_lock_len;
#endif
  char month_cmd[16];
  char month_key[16];
  char not_key[9];
  char tcreds_key[9];
  char pcreds_key[9];
  char fcreds_key[9];
  char anti_key[9];
  char line_cmd[16];
  char line_key[16];
  char spare[1325];
};

struct class_rec {
  char key[2];
  char name[30];
  char desc[61];
  char hours[7][24];
#ifdef GCWINNT
  SHORT locked_limit;
  SHORT unlocked_limit;
  SHORT full_limit;
  SHORT flags;
  USHORT create_date;
  USHORT create_time;
  USHORT change_date;
  USHORT change_time;
#else
  int locked_limit;
  int unlocked_limit;
  int full_limit;
  int flags;
  int create_date;
  int create_time;
  int change_date;
  int change_time;
#endif
  char spare[723];
};

struct line_rec {
  char key[2];
  char name[30];
  char desc[61];
  char channels[77];
  char accept_keys[77];
  char reject_keys[77];
  char give_keys[3][16];
#ifdef GCWINNT
  SHORT flags;
  USHORT min_baud;
  SHORT idle_limit;
  SHORT max_time;
  SHORT min_time;
#else
  int flags;
  int min_baud;
  int idle_limit;
  int max_time;
  int min_time;
#endif
  char hours[7][24];
#ifdef GCWINNT
  USHORT create_date;
  USHORT create_time;
  USHORT change_date;
  USHORT change_time;
  USHORT credit_rate;
  USHORT full_percent;
#else
  int create_date;
  int create_time;
  int change_date;
  int change_time;
  int credit_rate;
  unsigned full_percent;
#endif
  char spare[438];
};

struct ip_rec {
  char key[2];
  char ip_class[30];
  char ip[16];
  char name[31];
  char domain[31];
  char scope[61];
  char start_class[16];
  char give_class[16];
  char perm_class[16];
  char ignore_key[16];
  char keys[3][16];
  long free_credits;
  long paid_credits;
#ifdef GCWINNT
  SHORT flags;
#else
  int flags;
#endif
  long accepted;
  long denied;
#ifdef GCWINNT
  USHORT create_date;
  USHORT create_time;
  USHORT change_date;
  USHORT change_time;
#else
  int create_date;
  int create_time;
  int change_date;
  int change_time;
#endif
  char spare[691];
};

struct key_rec {
  char key[2];
  char name[30];
  char desc[61];
  char hours[7][24];
#ifdef GCWINNT
  SHORT flags;
  SHORT priority;
  USHORT create_date;
  USHORT create_time;
  USHORT change_date;
  USHORT change_time;
  SHORT radius_minutes;
  SHORT credit_rate;
#else
  int flags;
  int priority;
  int create_date;
  int create_time;
  int change_date;
  int change_time;
  int radius_minutes;
  int credit_rate;
#endif
  char spare[723];
};

struct grant_rec {
  char key[2];
  char name[30];
  char desc[61];
#ifdef GCWINNT
  SHORT flags;
#else
  int flags;
#endif
  char class_name[16];
  char keys[3][16];
  char hours[7][24];
#ifdef GCWINNT
  USHORT create_date;
  USHORT create_time;
  USHORT change_date;
  USHORT change_time;
#else
  int create_date;
  int create_time;
  int change_date;
  int change_time;
#endif
  char spare[665];
};

struct lock_rec {
  char key[2];
  char userid[30];
#ifdef GCWINNT
  SHORT flags;
  USHORT expire_date;
  USHORT expire_time;
  USHORT create_date;
  USHORT create_time;
  USHORT change_date;
  USHORT change_time;
#else
  int flags;
  int expire_date;
  int expire_time;
  int create_date;
  int create_time;
  int change_date;
  int change_time;
#endif
  char reason[801];
  char spare[153];
};

struct note_rec {
  char key[2];
  char name[30];
#ifdef GCWINNT
  SHORT flags;
  USHORT create_date;
  USHORT create_time;
  USHORT change_date;
  USHORT change_time;
#else
  int flags;
  int create_date;
  int create_time;
  int change_date;
  int change_time;
#endif
  char text[881];
  char spare[77];
};

struct time_rec {
  char key[2];
  char userid[30];
#ifdef GCWINNT
  SHORT flags;
  SHORT minutes[366];
#else
  int flags;
  int minutes[366];
#endif
  long new_mail;
  long total_mail;
#ifdef GCWINNT
  USHORT start_date;
  SHORT bad_passwords;
  char spare[212];
#else
  int start_date;
  int bad_passwords;
  char spare[222];
#endif
};

struct ctl_user {
  char state;
  long flags;
#ifdef GCWINNT
  SHORT priority;
  SHORT bump_score;
  SHORT idle_secs;
  SHORT page_count;
  SHORT input_count;
  SHORT line_rate;
  SHORT key_rate;
  SHORT message;
  SHORT target;
#else
  int priority;
  int bump_score;
  int idle_secs;
  int page_count;
  int input_count;
  int line_rate;
  int key_rate;
  int message;
  int target;
#endif
  char line_key[20];
  FILE *log;
  unsigned long baud_low;
  unsigned long baud_high;
#ifdef GCWINNT
  USHORT calls_low;
  USHORT calls_high;
  USHORT minutes_low;
  USHORT minutes_high;
  USHORT max_baud;
  USHORT min_baud;
#else
  unsigned calls_low;
  unsigned calls_high;
  unsigned minutes_low;
  unsigned minutes_high;
  unsigned max_baud;
  unsigned min_baud;
#endif
  long position;
};

struct ctl_status {
#ifdef GCWINNT
  SHORT state;
  SHORT rejected;
  SHORT turned_away;
  SHORT tcpip;
  SHORT controlled;
  SHORT signups;
  SHORT tries;
  SHORT yearday;
  SHORT radius;
  SHORT in_use;
  SHORT lines;
#else
  int state;
  int rejected;
  int turned_away;
  int tcpip;
  int controlled;
  int signups;
  int tries;
  int yearday;
  int radius;
  int in_use;
  int lines;
#endif
  char spare[18];
};

struct ctl_vda {
  int parent;
  long position;
  char key[128];
  char text[128];
  FILE *fp;
  struct usracc acct;
  char answers[4096];
};

#define CLASS                   ((struct class_rec *)ctlbt->data)
#define LINE                    ((struct line_rec *)ctlbt->data)
#define IPREC                   ((struct ip_rec *)ctlbt->data)
#define KEYREC                  ((struct key_rec *)ctlbt->data)
#define GRANT                   ((struct grant_rec *)ctlbt->data)
#define LOCK                    ((struct lock_rec *)ctlbt->data)
#define NOTE                    ((struct note_rec *)ctlbt->data)
#define TIMREC                  ((struct time_rec *)ctlbt->data)
#define setflag(on, word, flag) ((on) ? ((word) |= (flag)) : ((word) &= ~(flag)))

#ifdef GCWINNT
#define RECSIZ    1000 // record length of DIALCTRL.DAT
#else
#define DATSIZ    1000 // record length of DIALCTRL.DAT
#define TIMSIZ    990  // bytes cleared for a new time record (10 short)
#endif
#define yesno(on) ((on) ? "YES" : "NO")

/* config.options */
#define OPTLOG    0x0001 // record all events in the log
#define OPTGHOST  0x0002 // disconnect ghosted accounts
#define OPTSINGLE 0x0004 // log single character input
#define OPTPROT   0x0008 // protect unlimited-day accounts
#define OPTADON   0x0010 // advertisement at logon
#define OPTADOFF  0x0020 // advertisement at logoff
#define OPTWARN   0x0080 // warnings override the busy flag

/* config.newuser */
#define NEWFIRST  0x0001L     // punish first name only
#define NEWADDR   0x0002L     // punish invalid address
#define NEWPHONE  0x0004L     // punish letters in phone number
#define NEWAGE    0x0008L     // punish users not of age
#define NEWRULES  0x0010L     // must accept the rules
#define KILUSER   0x0020L     // kill words in: User-ID
#define KILNAME   0x0040L     // name
#define KILCOMP   0x0080L     // company
#define KILSTRT   0x0100L     // street address
#define KILCITY   0x0200L     // city, state
#define KILCTRY   0x0400L     // country
#define KILPSWD   0x0800L     // password
#define KILPHONE  0x1000L     // kill numbers in the phone number
#define PRFUSER   0x2000L     // profanity in: User-ID
#define PRFNAME   0x4000L     // name
#define PRFCOMP   0x8000L     // company
#define PRFSTRT   0x00010000L // street address
#define PRFCITY   0x00020000L // city, state
#define PRFCTRY   0x00040000L // country
#define PRFPSWD   0x00080000L // password
#define NEWMAILA  0x00100000L // send new user mail for all
#define NEWFILEA  0x00200000L // write all to the database
#define NEWSCREEN 0x003FE01FL // every option of the new user screen
#define KILSCREEN 0x00001FE0L // every option of the kill word screen
#define KILFIELDS 0x00000FE0L
#define PRFFIELDS 0x000FE000L

/* config.rodent */
#define PAGEBUSY 0x0001L // no /P while busy
#define PAGENONE 0x0002L // no /P while no page
#define DUPNAME  0x0004L // duplicate accounts: check name
#define DUPCOMP  0x0008L // company
#define DUPSTRT  0x0010L // street address
#define DUPCITY  0x0020L // city, state
#define DUPCTRY  0x0040L // country
#define DUPPHONE 0x0080L // phone number
#define DUPBIRTH 0x0100L // birthdate
#define DUPPSWD  0x0200L // password
#define DUPEXACT 0x0400L // log exact duplicates only
#define LOGBADPW 0x0800L // log invalid passwords
#define LOGSUSP  0x1000L // log suspended logons
#define TELEPROT 0x2000L // teleconference bomb protection

/* ctl_flags */
#define CTLHOOKS  0x0001L // first caller seen, hooks installed
#define CTLNOTIFY 0x0002L // demo notice sent
#define CTLOPEN   0x0004L // module is active
#define CTLDEMO   0x0008L // demo copy
#define KEYSEX    0x0010L // pseudo keys registered: sex
#define KEYANSI   0x0020L // ANSI
#define KEYAGE    0x0040L // age
#define CTLUPD    0x0080L // line groups changed, restart needed
#define KEYIP     0x0100L // IP address
#define CTLRATES  0x0200L // check_rates task running
#define KEYNOT    0x0400L // not
#define CTLRADIUS 0x0800L // RADIUS request in progress
#define KEYTCREDS 0x1000L // total credits
#define KEYPCREDS 0x2000L // paid credits
#define KEYFCREDS 0x4000L // free credits
#define KEYANTI   0x8000L // anti
#define KEYALL    0x0000F570L

/* ctlusr[].flags */
#define USRINVIS  0x0001L // logged on with I:
#define USRGHOST  0x0002L // may be ghosted
#define USRNOPAGE 0x0004L // /P taken away
#define USRIDLE   0x0008L // idle warning given
#define USRRULES  0x0010L // must accept the rules
#define USRBUMP   0x0020L // about to be disconnected
#define USRTCPIP  0x0040L // TCP/IP connection
#define USRLOG    0x0080L // input is logged
#define USRKNOWN  0x0100L // address has an IP record
#define USRPOLL   0x0200L // polling channels
#define USRNOINJ  0x0400L // NOINJO set by us
#define USRGRANT  0x0800L // special access granted
#define USRGRCLS  0x1000L // class switched by the grant
#define USRIPCLS  0x2000L // class switched by the IP record
#define USRVALID  0x4000L // logon validated
#define USRCHECK  0x8000L // inside check_account

/* ctlusr[].state */
#define LINECTL 0x0001 // counts as a controlled line
#define LINECLS 0x0002 // class limits apply

/* flags in the data file records */
#define RECACTIV 0x0001 // record is active (class, line, IP, key, grant)
#define LINFULL  0x0002 // counts towards full lines
#define LINCS    0x0004 // client/server users allowed
#define LINCLASS 0x0008 // class control is active
#define IPSCOPE  0x0002 // address must be in scope
#define IPPERM   0x0004 // class switch is permanent
#define IPINVIS  0x0008 // make the user invisible
#define LCKEXP   0x0001 // lock expires
#define LCKSHOW  0x0002 // show the expiry to the user
#define TIMRULES 0x0001 // user has not accepted the rules

#define ACCREC ((struct usracc *)accbb->data)
#define TMPKEY ((struct key_rec *)vdatmp)
#define vda    ((struct ctl_vda *)vdaptr)

#ifdef GCWINNT
char *fnroot(char *filename);
#endif
int check_code(char *code);
void EXPORT init__dialctrl(void);
void start_cycle(int substt);
void end_cycle(void);
void status_input(void);
void new_connect(void);
int reject_logon(void);
#ifdef GCWINNT
int EXPORT DIA__RADIUS(char *userid);
long EXPORT DIA__RADTIME(void);
#else
int EXPORT dia__radius(char *userid);
long EXPORT dia__radtime(void);
#endif
int check_account(void);
#ifdef GCWINNT
GBOOL validate_logon(void);
#else
int validate_logon(void);
#endif
int check_lock(void);
int check_class(void);
void check_grant(int remove);
int check_keys(void);
int check_newuser(char *result);
void new_user(void);
int check_userid(char *userid);
int check_password(char *password);
void hook_teleconf(void);
void teleconf_status(void);
void new_message(char *work, struct message *msg, char *text);
void charge_user(void);
void every_second(void);
void every_minute(void);
void every_2minutes(void);
void check_users(int taskid);
void check_rates(int taskid);
#ifdef GCWINNT
GBOOL user_logon(void);
GBOOL user_input(void);
#else
int user_logon(void);
int user_input(void);
#endif
void user_hangup(void);
void midnight(void);
void delete_user(char *userid);
#ifdef GCWINNT
void shut_down(void);
#else
void shutdown(void);
#endif
int global_command(void);
void poll_baud(void);
void poll_classes(void);
void poll_lines(void);
void end_poll(int msgnum);
void show_menu(void);
void main_prompt(void);
void main_menu(void);
int in_scope(int host);
void define_line(void);
char *spy_filename(char *userid);
int count_matches(char *text, char *words);
int load_account(void);
void list_records(void);
void register_keys(void);
int sex_key(int unum, char *lock);
int not_key(int unum, char *lock);
int ansi_key(int unum, char *lock);
int ip_key(int unum, char *lock);
int number_key(int unum, char *lock);
int anti_key(int unum, char *lock);
#ifdef GCWINNT
void audit(char *text, int style);
void lock_user(SHORT minutes, char *reason, char show);
#else
void audit(char *text, char style);
void lock_user(int minutes, char *reason, char show);
#endif
int find_ip(int *host);
int show_ad(void);
void file_output(FILE *fp);
void show_time(char *userid);
void show_month(char *userid, int month);
char *edit_number(long number);
void get_times(char *userid, int newuser);
int one_case(char *text);
int is_online(char *userid);
#ifdef GCWINNT
SHORT line_usage(char *line_key);
#else
int line_usage(char *line_key);
#endif
int user_has_key(char *userid, char *lock);
#ifdef GCWINNT
SHORT percent_full(void);
#else
int percent_full(void);
#endif
char *tvar_idle(void);
char *tvar_priority(void);
char *tvar_fromhost(void);
char *tvar_full(void);
char *tvar_kill(void);
char *tvar_creditrate(void);
char *tvar_ipaddress(void);
char *tvar_calls(void);
char *tvar_avgbaud(void);
char *tvar_use(void);
char *tvar_avgtime(void);
char *tvar_calls14(void);
char *tvar_avgbaud14(void);
char *tvar_use14(void);
char *tvar_avgtime14(void);
char *tvar_callsline(void);
char *tvar_avgbaudline(void);
char *tvar_useline(void);
char *tvar_avgtimeline(void);
char *tvar_tcalls(void);
char *tvar_tavgbaud(void);
char *tvar_tuse(void);
char *tvar_tavgtime(void);
char *tvar_tcalls14(void);
char *tvar_tavgbaud14(void);
char *tvar_tuse14(void);
char *tvar_tavgtime14(void);
char *tvar_totalcalls(void);
char *tvar_totalbaud(void);
char *tvar_totaluse(void);
char *tvar_totaltime(void);
char *tvar_lowbaud(void);
char *tvar_highbaud(void);
char *tvar_lowestbaud(void);
char *tvar_highestbaud(void);
char *tvar_channel(void);
char *tvar_grouptype(void);
char *tvar_chanstatus(void);
char *tvar_chaninuse(void);
char *tvar_cycle1(void);
char *tvar_cycle2(void);
char *tvar_cycle3(void);
char *tvar_cycle4(void);
char *tvar_cycle5(void);
char *tvar_newmails(void);
char *tvar_totalmails(void);
char *cycle_text(int number, int *position);
char *round_baud(unsigned long baud);
void pack_hours(char *hours, char *text);
void unpack_hours(char *hours, char *text);
void edit_main(void);
int verify_main(int fldno, char *answer);
#ifdef GCWINNT
void save_main(SHORT save);
#else
void save_main(int save);
#endif
void edit_commands(void);
int verify_command(int fldno, char *answer);
#ifdef GCWINNT
void save_commands(SHORT save);
#else
void save_commands(int save);
#endif
void edit_newuser(void);
int verify_newuser(int fldno, char *answer);
#ifdef GCWINNT
void save_newuser(SHORT save);
#else
void save_newuser(int save);
#endif
void edit_line(int add);
int verify_line(int fldno, char *answer);
#ifdef GCWINNT
void save_line(SHORT save);
#else
void save_line(int save);
#endif
void edit_class(int add);
int verify_class(int fldno, char *answer);
#ifdef GCWINNT
void save_class(SHORT save);
#else
void save_class(int save);
#endif
void edit_rodent(void);
int verify_rodent(int fldno, char *answer);
#ifdef GCWINNT
void save_rodent(SHORT save);
#else
void save_rodent(int save);
#endif
void edit_ip(int add);
int verify_ip(int fldno, char *answer);
#ifdef GCWINNT
void save_ip(SHORT save);
#else
void save_ip(int save);
#endif
void edit_key(int add);
int verify_key(int fldno, char *answer);
#ifdef GCWINNT
void save_key(SHORT save);
#else
void save_key(int save);
#endif
void edit_grant(int add);
int verify_grant(int fldno, char *answer);
#ifdef GCWINNT
void save_grant(SHORT save);
#else
void save_grant(int save);
#endif
void edit_lock(int add);
int verify_lock(int fldno, char *answer);
#ifdef GCWINNT
void save_lock(SHORT save);
SHORT save_lock_reason(SHORT quit);
#else
void save_lock(int save);
int save_lock_reason(int quit);
#endif
void edit_words(void);
#ifdef GCWINNT
void save_words(SHORT save);
#else
void save_words(int save);
#endif
void edit_spy(void);
int verify_spy(int fldno, char *answer);
#ifdef GCWINNT
void save_spy(SHORT save);
#else
void save_spy(int save);
#endif
void fix_hours(char *text);
void edit_pseudo(void);
int verify_pseudo(int fldno, char *answer);
#ifdef GCWINNT
void save_pseudo(SHORT save);
#else
void save_pseudo(int save);
#endif
void edit_guest(void);
int verify_guest(int fldno, char *answer);
#ifdef GCWINNT
void save_guest(SHORT save);
SHORT save_note(SHORT quit);
#else
void save_guest(int save);
int save_note(int quit);
char *fmt_time(int style, int time);
char *fmt_date(int style, int date, char sep);
char *fmt_day(int date, int len);
#endif

extern char *newuser_punish_names[], *rodent_punish_names[], *priority_names[], *group_names[],
    *bump_type_names[], *ip_field_names[];
#ifdef GCWINNT
extern DFAFILE *ctlbt;
extern HMCVFILE ctlmb;
#else
extern struct btvblk *ctlbt;
extern FILE *ctlmb;
#endif
extern char tcpip_var[];
extern struct ctl_status ctl;
extern long ctl_flags;
extern struct config_rec config;
extern struct ctl_user *ctlusr;
