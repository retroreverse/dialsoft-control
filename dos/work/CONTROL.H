/* CONTROL editor formats, validation rules, shared records and callbacks. */
#include "gcomm.h"
#include "majorbbs.h"
#include "fsdbbs.h"
#include "gme.h"
#include "dialctrl.h"

static char main_fmt[] =  /* Initial field values for the main form */
    "ACT=%s%cSYS=%s%cLOG=%s%cLPKEY=%s%cCPKEY=%s%cIPKEY=%s%cINVKEY=%s%cPRTK=%s%c"
    "PRT=%s%cDB=%s%cMULT=%d%cBMPT=%s%cBMP=%d%cLCK=%d%cUNGST=%s%cAD=%s%cLGN=%s%c"
    "LGF=%s%cIP=%s%cBO=%s%c";
static char main_spec[] =  /* Field constraints for the main form */
    "ACT SYS(MIN=1) LOG(ALT=NO ALT=YES MULTICHOICE) LPKEY(MIN=1) CPKEY(MIN=1) "
    "IPKEY(MIN=1) INVKEY PRTK(MIN=1) PRT(ALT=NO ALT=YES MULTICHOICE) DB "
    "MULT(MIN=1 MAX=4) BMPT(ALT=Time/Call ALT=Time/Day MULTICHOICE) "
    "BMP(MIN=0 MAX=255) LCK(MIN=0 MAX=60) UNGST(ALT=NO ALT=YES MULTICHOICE) "
    "AD(MIN=4) LGN(ALT=NO ALT=YES MULTICHOICE) LGF(ALT=NO ALT=YES MULTICHOICE) "
    "IP(ALT=None ALT=Company ALT=StreetAddress ALT=City/State ALT=Country ALT=PhoneNumber MULTICHOICE) "
    "BO(ALT=NO ALT=YES MULTICHOICE) DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char commands_fmt[] =  /* Initial field values for the commands form */
    "CCMD=%s%cCKEY=%s%cICMD=%s%cIKEY=%s%cBCMD=%s%cBKEY=%s%cBCMD2=%s%cBKEY2=%s%c"
    "TCMD=%s%cTKEY=%s%cMCMD=%s%cMKEY=%s%cM2CMD=%s%cM2KEY=%s%cLCMD=%s%cLKEY=%s%c";
static char commands_spec[] =  /* Field constraints for the commands form */
    "CCMD(MIN=2) CKEY ICMD(MIN=2) IKEY BCMD(MIN=2) BKEY BCMD2(MIN=2) BKEY2 "
    "TCMD(MIN=2) TKEY MCMD(MIN=2) MKEY M2CMD(MIN=2) M2KEY LCMD(MIN=2) LKEY "
    "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char newuser_fmt[] =  /* Initial field values for the newuser form */
    "RUL=%s%cPUN=%s%cNAM=%s%cADR=%s%cALP=%s%cAGE=%s%cMNAG=%d%cMXAG=%d%cPID=%s%c"
    "PNAM=%s%cPAD1=%s%cPAD2=%s%cPAD3=%s%cPAD4=%s%cPPW=%s%cE1=%s%cE2=%s%cE3=%s%c"
    "E4=%s%cE5=%s%cEML=%s%cDB=%s%cDBPUN=%s%c";
static char newuser_spec[] =  /* Field constraints for the newuser form */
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
static char line_fmt[] =  /* Initial field values for the line form */
    "GRP=%s%cACT=%s%cDSC=%s%cLIN=%s%cKY1=%s%cKY2=%s%cFULL=%s%cCCTRL=%s%cCS=%s%c"
    "PK1=%s%cPK2=%s%cPK3=%s%cMNBD=%d%cMXTM=%d%cMNTM=%d%cIDLE=%d%cCRDRAT=%d%c"
    "FULLPERC=%d%c";
