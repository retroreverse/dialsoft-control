/****************************************************************************/
/*     File: CTRL.H                                                         */
/*  Purpose: DialSoft CONTROL - records, flags and prototypes               */
/****************************************************************************/

#include <windows.h>
#include <stdarg.h>
#include "gcomm.h"
#include "majorbbs.h"
#include "fsdbbs.h"
#include "gme.h"
#include "dialctrl.h"

struct config_rec {
  char userid[30];  /* Account identifier */
  char module_name[25];  /* Host module identifier */
  SHORT demo_start;  /* Date the evaluation period began */
  SHORT demo_last;  /* Last date recorded during evaluation */
  SHORT demo_days;  /* Days recorded for the evaluation period */
  char actcod[8];  /* Module activation field */
  SHORT options;  /* Enabled configuration options */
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
  SHORT lockout_len;  /* Duration of a lockout */
  SHORT input_limit;  /* Maximum permitted input */
  char input_punish;  /* Action after exceeding the input limit */
  char enter_limit;  /* Limit on repeated input */
  char sex_key[9];  /* Access key for sex */
  char ansi_key[9];  /* Access key for ansi */
  char age_key[9];  /* Access key for age */
  char spare_key[9];  /* Access key for spare */
  char tele_module[25];  /* Teleconference module name */
  char spare_word[2];  /* Reserved record bytes */
  SHORT lock_minutes;  /* Length of the lock in minutes */
  char protect_key[16];  /* Access key for protect */
  char ad_file[13];  /* Advertisement file to display */
  char ip_key[9];  /* Access key for ip */
  char guest_keys[77];  /* Keys available to guest users */
  char guest_keys2[77];  /* Additional guest access keys */
  char time_cmd[16];  /* Command word for time */
  char time_key[16];  /* Access key for time */
  SHORT bump_type;  /* Selects per-call or daily time accounting */
  char mail_cmd[16];  /* Command word for mail */
  char mail_key[16];  /* Access key for mail */
  SHORT ip_field;  /* Account field used for the IP address */
  SHORT bad_pswd_max;  /* Failed password limit */
  SHORT pswd_lock_len;  /* Lock duration after failed passwords */
  char month_cmd[16];  /* Command word for month */
  char month_key[16];  /* Access key for month */
  char not_key[9];  /* Prefix for a negated key test */
  char tcreds_key[9];  /* Access key for tcreds */
  char pcreds_key[9];  /* Access key for pcreds */
  char fcreds_key[9];  /* Access key for fcreds */
  char anti_key[9];  /* Prefix for a key with an ANTI override */
  char line_cmd[16];  /* Command word for line */
  char line_key[16];  /* Access key for the line */
  int global_max_ip;
  char exclude_ip[10][16];
  char callerid_cmd[16];  /* Command word for callerid */
  char callerid_key[16];  /* Access key for callerid */
  char spare[1136];  /* Reserved record space */
};

struct class_rec {
  char key[2];  /* Record type prefix for database lookups */
  char name[30];  /* Lookup name for the class record */
  char desc[61];  /* Description shown in the editor */
  char hours[7][24];  /* Schedule of permitted hours */
  SHORT locked_limit;  /* Limit for locked lines */
  SHORT unlocked_limit;  /* Limit for unlocked lines */
  SHORT full_limit;  /* Limit when the system is full */
  SHORT flags;  /* Option and status bits */
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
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
  SHORT flags;  /* Option and status bits */
  USHORT min_baud;  /* Minimum connection speed */
  SHORT idle_limit;  /* Inactivity threshold */
  SHORT max_time;  /* Upper session time limit */
  SHORT min_time;  /* Minimum session allowance */
  char hours[7][24];  /* Schedule of permitted hours */
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
  USHORT credit_rate;  /* Credit adjustment for the session */
  USHORT full_percent;  /* Occupancy threshold for a full system */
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
  SHORT flags;  /* Option and status bits */
  long accepted;  /* Connections accepted */
  long denied;  /* Connections denied */
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
  char max_callers;
  char spare[690];  /* Reserved record space */
};

struct key_rec {
  char key[2];  /* Record type prefix for database lookups */
  char name[30];  /* Lookup name for the key record */
  char desc[61];  /* Description shown in the editor */
  char hours[7][24];  /* Schedule of permitted hours */
  SHORT flags;  /* Option and status bits */
  SHORT priority;  /* Priority assigned to the caller */
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
  SHORT radius_minutes;  /* RADIUS session allowance in minutes */
  SHORT credit_rate;  /* Credit adjustment for the session */
  char spare[723];  /* Reserved record space */
};

struct grant_rec {
  char key[2];  /* Record type prefix for database lookups */
  char name[30];  /* Lookup name for the grant record */
  char desc[61];  /* Description shown in the editor */
  SHORT flags;  /* Option and status bits */
  char class_name[16];  /* Account class selected by the rule */
  char keys[3][16];  /* Access keys for this entry */
  char hours[7][24];  /* Schedule of permitted hours */
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
  char spare[665];  /* Reserved record space */
};