static char line_spec[] =  /* Field constraints for the line form */
    "GRP(MIN=3 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) DSC LIN(MIN=1) KY1 KY2 "
    "FULL(ALT=NO ALT=YES MULTICHOICE) CCTRL(ALT=NO ALT=YES MULTICHOICE) "
    "CS(ALT=NO ALT=YES MULTICHOICE) PK1 PK2 PK3 MNBD(MIN=0 MAX=57600) "
    "MXTM(MIN=0 MAX=32767) MNTM(MIN=0 MAX=32767) IDLE(MIN=0 MAX=32767) "
    "CRDRAT(MIN=-32768 MAX=32767) FULLPERC(MIN=0 MAX=99) "
    "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char class_fmt[] =  /* Initial field values for the class form */
    "CLS=%s%cACT=%s%cDESC=%s%cULCK=%d%cLCK=%d%cFULL=%d%cSUN=%s%cMON=%s%cTUE=%s%c"
    "WED=%s%cTHU=%s%cFRI=%s%cSAT=%s%c";
static char class_spec[] =  /* Field constraints for the class form */
    "CLS(MIN=1 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) DESC "
    "ULCK(MIN=0 MAX=255) LCK(MIN=0 MAX=255) FULL(MIN=0 MAX=255) SUN MON TUE WED "
    "THU FRI SAT DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char rodent_fmt[] =  /* Initial field values for the rodent form */
    "TBOM=%s%cTMOD=%s%cIBOMB=%d%cIENT=%d%cIPUN=%s%cPBOMB=%d%cPPUN=%s%cLEN=%d%c"
    "PBUSY=%s%cPOK=%s%cPSW=%s%cSUS=%s%cBPSW=%d%cPSWL=%d%cNAM=%s%cAD1=%s%cAD2=%s%c"
    "AD3=%s%cAD4=%s%cPHO=%s%cBDAY=%s%cPW=%s%cEXACT=%s%c";
static char rodent_spec[] =  /* Field constraints for the rodent form */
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
static char ip_fmt[] = "CLASSC=%s%cACT=%s%cACC=%s%cSCOPE=%s%cNAME=%s%cDMN=%s%cIP=%s%cIGN=%s%c"  /* Initial field values for the ip form */
                       "STRT=%s%cGIV=%s%cPRM=%s%cPRMCLS=%s%cINV=%s%cKEY1=%s%cKEY2=%s%cKEY3=%s%c"
                       "FREE=%ld%cPAID=%ld%c";
static char ip_spec[] = "CLASSC(MIN=7 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) "  /* Field constraints for the ip form */
                        "ACC(ALT=NO ALT=YES MULTICHOICE) SCOPE NAME(MIN=1) DMN(MIN=1) IP(MIN=7) "
                        "IGN(MIN=1) STRT GIV PRM(ALT=NO ALT=YES MULTICHOICE) PRMCLS "
                        "INV(ALT=NO ALT=YES MULTICHOICE) KEY1 KEY2 KEY3 FREE(MIN=0 MAX=2000000) "
                        "PAID(MIN=0 MAX=2000000) DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char key_fmt[] =  /* Initial field values for the key form */
    "KEY=%s%cACT=%s%cDSC=%s%cPRI=%s%cRAD=%d%cCRDRAT=%d%cSUN=%s%cMON=%s%cTUE=%s%c"
    "WED=%s%cTHU=%s%cFRI=%s%cSAT=%s%c";
static char key_spec[] =  /* Field constraints for the key form */
    "KEY(MIN=1 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) DSC "
    "PRI(ALT=None ALT=Low ALT=Medium ALT=High ALT=Top MULTICHOICE) "
    "RAD(MIN=0 MAX=32767) CRDRAT(MIN=-32768 MAX=32767) SUN MON TUE WED THU FRI "
    "SAT DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char grant_fmt[] = "GNT=%s%cACT=%s%cDSC=%s%cGC=%s%cGK1=%s%cGK2=%s%cGK3=%s%cSUN=%s%cMON=%s%c"  /* Initial field values for the grant form */
                          "TUE=%s%cWED=%s%cTHU=%s%cFRI=%s%cSAT=%s%c";
static char grant_spec[] =  /* Field constraints for the grant form */
    "GNT(MIN=1 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) DSC GC GK1 GK2 GK3 SUN "
    "MON TUE WED THU FRI SAT DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char lock_fmt[] = "LCK=%s%cEXP=%s%cSHW=%s%cDAT=%s%cTIM=%s%c";  /* Initial field values for the lock form */
static char lock_spec[] =  /* Field constraints for the lock form */
    "LCK(MIN=3) EXP(ALT=NO ALT=YES MULTICHOICE) SHW(ALT=NO ALT=YES MULTICHOICE) "
    "DAT TIM DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char words_fmt[] =  /* Initial field values for the words form */
    "ID=%s%cNAM=%s%cAD1=%s%cAD2=%s%cAD3=%s%cAD4=%s%cPW=%s%cW1=%s%cW2=%s%cW3=%s%c"
    "W4=%s%cW5=%s%cW6=%s%cKNUM=%s%cN1=%s%cN2=%s%cN3=%s%cN4=%s%cN5=%s%cN6=%s%c";
static char words_spec[] = "ID(ALT=NO ALT=YES MULTICHOICE) NAM(ALT=NO ALT=YES MULTICHOICE) "  /* Field constraints for the words form */
                           "AD1(ALT=NO ALT=YES MULTICHOICE) AD2(ALT=NO ALT=YES MULTICHOICE) "
                           "AD3(ALT=NO ALT=YES MULTICHOICE) AD4(ALT=NO ALT=YES MULTICHOICE) "
                           "PW(ALT=NO ALT=YES MULTICHOICE) W1 W2 W3 W4 W5 W6 "
                           "KNUM(ALT=NO ALT=YES MULTICHOICE) N1 N2 N3 N4 N5 N6 "
                           "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char spy_fmt[] = "SNG=%s%cU1=%s%cU2=%s%cU3=%s%cU4=%s%cU5=%s%cU6=%s%cU7=%s%cU8=%s%cU9=%s%c"  /* Initial field values for the spy form */
                        "U10=%s%cU11=%s%cU12=%s%cU13=%s%cU14=%s%cU15=%s%cU16=%s%cU17=%s%cU18=%s%c"
                        "U19=%s%cU20=%s%cU21=%s%cU22=%s%cU23=%s%cU24=%s%cU25=%s%cU26=%s%cU27=%s%c"
                        "U28=%s%cU29=%s%cU30=%s%c";
static char spy_spec[] =  /* Field constraints for the spy form */
    "SNG(ALT=NO ALT=YES MULTICHOICE) U1 U2 U3 U4 U5 U6 U7 U8 U9 U10 U11 U12 U13 "
    "U14 U15 U16 U17 U18 U19 U20 U21 U22 U23 U24 U25 U26 U27 U28 U29 U30 "
    "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char pseudo_fmt[] =  /* Initial field values for the pseudo form */
    "SEX=%s%cANS=%s%cAGE=%s%cIP=%s%cNOT=%s%cTOT=%s%cPAD=%s%cFRE=%s%cANT=%s%c";
static char pseudo_spec[] =  /* Field constraints for the pseudo form */
    "SEX(MIN=2) ANS(MIN=2) AGE(MIN=2) IP(MIN=2) NOT(MIN=2) TOT(MIN=2) PAD(MIN=2) "
    "FRE(MIN=2) ANT(MIN=2) DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
static char guest_fmt[] = "KY1=%s%cKY2=%s%c";  /* Initial field values for the guest form */
static char guest_spec[] = "KY1 KY2 DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";  /* Field constraints for the guest form */