struct lock_rec {
  char key[2];  /* Record type prefix for database lookups */
  char userid[30];  /* Account identifier */
  SHORT flags;  /* Option and status bits */
  USHORT expire_date;  /* Date the entry expires */
  USHORT expire_time;  /* Time the entry expires */
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
  char reason[801];  /* Explanation for the lock */
  char spare[153];  /* Reserved record space */
};

struct note_rec {
  char key[2];  /* Record type prefix for database lookups */
  char name[30];  /* Lookup name for the note record */
  SHORT flags;  /* Option and status bits */
  USHORT create_date;  /* Date the record was created */
  USHORT create_time;  /* Time the record was created */
  USHORT change_date;  /* Date of the last edit */
  USHORT change_time;  /* Time of the last edit */
  char text[881];  /* Text stored with the record */
  char spare[77];  /* Reserved record space */
};

struct time_rec {
  char key[2];  /* Record type prefix for database lookups */
  char userid[30];  /* Account identifier */
  SHORT flags;  /* Option and status bits */
  SHORT minutes[366];  /* Minutes online for each day of the year */
  long new_mail;  /* Unread messages */
  long total_mail;  /* Total messages */
  USHORT start_date;  /* Date the entry takes effect */
  SHORT bad_passwords;  /* Failed password attempts */
  char spare[212];  /* Reserved record space */
};

struct ctl_user {
  char state;  /* Current processing state */
  long flags;  /* Option and status bits */
  SHORT priority;  /* Priority assigned to the caller */
  SHORT bump_score;  /* Ranking used to choose a caller to disconnect */
  SHORT idle_secs;  /* Elapsed time without input in seconds */
  SHORT page_count;  /* Pages counted against the limit */
  SHORT input_count;  /* Input counted against the limit */
  SHORT line_rate;  /* Line contribution to the credit rate */
  SHORT key_rate;  /* Key contribution to the credit rate */
  SHORT message;  /* Message number for the current action */
  SHORT target;  /* Target of the current action */
  char line_key[20];  /* Access key for the line */
  FILE *log;  /* Open log stream */
  unsigned long baud_low;  /* Sum of speeds for lower speed calls */
  unsigned long baud_high;  /* Sum of speeds for higher speed calls */
  USHORT calls_low;  /* Calls in the lower speed group */
  USHORT calls_high;  /* Calls in the higher speed group */
  USHORT minutes_low;  /* Minutes accumulated by lower speed calls */
  USHORT minutes_high;  /* Minutes accumulated by higher speed calls */
  USHORT max_baud;  /* Highest connection speed */
  USHORT min_baud;  /* Minimum connection speed */
  long position;  /* Saved position for this line */
};

struct ctl_status {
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
  char spare[18];  /* Reserved record space */
};

struct ctl_vda {
  int parent;  /* Parent entry */
  long position;  /* Saved position for this line */
  char key[256];  /* Access key being checked */
  char text[256];  /* Text stored with the record */
  FILE *fp;  /* Open file stream */
  struct usracc acct;
  char answers[4096];  /* Field values returned by the editor */
};

#define CLASS                   ((struct class_rec *)ctrlbt->data)
#define LINE                    ((struct line_rec *)ctrlbt->data)
#define IPREC                   ((struct ip_rec *)ctrlbt->data)
#define KEYREC                  ((struct key_rec *)ctrlbt->data)
#define GRANT                   ((struct grant_rec *)ctrlbt->data)
#define LOCK                    ((struct lock_rec *)ctrlbt->data)
#define NOTE                    ((struct note_rec *)ctrlbt->data)
#define TIMREC                  ((struct time_rec *)ctrlbt->data)
#define setflag(on, word, flag) ((on) ? ((word) |= (flag)) : ((word) &= ~(flag)))

#define RECSIZ    1000 // record length of DIALCTRL.DAT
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

/* DialCTRL */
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

/* ctrllst[].flags */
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
#define USRCHECK  0x8000L // inside ctrl_chkacc

/* ctrllst[].state */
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

#define ansion(unum) (uacoff(unum)->ansifl & ANSON)

#define PRODUCT 16     // CONTROL, for the activation check
#define ACTGOOD 0x0100 // result of dialact for a good code
#define DEMOREG  10     // config.demo_days of a registered copy
#define DEMOOVER 15     // config.demo_days once the demo has expired

#define ACCREC ((struct usracc *)accbb->data)
#define TMPKEY ((struct key_rec *)vdatmp)
#define vda    ((struct ctl_vda *)vdaptr)