struct config_rec {
  char userid[30];  /* Account identifier */
  char module_name[25];  /* Host module identifier */
#ifdef GCWINNT
  SHORT demo_start;  /* Date the evaluation period began */
  SHORT demo_last;  /* Last date recorded during evaluation */
  SHORT demo_days;  /* Days recorded for the evaluation period */
#else
  int demo_start;  /* Date the evaluation period began */
  int demo_last;  /* Last date recorded during evaluation */
  int demo_days;  /* Days recorded for the evaluation period */
#endif
  char actcod[8];  /* Module activation field */
#ifdef GCWINNT
  SHORT options;  /* Enabled configuration options */
#else
  int options;  /* Enabled configuration options */
#endif
  char master_key[16];  /* Key granting administrative access */
  long newuser;  /* Signup policy flags */
  char min_age;  /* Lower age limit at signup */
  char max_age;  /* Upper age limit at signup */
  char newuser_punish;  /* Action for a failed signup check */
  char bad_words[467];  /* Terms rejected during validation */
  char bad_phones[467];  /* Phone entries rejected during validation */
  char forward_to[5][30];  /* Accounts receiving forwarded notices */
  char page_limit;  /* Maximum pages allowed */
  char page_punish;  /* Action after exceeding the page limit */
  char class_cmd[16];  /* Command word for class */
  char class_free_key[16];  /* Key exempting callers from class checks */
  char line_free_key[16];  /* Key exempting callers from line checks */
  char idle_free_key[16];  /* Key exempting callers from idle checks */
  char invisible_key[16];  /* Access key for invisible */
  char max_logons;  /* Limit on simultaneous logins */
  char bump_minutes;  /* Time threshold for displacing a caller */
  char idle_cmd[16];  /* Command word for idle */
  char idle_key[16];  /* Access key for idle */
  long rodent;  /* Abuse prevention flags */
  char spy_users[30][30];  /* Accounts selected for session logging */
  char baud_cmd[16];  /* Command word for baud */
  char baud_key[16];  /* Access key for baud */
  char class_key[16];  /* Access key for class */
  char email_fields[20];  /* Fields checked for an email address */
  char dup_fields[30];  /* Account fields checked for duplicates */
  char baud2_cmd[16];  /* Command word for baud2 */
  char baud2_key[16];  /* Access key for baud2 */
#ifdef GCWINNT
  SHORT lockout_len;  /* Duration of a lockout */
  SHORT input_limit;  /* Maximum permitted input */
#else
  int lockout_len;  /* Duration of a lockout */
  int input_limit;  /* Maximum permitted input */
#endif
  char input_punish;  /* Action after exceeding the input limit */
  char enter_limit;  /* Limit on repeated input */
  char sex_key[9];  /* Access key for sex */
  char ansi_key[9];  /* Access key for ansi */
  char age_key[9];  /* Access key for age */
  char spare_key[9];  /* Access key for spare */
  char tele_module[25];  /* Teleconference module name */
  char spare_word[2];  /* Reserved record bytes */
#ifdef GCWINNT
  SHORT lock_minutes;  /* Length of the lock in minutes */
#else
  int lock_minutes;  /* Length of the lock in minutes */
#endif
  char protect_key[16];  /* Access key for protect */
  char ad_file[13];  /* Advertisement file to display */
  char ip_key[9];  /* Access key for ip */
  char guest_keys[77];  /* Keys available to guest users */
  char guest_keys2[77];  /* Additional guest access keys */
  char time_cmd[16];  /* Command word for time */
  char time_key[16];  /* Access key for time */
#ifdef GCWINNT
  SHORT bump_type;  /* Selects per-call or daily time accounting */
#else
  int bump_type;  /* Selects per-call or daily time accounting */
#endif
  char mail_cmd[16];  /* Command word for mail */
  char mail_key[16];  /* Access key for mail */
#ifdef GCWINNT
  SHORT ip_field;  /* Account field used for the IP address */
  SHORT bad_pswd_max;  /* Failed password limit */
  SHORT pswd_lock_len;  /* Lock duration after failed passwords */
#else
  int ip_field;  /* Account field used for the IP address */
  int bad_pswd_max;  /* Failed password limit */
  int pswd_lock_len;  /* Lock duration after failed passwords */
#endif
  char month_cmd[16];  /* Command word for month */
  char month_key[16];  /* Access key for month */
  char not_key[9];  /* Prefix for a negated key test */
  char tcreds_key[9];  /* Access key for tcreds */
  char pcreds_key[9];  /* Access key for pcreds */
  char fcreds_key[9];  /* Access key for fcreds */
  char anti_key[9];  /* Prefix for a key with an ANTI override */
  char line_cmd[16];  /* Command word for line */
  char line_key[16];  /* Access key for the line */
  char spare[1325];  /* Reserved record space */
};

struct class_rec {
  char key[2];  /* Record type prefix for database lookups */
  char name[30];  /* Lookup name for the class record */
  char desc[61];  /* Description shown in the editor */
  char hours[7][24];  /* Schedule of permitted hours */
#ifdef GCWINNT
  SHORT locked_limit;  /* Limit for locked lines */
  SHORT unlocked_limit;  /* Limit for unlocked lines */
  SHORT full_limit;  /* Limit when the system is full */
  SHORT flags;  /* Option and status bits */
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
#else
  int locked_limit;  /* Limit for locked lines */
  int unlocked_limit;  /* Limit for unlocked lines */
  int full_limit;  /* Limit when the system is full */
  int flags;  /* Option and status bits */
  int create_date;  /* Date the record was created */
  int create_time;  /* Time the record was created */
  int change_date;  /* Date of the last edit */
  int change_time;  /* Time of the last edit */
#endif
  char spare[723];  /* Reserved record space */
};

struct line_rec {
  char key[2];  /* Record type prefix for database lookups */
  char name[30];  /* Lookup name for the line record */
  char desc[61];  /* Description shown in the editor */
  char channels[77];  /* Channels covered by the rule */
  char accept_keys[77];  /* Keys permitting access */
  char reject_keys[77];  /* Keys denying access */
  char give_keys[3][16];  /* Keys assigned by the grant */
#ifdef GCWINNT
  SHORT flags;  /* Option and status bits */
  USHORT min_baud;  /* Minimum connection speed */
  SHORT idle_limit;  /* Inactivity threshold */
  SHORT max_time;  /* Upper session time limit */
  SHORT min_time;  /* Minimum session allowance */
#else
  int flags;  /* Option and status bits */
  int min_baud;  /* Minimum connection speed */
  int idle_limit;  /* Inactivity threshold */
  int max_time;  /* Upper session time limit */
  int min_time;  /* Minimum session allowance */
#endif
  char hours[7][24];  /* Schedule of permitted hours */
#ifdef GCWINNT
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
  USHORT credit_rate;  /* Credit adjustment for the session */
  USHORT full_percent;  /* Occupancy threshold for a full system */
#else
  int create_date;  /* Date the record was created */
  int create_time;  /* Time the record was created */
  int change_date;  /* Date of the last edit */
  int change_time;  /* Time of the last edit */
  int credit_rate;  /* Credit adjustment for the session */
  unsigned full_percent;
#endif
  char spare[438];  /* Reserved record space */
};

struct ip_rec {
  char key[2];  /* Record type prefix for database lookups */
  char ip_class[30];  /* Class associated with an IP rule */
  char ip[16];  /* IP address under consideration */
  char name[31];  /* Lookup name for the ip record */
  char domain[31];  /* Host domain for matching */
  char scope[61];  /* Range of entries covered by the rule */
  char start_class[16];  /* Initial account class */
  char give_class[16];  /* Class assigned by the grant */
  char perm_class[16];  /* Permanent account class */
  char ignore_key[16];  /* Access key for ignore */
  char keys[3][16];  /* Access keys for this entry */
  long free_credits;  /* Balance of free credits */
  long paid_credits;  /* Balance of paid credits */
#ifdef GCWINNT
  SHORT flags;  /* Option and status bits */
#else
  int flags;  /* Option and status bits */
#endif
  long accepted;  /* Connections accepted */
  long denied;  /* Connections denied */
#ifdef GCWINNT
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
#else
  int create_date;  /* Date the record was created */
  int create_time;  /* Time the record was created */
  int change_date;  /* Date of the last edit */
  int change_time;  /* Time of the last edit */
#endif
  char spare[691];  /* Reserved record space */
};