char *fnroot(char *filename);
/* Exported, in the order of their ordinals. */
void EXPORT init__dialctrl(void);
void EXPORT usrsts(void);
int EXPORT key_check(void);
int EXPORT new_check(char *result);
int EXPORT class_check(void);
void EXPORT grant_check(int remove);
void EXPORT ctrl_hdlcon(void);
void EXPORT ctrl_emlsdrou(void);
int EXPORT DIA__RADIUS(char *userid);
long EXPORT DIA__RADTIME(void);

int ctrl_chkacc(void);
GBOOL ctrl_vallon(void);
int ctrl_chkuid(char *userid);
int ctrl_chkpsw(char *password);
void tlcbomb(void);
void ctrl_dfsthn(void);
void ctrl_newmsghook(char *work, struct message *msg, char *text);
void ctrl_decusr(void);
void CSUserConnect(void);
GBOOL ulogon(void);
GBOOL uinput(void);
void uhngup(void);
void cleanup(void);
void udeltd(char *userid);
void shtdwn(void);
int glogbl(void);
void goback(void);
void regpks(void);
int get_ipcontrol(int *host);
char *get_matching_ipcontrol(char *address);
void ctrl_reset(void);
void logit(char *text, long number);
char *insrt_comma(long number);
SHORT fullperc(void);
char *tvar_idletime(void);
char *tvar_priority(void);
char *tvar_fromhost(void);
char *tvar_fullperc(void);
char *tvar_kill(void);
char *tvar_creditrate(void);
char *tvar_ipaddr(void);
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
char *tvar_1(void);
char *tvar_2(void);
char *tvar_3(void);
char *tvar_4(void);
char *tvar_5(void);
char *tvar_newmails(void);
char *tvar_totalmails(void);
void coptions(void);
int cvfy(int fldno, char *answer);
void cfinish(SHORT save);
void globaloptions(void);
int globalvfy(int fldno, char *answer);
void globalfinish(SHORT save);
void newoptions(void);
int newvfy(int fldno, char *answer);
void newfinish(SHORT save);
void lineoptions(int add);
int linevfy(int fldno, char *answer);
void linefinish(SHORT save);
void classoptions(int add);
int classvfy(int fldno, char *answer);
void classfinish(SHORT save);
void rodentoptions(void);
int rodentvfy(int fldno, char *answer);
void rodentfinish(SHORT save);
void tcpipoptions(int add);
int tcpipvfy(int fldno, char *answer);
void tcpipfinish(SHORT save);
void miscoptions(void);
int miscvfy(int fldno, char *answer);
void miscfinish(SHORT save);
void keyoptions(int add);
int keyvfy(int fldno, char *answer);
void keyfinish(SHORT save);
void grantoptions(int add);
int grantvfy(int fldno, char *answer);
void grantfinish(SHORT save);
void lockoptions(int add);
int lockvfy(int fldno, char *answer);
void lockfinish(SHORT save);
void killoptions(void);
void killfinish(SHORT save);
void logoptions(void);
int logvfy(int fldno, char *answer);
void logfinish(SHORT save);
void pseudooptions(void);
int pseudovfy(int fldno, char *answer);
void pseudofinish(SHORT save);
void radiusoptions(void);
int radiusvfy(int fldno, char *answer);
void radiusfinish(SHORT save);

int dialact(char *code, char *serial, int product);
int check_gen(int product);
char *create_filename(char *userid);
void init_radiuscrap(void);
void add_callerid(char *userid, char *callerid);
void remove_callerid(char *userid);
void list_callerids(void);
char *long_date(char *date);
void setday(char *hours, char *text);
SHORT tvarfinish(SHORT quit);
void EXPORT DebugLog(char *format, ...);
GBOOL at_maxfromip(char *ip, int limit);
int excluded_ip(char *address);

extern char miscfmt[], miscfsp[], cfmt[], cfsp[], globalfmt[], globalfsp[], newfmt[], newfsp[], linefmt[], linefsp[], classfmt[], classfsp[], rodentfmt[], rodentfsp[], tcpipfmt[], tcpipfsp[], keyfmt[], keyfsp[], grantfmt[], grantfsp[], lockfmt[], lockfsp[], killfmt[], killfsp[], logfmt[], logfsp[], pseudofmt[], pseudofsp[], radiusfmt[], radiusfsp[];
extern char *npuns[], *ppuns[], *priorities[], *grouptypes[],
    *bumptypes[], *ipfields[];
extern char g_buffer1[];  /* Shared text workspace */
extern DFAFILE *ctrlbt;  /* DFA handle for CONTROL records */
extern HMCVFILE ctrlmb;  /* CONTROL message catalog */
extern char tcpipvar[];  /* Text variable for the caller's IP address */
extern struct ctl_status ctrlints;  /* Shared CONTROL runtime state */
extern long DialCTRL;  /* Module option bits */
extern struct config_rec config;  /* Module configuration in memory */
extern struct ctl_user *ctrllst;  /* CONTROL state indexed by channel */