struct key_rec {
  char key[2];  /* Record type prefix for database lookups */
  char name[30];  /* Lookup name for the key record */
  char desc[61];  /* Description shown in the editor */
  char hours[7][24];  /* Schedule of permitted hours */
#ifdef GCWINNT
  SHORT flags;  /* Option and status bits */
  SHORT priority;  /* Priority assigned to the caller */
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
  SHORT radius_minutes;  /* RADIUS session allowance in minutes */
  SHORT credit_rate;  /* Credit adjustment for the session */
#else
  int flags;  /* Option and status bits */
  int priority;  /* Priority assigned to the caller */
  int create_date;  /* Date the record was created */
  int create_time;  /* Time the record was created */
  int change_date;  /* Date of the last edit */
  int change_time;  /* Time of the last edit */
  int radius_minutes;  /* RADIUS session allowance in minutes */
  int credit_rate;  /* Credit adjustment for the session */
#endif
  char spare[723];  /* Reserved record space */
};

struct grant_rec {
  char key[2];  /* Record type prefix for database lookups */
  char name[30];  /* Lookup name for the grant record */
  char desc[61];  /* Description shown in the editor */
#ifdef GCWINNT
  SHORT flags;  /* Option and status bits */
#else
  int flags;  /* Option and status bits */
#endif
  char class_name[16];  /* Account class selected by the rule */
  char keys[3][16];  /* Access keys for this entry */
  char hours[7][24];  /* Schedule of permitted hours */
#ifdef GCWINNT
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
#else
  int create_date;  /* Date the record was created */
  int create_time;  /* Time the record was created */
  int change_date;  /* Date of the last edit */
  int change_time;  /* Time of the last edit */
#endif
  char spare[665];  /* Reserved record space */
};

struct lock_rec {
  char key[2];  /* Record type prefix for database lookups */
  char userid[30];  /* Account identifier */
#ifdef GCWINNT
  SHORT flags;  /* Option and status bits */
  USHORT expire_date;  /* Date the entry expires */
  USHORT expire_time;  /* Time the entry expires */
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
#else
  int flags;  /* Option and status bits */
  int expire_date;  /* Date the entry expires */
  int expire_time;  /* Time the entry expires */
  int create_date;  /* Date the record was created */
  int create_time;  /* Time the record was created */
  int change_date;  /* Date of the last edit */
  int change_time;  /* Time of the last edit */
#endif
  char reason[801];  /* Explanation for the lock */
  char spare[153];  /* Reserved record space */
};

struct note_rec {
  char key[2];  /* Record type prefix for database lookups */
  char name[30];  /* Lookup name for the note record */
#ifdef GCWINNT
  SHORT flags;  /* Option and status bits */
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
#else
  int flags;  /* Option and status bits */
  int create_date;  /* Date the record was created */
  int create_time;  /* Time the record was created */
  int change_date;  /* Date of the last edit */
  int change_time;  /* Time of the last edit */
#endif
  char text[881];  /* Text stored with the record */
  char spare[77];  /* Reserved record space */
};

struct time_rec {
  char key[2];  /* Record type prefix for database lookups */
  char userid[30];  /* Account identifier */
#ifdef GCWINNT
  SHORT flags;  /* Option and status bits */
  SHORT minutes[366];  /* Minutes online for each day of the year */
#else
  int flags;  /* Option and status bits */
  int minutes[366];  /* Minutes online for each day of the year */
#endif
  long new_mail;  /* Unread messages */
  long total_mail;  /* Total messages */
#ifdef GCWINNT
  USHORT start_date;  /* Date the entry takes effect */
  SHORT bad_passwords;  /* Failed password attempts */
  char spare[212];  /* Reserved record space */
#else
  int start_date;  /* Date the entry takes effect */
  int bad_passwords;  /* Failed password attempts */
  char spare[222];  /* Reserved record space */
#endif
};

struct ctl_user {
  char state;  /* Current processing state */
  long flags;  /* Option and status bits */
#ifdef GCWINNT
  SHORT priority;  /* Priority assigned to the caller */
  SHORT bump_score;  /* Ranking used to choose a caller to disconnect */
  SHORT idle_secs;  /* Elapsed time without input in seconds */
  SHORT page_count;  /* Pages counted against the limit */
  SHORT input_count;  /* Input counted against the limit */
  SHORT line_rate;  /* Line contribution to the credit rate */
  SHORT key_rate;  /* Key contribution to the credit rate */
  SHORT message;  /* Message number for the current action */
  SHORT target;  /* Target of the current action */
#else
  int priority;  /* Priority assigned to the caller */
  int bump_score;  /* Ranking used to choose a caller to disconnect */
  int idle_secs;  /* Elapsed time without input in seconds */
  int page_count;  /* Pages counted against the limit */
  int input_count;  /* Input counted against the limit */
  int line_rate;  /* Line contribution to the credit rate */
  int key_rate;  /* Key contribution to the credit rate */
  int message;  /* Message number for the current action */
  int target;  /* Target of the current action */
#endif
  char line_key[20];  /* Access key for the line */
  FILE *log;  /* Open log stream */
  unsigned long baud_low;  /* Sum of speeds for lower speed calls */
  unsigned long baud_high;  /* Sum of speeds for higher speed calls */
#ifdef GCWINNT
  USHORT calls_low;  /* Calls in the lower speed group */
  USHORT calls_high;  /* Calls in the higher speed group */
  USHORT minutes_low;  /* Minutes accumulated by lower speed calls */
  USHORT minutes_high;  /* Minutes accumulated by higher speed calls */
  USHORT max_baud;  /* Highest connection speed */
  USHORT min_baud;  /* Minimum connection speed */
#else
  unsigned calls_low;
  unsigned calls_high;
  unsigned minutes_low;
  unsigned minutes_high;
  unsigned max_baud;
  unsigned min_baud;
#endif
  long position;  /* Saved position for this line */
};

struct ctl_status {
#ifdef GCWINNT
  SHORT state;  /* Current processing state */
  SHORT rejected;  /* Rejected connection count */
  SHORT turned_away;  /* Connections denied */
  SHORT tcpip;  /* TCP/IP connection state */
  SHORT controlled;  /* Number of lines managed by CONTROL */
  SHORT signups;  /* New accounts created */
  SHORT tries;  /* Attempts recorded so far */
  SHORT yearday;  /* Day index within the year */
  SHORT radius;  /* RADIUS allowance in minutes */
  SHORT in_use;  /* Matching lines currently occupied */
  SHORT lines;  /* Number of lines matching the selection */
#else
  int state;  /* Current processing state */
  int rejected;  /* Rejected connection count */
  int turned_away;  /* Connections denied */
  int tcpip;  /* TCP/IP connection state */
  int controlled;  /* Number of lines managed by CONTROL */
  int signups;  /* New accounts created */
  int tries;  /* Attempts recorded so far */
  int yearday;  /* Day index within the year */
  int radius;  /* RADIUS allowance in minutes */
  int in_use;  /* Matching lines currently occupied */
  int lines;  /* Number of lines matching the selection */
#endif
  char spare[18];  /* Reserved record space */
};

struct ctl_vda {
  int parent;  /* Parent entry */
  long position;  /* Saved position for this line */
  char key[128];  /* Access key being checked */
  char text[128];  /* Text stored with the record */
  FILE *fp;  /* Open file stream */
  struct usracc acct;
  char answers[4096];  /* Field values returned by the editor */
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
extern DFAFILE *ctlbt;  /* DFA handle for CONTROL records */
extern HMCVFILE ctlmb;  /* CONTROL message catalog */
#else
extern struct btvblk *ctlbt;  /* Btrieve handle for CONTROL records */
extern FILE *ctlmb;  /* CONTROL message catalog */
#endif
extern char tcpip_var[];  /* Text variable for the TCP/IP address */
extern struct ctl_status ctl;  /* Shared CONTROL runtime state */
extern long ctl_flags;  /* Active CONTROL options */
extern struct config_rec config;  /* Module configuration in memory */
extern struct ctl_user *ctlusr;  /* Session state indexed by channel */
