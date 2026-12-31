/****************************************************************************/
/*     File: CTRL.C                                                         */
/*  Purpose: DialSoft CONTROL - module entry points, logon control and menus*/
/****************************************************************************/

#include "CTRL.H"

extern HINSTANCE radiusdll; // RADIUS.C

static void start_cycle(int substt);
static void end_cycle(void);
static int reject_logon(void);
static int check_lock(void);
static void every_second(void);
static void every_minute(void);
static void every_2minutes(void);
static void check_users(int taskid);
static void check_rates(int taskid);
static void poll_baud(void);
static void poll_classes(void);
static void poll_lines(void);
static void end_poll(int msgnum);
static void show_menu(void);
static void main_menu(void);
static int in_scope(int host);
static void define_line(void);
static int count_matches(char *text, char *words);
static int load_account(void);
static void list_records(void);
static int sex_key(int unum, const char *lock);
static int not_key(int unum, const char *lock);
static int ansi_key(int unum, const char *lock);
static int ip_key(int unum, const char *lock);
static int number_key(int unum, const char *lock);
static int anti_key(int unum, const char *lock);
static void audit(char *text, int style);
static void lock_user(SHORT minutes, char *reason, char show);
static int show_ad(void);
static void file_output(FILE *fp);
static void show_time(char *userid);
static void show_month(char *userid, int month);
static void get_times(char *userid, int newuser);
static int one_case(char *text);
static int is_online(char *userid);
static SHORT line_usage(char *line_key);
static int user_has_key(char *userid, char *lock);

char cfmt[] =  /* Initial field values for the main form */
    "ACT=%s%cSYS=%s%cLOG=%s%cLPKEY=%s%cCPKEY=%s%cIPKEY=%s%cINVKEY=%s%cPRTK=%s%c"
    "PRT=%s%cDB=%s%cMULT=%d%cBMPT=%s%cBMP=%d%cLCK=%d%cUNGST=%s%cAD=%s%cLGN=%s%c"
    "LGF=%s%cIP=%s%cBO=%s%c";
char cfsp[] =  /* Field constraints for the main form */
    "ACT SYS(MIN=1) LOG(ALT=NO ALT=YES MULTICHOICE) LPKEY(MIN=1) CPKEY(MIN=1) "
    "IPKEY(MIN=1) INVKEY PRTK(MIN=1) PRT(ALT=NO ALT=YES MULTICHOICE) DB "
    "MULT(MIN=1 MAX=4) BMPT(ALT=Time/Call ALT=Time/Day MULTICHOICE) "
    "BMP(MIN=0 MAX=255) LCK(MIN=0 MAX=60) UNGST(ALT=NO ALT=YES MULTICHOICE) "
    "AD(MIN=4) LGN(ALT=NO ALT=YES MULTICHOICE) LGF(ALT=NO ALT=YES MULTICHOICE) "
    "IP(ALT=None ALT=Company ALT=StreetAddress ALT=City/State ALT=Country ALT=PhoneNumber MULTICHOICE) "
    "BO(ALT=NO ALT=YES MULTICHOICE) DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
char globalfmt[] =  /* Initial field values for the global form */
    "CCMD=%s%cCKEY=%s%cICMD=%s%cIKEY=%s%cBCMD=%s%cBKEY=%s%cBCMD2=%s%cBKEY2=%s%c"
    "TCMD=%s%cTKEY=%s%cMCMD=%s%cMKEY=%s%cM2CMD=%s%cM2KEY=%s%cLCMD=%s%cLKEY=%s%c"
    "CIDCMD=%s%cCIDKEY=%s%c";
char globalfsp[] =  /* Field constraints for the global form */
    "CCMD(MIN=2) CKEY ICMD(MIN=2) IKEY BCMD(MIN=2) BKEY BCMD2(MIN=2) BKEY2 "
    "TCMD(MIN=2) TKEY MCMD(MIN=2) MKEY M2CMD(MIN=2) M2KEY LCMD(MIN=2) LKEY "
    "CIDCMD(MIN=2) CIDKEY "
    "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
char newfmt[] =  /* Initial field values for the signup form */
    "RUL=%s%cPUN=%s%cNAM=%s%cADR=%s%cALP=%s%cAGE=%s%cMNAG=%d%cMXAG=%d%cPID=%s%c"
    "PNAM=%s%cPAD1=%s%cPAD2=%s%cPAD3=%s%cPAD4=%s%cPPW=%s%cE1=%s%cE2=%s%cE3=%s%c"
    "E4=%s%cE5=%s%cEML=%s%cDB=%s%cDBPUN=%s%c";
char newfsp[] =  /* Field constraints for the signup form */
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
char linefmt[] =  /* Initial field values for the line form */
    "GRP=%s%cACT=%s%cDSC=%s%cLIN=%s%cKY1=%s%cKY2=%s%cFULL=%s%cCCTRL=%s%cCS=%s%c"
    "PK1=%s%cPK2=%s%cPK3=%s%cMNBD=%d%cMXTM=%d%cMNTM=%d%cIDLE=%d%cCRDRAT=%d%c"
    "FULLPERC=%d%c";
char linefsp[] =  /* Field constraints for the line form */
    "GRP(MIN=3 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) DSC LIN(MIN=1) KY1 KY2 "
    "FULL(ALT=NO ALT=YES MULTICHOICE) CCTRL(ALT=NO ALT=YES MULTICHOICE) "
    "CS(ALT=NO ALT=YES MULTICHOICE) PK1 PK2 PK3 MNBD(MIN=0 MAX=57600) "
    "MXTM(MIN=0 MAX=32767) MNTM(MIN=0 MAX=32767) IDLE(MIN=0 MAX=32767) "
    "CRDRAT(MIN=-32768 MAX=32767) FULLPERC(MIN=0 MAX=99) "
    "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
char classfmt[] =  /* Initial field values for the class form */
    "CLS=%s%cACT=%s%cDESC=%s%cULCK=%d%cLCK=%d%cFULL=%d%cSUN=%s%cMON=%s%cTUE=%s%c"
    "WED=%s%cTHU=%s%cFRI=%s%cSAT=%s%c";
char classfsp[] =  /* Field constraints for the class form */
    "CLS(MIN=1 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) DESC "
    "ULCK(MIN=0 MAX=255) LCK(MIN=0 MAX=255) FULL(MIN=0 MAX=255) SUN MON TUE WED "
    "THU FRI SAT DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
char rodentfmt[] =  /* Initial field values for the rodent form */
    "TBOM=%s%cTMOD=%s%cIBOMB=%d%cIENT=%d%cIPUN=%s%cPBOMB=%d%cPPUN=%s%cLEN=%d%c"
    "PBUSY=%s%cPOK=%s%cPSW=%s%cSUS=%s%cBPSW=%d%cPSWL=%d%cNAM=%s%cAD1=%s%cAD2=%s%c"
    "AD3=%s%cAD4=%s%cPHO=%s%cBDAY=%s%cPW=%s%cEXACT=%s%c";
char rodentfsp[] =  /* Field constraints for the rodent form */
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
char tcpipfmt[] = "CLASSC=%s%cACT=%s%cACC=%s%cSCOPE=%s%cNAME=%s%cDMN=%s%cIP=%s%cIGN=%s%c"  /* Initial field values for the tcpip form */
                       "STRT=%s%cGIV=%s%cPRM=%s%cPRMCLS=%s%cINV=%s%cKEY1=%s%cKEY2=%s%cKEY3=%s%c"
                       "FREE=%ld%cPAID=%ld%cMAXFROMIP=%ld%c";
char tcpipfsp[] = "CLASSC(MIN=7 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) "  /* Field constraints for the tcpip form */
                        "ACC(ALT=NO ALT=YES MULTICHOICE) SCOPE NAME(MIN=1) DMN(MIN=1) IP(MIN=7) "
                        "IGN(MIN=1) STRT GIV PRM(ALT=NO ALT=YES MULTICHOICE) PRMCLS "
                        "INV(ALT=NO ALT=YES MULTICHOICE) KEY1 KEY2 KEY3 FREE(MIN=0 MAX=2000000) "
                        "PAID(MIN=0 MAX=2000000) MAXFROMIP(MIN=0 MAX=255) DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
char keyfmt[] =  /* Initial field values for the key form */
    "KEY=%s%cACT=%s%cDSC=%s%cPRI=%s%cRAD=%d%cCRDRAT=%d%cSUN=%s%cMON=%s%cTUE=%s%c"
    "WED=%s%cTHU=%s%cFRI=%s%cSAT=%s%c";
char keyfsp[] =  /* Field constraints for the key form */
    "KEY(MIN=1 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) DSC "
    "PRI(ALT=None ALT=Low ALT=Medium ALT=High ALT=Top MULTICHOICE) "
    "RAD(MIN=0 MAX=32767) CRDRAT(MIN=-32768 MAX=32767) SUN MON TUE WED THU FRI "
    "SAT DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
char grantfmt[] = "GNT=%s%cACT=%s%cDSC=%s%cGC=%s%cGK1=%s%cGK2=%s%cGK3=%s%cSUN=%s%cMON=%s%c"  /* Initial field values for the grant form */
                          "TUE=%s%cWED=%s%cTHU=%s%cFRI=%s%cSAT=%s%c";
char grantfsp[] =  /* Field constraints for the grant form */
    "GNT(MIN=1 NOSPACES) ACT(ALT=NO ALT=YES MULTICHOICE) DSC GC GK1 GK2 GK3 SUN "
    "MON TUE WED THU FRI SAT DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
char lockfmt[] = "LCK=%s%cEXP=%s%cSHW=%s%cDAT=%s%cTIM=%s%c";  /* Initial field values for the lock form */
char lockfsp[] =  /* Field constraints for the lock form */
    "LCK(MIN=3) EXP(ALT=NO ALT=YES MULTICHOICE) SHW(ALT=NO ALT=YES MULTICHOICE) "
    "DAT TIM DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
char killfmt[] =  /* Initial field values for the kill form */
    "ID=%s%cNAM=%s%cAD1=%s%cAD2=%s%cAD3=%s%cAD4=%s%cPW=%s%cW1=%s%cW2=%s%cW3=%s%c"
    "W4=%s%cW5=%s%cW6=%s%cKNUM=%s%cN1=%s%cN2=%s%cN3=%s%cN4=%s%cN5=%s%cN6=%s%c";
char killfsp[] = "ID(ALT=NO ALT=YES MULTICHOICE) NAM(ALT=NO ALT=YES MULTICHOICE) "  /* Field constraints for the kill form */
                           "AD1(ALT=NO ALT=YES MULTICHOICE) AD2(ALT=NO ALT=YES MULTICHOICE) "
                           "AD3(ALT=NO ALT=YES MULTICHOICE) AD4(ALT=NO ALT=YES MULTICHOICE) "
                           "PW(ALT=NO ALT=YES MULTICHOICE) W1 W2 W3 W4 W5 W6 "
                           "KNUM(ALT=NO ALT=YES MULTICHOICE) N1 N2 N3 N4 N5 N6 "
                           "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
char logfmt[] = "SNG=%s%cU1=%s%cU2=%s%cU3=%s%cU4=%s%cU5=%s%cU6=%s%cU7=%s%cU8=%s%cU9=%s%c"  /* Initial field values for the log form */
                        "U10=%s%cU11=%s%cU12=%s%cU13=%s%cU14=%s%cU15=%s%cU16=%s%cU17=%s%cU18=%s%c"
                        "U19=%s%cU20=%s%cU21=%s%cU22=%s%cU23=%s%cU24=%s%cU25=%s%cU26=%s%cU27=%s%c"
                        "U28=%s%cU29=%s%cU30=%s%c";
char logfsp[] =  /* Field constraints for the log form */
    "SNG(ALT=NO ALT=YES MULTICHOICE) U1 U2 U3 U4 U5 U6 U7 U8 U9 U10 U11 U12 U13 "
    "U14 U15 U16 U17 U18 U19 U20 U21 U22 U23 U24 U25 U26 U27 U28 U29 U30 "
    "DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
char pseudofmt[] =  /* Initial field values for the pseudo form */
    "SEX=%s%cANS=%s%cAGE=%s%cIP=%s%cNOT=%s%cTOT=%s%cPAD=%s%cFRE=%s%cANT=%s%c";
char pseudofsp[] =  /* Field constraints for the pseudo form */
    "SEX(MIN=2) ANS(MIN=2) AGE(MIN=2) IP(MIN=2) NOT(MIN=2) TOT(MIN=2) PAD(MIN=2) "
    "FRE(MIN=2) ANT(MIN=2) DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
char miscfmt[] =  /* Initial field values for the miscellaneous form */
    "GLOBALMAXIP=%d%cEXCLUDE1=%s%cEXCLUDE2=%s%cEXCLUDE3=%s%cEXCLUDE4=%s%cEXCLUDE5=%s%c"
    "EXCLUDE6=%s%cEXCLUDE7=%s%cEXCLUDE8=%s%cEXCLUDE9=%s%cEXCLUDE10=%s%c";
char miscfsp[] =  /* Field constraints for the miscellaneous form */
    "GLOBALMAXIP(MIN=0 MAX=255) EXCLUDE1 EXCLUDE2 EXCLUDE3 EXCLUDE4 EXCLUDE5 EXCLUDE6 "
    "EXCLUDE7 EXCLUDE8 EXCLUDE9 EXCLUDE10 DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";
char radiusfmt[] = "KY1=%s%cKY2=%s%c";  /* Initial field values for the RADIUS form */
char radiusfsp[] = "KY1 KY2 DONE(ALT=SAVE ALT=QUIT ALT=EDIT MULTICHOICE)";  /* Field constraints for the RADIUS form */

#include "ACTIVATE.C"

/* Append a diagnostic line to DIAL.LOG. */
void logit(char *text, long number) // a line for DIAL.LOG
{
  FILE *fp;  /* Open file stream */

  fp = fopen("dial.log", "a+");
  if (fp != NULL) {
    fprintf(fp, "%s %ld\n", text, number);
    if (fp != NULL) fclose(fp);
  }
}

char verinfo[] = "CONTROL 2.01";  /* Module version shown to the host */
void (*old_dfsthn)(void) = NULL;  /* Previous host handler for dfsthn */
int daymons[13] = {0, 30, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365};  /* Days elapsed at each month boundary */
char *months[12] = {"January", "February", "March",     "April",   "May",      "June",
                         "July",    "August",   "September", "October", "November", "December"};
char *npuns[3] = {"Hangup", "Suspend", "Delete"};  /* Actions for signup violations */
char *ppuns[4] = {"Hangup", "Suspend", "LockOut", "NoMore/P's"};  /* Actions for abuse violations */
char *priorities[5] = {"None", "Low", "Medium", "High", "Top"};  /* Priority labels for the settings form */
char *grouptypes[7] = {"*Empty*", "Modem", "Locked Modem",   "Serial",
                        "X.25",    "LAN",   "TCP/IP or Other"};
char *bumptypes[2] = {"Time/Call", "Time/Day"};  /* Time accounting choices for displaced callers */
char *ipfields[6] = {"None",       "Company", "StreetAddress",
                           "City/State", "Country", "PhoneNumber"};

struct module mcontrol = {"",         ulogon,  uinput, usrsts, NULL,
                       ulogon, uhngup, cleanup,   udeltd,  shtdwn};

char g_buffer1[2000];  /* Shared text workspace */
DFAFILE *ctrlbt;  /* DFA handle for CONTROL records */
HMCVFILE ctrlmb;  /* CONTROL message catalog */
char tcpipvar[20];  /* Text variable for the caller's IP address */
struct ctl_status ctrlints;  /* Shared CONTROL runtime state */
long DialCTRL;  /* Module option bits */
struct config_rec config;  /* Module configuration in memory */
struct ctl_user *ctrllst;  /* CONTROL state indexed by channel */
GBOOL (*old_vallon)(void);  /* Previous host handler for vallon */
int (*old_chkacc)(void);  /* Previous host handler for chkacc */
void (*old_hdlcon)(void);  /* Previous host handler for hdlcon */
void (*old_emlsdrou)(void);  /* Previous host handler for emlsdrou */
int (*old_chkuid)(char *userid);  /* Previous host handler for chkuid */
int (*old_chkpsw)(char *password);  /* Previous host handler for chkpsw */
void (*old_decusr)(void);  /* Previous host handler for decusr */
void (*oldrst)(void);
void (*old_newmsghook)(char *work, struct message *msg, char *text);  /* Previous host handler for newmsghook */


/* Return the file stem without the path or extension. */
char *fnroot(char *filename) // the name of a file without its folder and extension
{
  static char root[128];  /* File stem returned to the caller */

  return (fileparts(GCPART_FILE, filename, root, sizeof(root)));
}


/* Register CONTROL and install its connection and accounting hooks. */
void EXPORT init__dialctrl(void)
{
  FILE *fp;  /* Open file stream */
  int first;
  int left;
  int days;
  int i;

  if ((fp = fopen("DIALCTRL.RST", "rt")) != NULL) {
    fclose(fp);
    unlink("DIALCTRL.RST");
    first = 1;
  }
  else first = 0;
  stzcpy(mcontrol.descrp, gmdnam("DIALCTRL.MDF"), 25);
  ctrlints.state = register_module(&mcontrol);
  ctrlmb = opnmsg("DIALCTRL.MCV");
  ctrlbt = dfaOpen("DIALCTRL.DAT", RECSIZ, NULL);
  dclvda(sizeof(struct ctl_vda));
  dclvda(fsdroom(CNF17, cfsp, 0));
  dclvda(fsdroom(CNF21, newfsp, 0));
  dclvda(fsdroom(CNF32, linefsp, 0));
  dclvda(fsdroom(CNF43, rodentfsp, 0));
  dclvda(fsdroom(CNF50, classfsp, 0));
  dclvda(fsdroom(CNF61, tcpipfsp, 0));
  dclvda(fsdroom(CNF72, keyfsp, 0));
  dclvda(fsdroom(CNF80, killfsp, 0));
  dclvda(fsdroom(CNF90, logfsp, 0));
  dclvda(fsdroom(CNFA0, grantfsp, 0));
  dclvda(fsdroom(CNFB2, lockfsp, 0));
  dclvda(fsdroom(CNFC4, pseudofsp, 0));
  dclvda(fsdroom(CNFD4, globalfsp, 0));
  dclvda(fsdroom(CNFE0, radiusfsp, 0));
  dclvda(fsdroom(CNFF0, miscfsp, 0));
  ctrllst = alczer(nterms * sizeof(struct ctl_user));
  DialCTRL |= CTLOPEN;
  usrnum = -1;
  dfaSetBlk(genbb);
  memset(&config, 0, sizeof(config));
  stzcpy(config.userid, "Sysop", 30);
  stzcpy(config.module_name, "DIALCTRL", 25);
  if (!dfaAcqEQ(&config, &config, 0)) {
    DialCTRL |= CTLDEMO;
    config.demo_days = 1;
    dfaInsertV(&config, sizeof(config));
  }
  else {
    left = dialact(config.actcod, bturno, PRODUCT);
    if (left == 0) {
      DialCTRL &= ~CTLOPEN;
      config.demo_days = DEMOOVER;
      shocst("Control v4.0 for WG3.2", "This product is expired, call Dialsoft at (973) 335 - 3523!");
    }
    else if (left == ACTGOOD) {
      DialCTRL |= CTLOPEN;
      config.demo_days = DEMOREG;
      shocst("Control v4.0 for WG3.2", "Thank you for registering!");
    }
    else {
      DialCTRL |= CTLDEMO;
      config.demo_days = 16 - left;
      shocst("Control v4.0 for WG3.2", "Product expires in %d days!", left);
    }
    dfaUpdateV(&config, sizeof(config));
  }
  days = config.demo_days;
  if (first) {
    dfaAcqEQ(&config, &config, 0);
    strcpy(config.master_key, "SYSOP");
    strcpy(config.class_free_key, "CLASSFREE");
    strcpy(config.line_free_key, "LINEFREE");
    strcpy(config.idle_free_key, "IDLEFREE");
    strcpy(config.invisible_key, "SYSOP");
    strcpy(config.class_cmd, "/CLASS");
    strcpy(config.class_key, "NORMAL");
    strcpy(config.idle_cmd, "/IDLE");
    strcpy(config.idle_key, "NORMAL");
    strcpy(config.baud_cmd, "/BAUD");
    strcpy(config.baud_key, "NORMAL");
    strcpy(config.baud2_cmd, "/BAUD2");
    strcpy(config.baud2_key, "NORMAL");
    strcpy(config.protect_key, "SYSOP");
    strcpy(config.time_cmd, "/TIME");
    strcpy(config.time_key, "NORMAL");
    strcpy(config.month_cmd, "/MONTH");
    strcpy(config.month_key, "NORMAL");
    strcpy(config.mail_cmd, "/MAIL");
    strcpy(config.mail_key, "NORMAL");
    strcpy(config.line_cmd, "/LINE");
    strcpy(config.line_key, "SYSOP");
    strcpy(config.callerid_cmd, "/CALLERID");
    strcpy(config.callerid_key, "SYSOP");
    config.bump_minutes = 3;
    config.options = OPTLOG;
    strcpy(config.bad_phones, "911- 000- 0000 123-4567 411- 976-");
    strcpy(config.bad_words, "asd sdf jkl qwer zxc ;lk");
    config.newuser = NEWFIRST | NEWPHONE | KILUSER | KILNAME | KILCOMP | KILSTRT | KILCITY | KILCTRY
                     | KILPHONE | NEWMAILA | NEWFILEA;
    config.rodent =
        DUPNAME | DUPSTRT | DUPPHONE | DUPBIRTH | DUPPSWD | DUPEXACT | LOGBADPW | LOGSUSP;
    config.min_age = 0;
    config.max_age = 'F';
    config.newuser_punish = 2;
    strcpy(config.forward_to, "Sysop");
    config.page_limit = 3;
    config.page_punish = 0;
    config.input_punish = 0;
    config.enter_limit = '2';
    config.lockout_len = 10;
    strcpy(config.email_fields, "ABCDE");
    strcpy(config.dup_fields, "ABCDE");
    strcpy(config.sex_key, "_SEX");
    strcpy(config.ansi_key, "_ANSI");
    strcpy(config.age_key, "_AGE");
    strcpy(config.ip_key, "_IP");
    strcpy(config.not_key, "_NOT");
    strcpy(config.tcreds_key, "_TCREDS");
    strcpy(config.pcreds_key, "_PCREDS");
    strcpy(config.fcreds_key, "_FCREDS");
    strcpy(config.anti_key, "_ANTI");
    config.max_logons = 1;
    for (i = 0; i < 10; i++) strcpy(config.exclude_ip[i], "");
    strcpy(config.ad_file, "ADVERTIS.%d");
    dfaUpdateV(&config, sizeof(config));
  }
  else {
    dfaAcqEQ(&config, &config, 0);
    if (config.tcreds_key[0] == '\0') {
      strcpy(config.tcreds_key, "_TCREDS");
      strcpy(config.pcreds_key, "_PCREDS");
      strcpy(config.fcreds_key, "_FCREDS");
    }
    if (config.anti_key[0] == '\0') strcpy(config.anti_key, "_ANTI");
    if (config.line_cmd[0] == '\0') {
      config.max_logons = 1;
      strcpy(config.line_cmd, "/LINE");
      strcpy(config.line_key, "SYSOP");
    }
    dfaUpdateV(&config, sizeof(config));
  }
  config.demo_days = days;
  dfaRstBlk();
  mkdir("DIALCTRL");
  register_textvar("DIA_CREDITRATE", tvar_creditrate);
  register_textvar("DIA_KILL", tvar_kill);
  register_textvar("DIA_IPADDRESS", tvar_ipaddr);
  register_textvar("DIA_IDLE", tvar_idletime);
  register_textvar("DIA_PRIORITY", tvar_priority);
  register_textvar("DIA_FULL", tvar_fullperc);
  register_textvar("DIA_FROMHOST", tvar_fromhost);
  register_textvar("DIA_CALLS", tvar_calls);
  register_textvar("DIA_AVGBAUD", tvar_avgbaud);
  register_textvar("DIA_USE", tvar_use);
  register_textvar("DIA_AVGTIME", tvar_avgtime);
  register_textvar("DIA_CALLS14", tvar_calls14);
  register_textvar("DIA_AVGBAUD14", tvar_avgbaud14);
  register_textvar("DIA_USE14", tvar_use14);
  register_textvar("DIA_AVGTIME14", tvar_avgtime14);
  register_textvar("DIA_CALLSLINE", tvar_callsline);
  register_textvar("DIA_AVGBAUDLINE", tvar_avgbaudline);
  register_textvar("DIA_USELINE", tvar_useline);
  register_textvar("DIA_AVGTIMELINE", tvar_avgtimeline);
  register_textvar("DIA_TCALLS", tvar_tcalls);
  register_textvar("DIA_TAVGBAUD", tvar_tavgbaud);
  register_textvar("DIA_TUSE", tvar_tuse);
  register_textvar("DIA_TAVGTIME", tvar_tavgtime);
  register_textvar("DIA_TCALLS14", tvar_tcalls14);
  register_textvar("DIA_TAVGBAUD14", tvar_tavgbaud14);
  register_textvar("DIA_TUSE14", tvar_tuse14);
  register_textvar("DIA_TAVGTIME14", tvar_tavgtime14);
  register_textvar("DIA_TOTALCALLS", tvar_totalcalls);
  register_textvar("DIA_TOTALBAUD", tvar_totalbaud);
  register_textvar("DIA_TOTALUSE", tvar_totaluse);
  register_textvar("DIA_TOTALTIME", tvar_totaltime);
  register_textvar("DIA_HIGHBAUD", tvar_highbaud);
  register_textvar("DIA_LOWBAUD", tvar_lowbaud);
  register_textvar("DIA_HIGHESTBAUD", tvar_highestbaud);
  register_textvar("DIA_LOWESTBAUD", tvar_lowestbaud);
  register_textvar("DIA_CHANNEL", tvar_channel);
  register_textvar("DIA_GROUPTYPE", tvar_grouptype);
  register_textvar("DIA_CHANSTATUS", tvar_chanstatus);
  register_textvar("DIA_CHANINUSE", tvar_chaninuse);
  register_textvar("DIA_CYCLE1", tvar_1);
  register_textvar("DIA_CYCLE2", tvar_2);
  register_textvar("DIA_CYCLE3", tvar_3);
  register_textvar("DIA_CYCLE4", tvar_4);
  register_textvar("DIA_CYCLE5", tvar_5);
  register_textvar("DIA_NEWMAILS", tvar_newmails);
  register_textvar("DIA_TOTALMAILS", tvar_totalmails);
  old_hdlcon = hdlcon;
  hdlcon = ctrl_hdlcon;
  old_chkacc = chkacc;
  chkacc = ctrl_chkacc;
  old_vallon = vallon;
  vallon = ctrl_vallon;
  old_newmsghook = newmsghook;
  newmsghook = ctrl_newmsghook;
  hook_disconnect(uhngup);
  hook_connect(CSUserConnect);
  old_chkuid = chkuid;
  chkuid = ctrl_chkuid;
  old_chkpsw = chkpsw;
  chkpsw = ctrl_chkpsw;
  old_decusr = decusr;
  decusr = ctrl_decusr;
  oldrst = hdlrst;
  hdlrst = ctrl_reset;
  ctrlints.rejected = 0;
  ctrlints.turned_away = 0;
  for (othusn = 0; othusn < nterms; othusn++) ctrllst[othusn].state = 2;
  dfaSetBlk(ctrlbt);
  ctrlints.controlled = 0;
  if (dfaAcqGE(NULL, "L_", 0) && sameto("L_", ctrlbt->data)) {
    do {
      define_line();
      clrprf();
    } while (dfaAcqNX(NULL) && sameto("L_", ctrlbt->data));
  }
  ctrlints.yearday = ddday(today()) - 1;
  ctrlints.yearday += daymons[ddmon(today()) - 1];
  regpks();
  init_radiuscrap();
}

/* Enter the requested input state while suppressing interruptions. */
static void start_cycle(int substt)
{
  if (!(usrptr->flags & NOINJO)) {
    usrptr->flags |= NOINJO;
    ctrllst[usrnum].flags |= USRNOINJ;
  }
  vda->position = 0L;
  usrptr->substt = substt;
  btuinj(usrnum, CYCLE);
}

/* Restore the interruption settings saved on entry to the menu. */
static void end_cycle(void)
{
  if (ctrllst[usrnum].flags & USRNOINJ) usrptr->flags &= ~NOINJO;
  if (usrptr->usrcls == ACTUSR) goback();
  else {
    usrptr->substt = DONEAD;
    btuinj(usrnum, 3);
  }
}

/* Handle host status events for the current caller. */
void EXPORT usrsts(void)
{
  char *names[3] = {"None", "Galacticomm ICO", "Vircom MajorTCP/IP"};
  int i;
  int found;
  int count;
  char *p;
  char line[128];
  char sun[54];  /* Access schedule for Sunday */
  char mon[54];  /* Access schedule for Monday */
  char tue[54];  /* Access schedule for Tuesday */
  char wed[54];  /* Access schedule for Wednesday */
  char thu[54];  /* Access schedule for Thursday */
  char fri[54];  /* Access schedule for Friday */
  char sat[54];  /* Access schedule for Saturday */

  if (status != CYCLE) DebugLog("Status %d, user %s", status, usaptr->userid);
  if (usrptr->state == ctrlints.state) {
    setmbk(ctrlmb);
    dfaSetBlk(ctrlbt);
    if (btuoba(usrnum) < outbsz - 512) {
      btuinj(usrnum, CYCLE);
      return;
    }
    switch (usrptr->substt) {
    case VIEWLOG:
    case VIEWAD:
      count = 0;
      do {
        count++;
        if (fgets(line, 128, vda->fp) != NULL) {
          found = strlen(line);
          for (i = 0; i < found; i++) prf("%c", line[i]);
        }
        else break;
      } while (count < 10);
      if (count == 10) btuinj(usrnum, CYCLE);
      else {
        fclose(vda->fp);
        end_cycle();
      }
      break;
    case LINHDR:
      if (vda->position == 0L) {
        dfaQueryGE("L_", 0);
        dfaAbsRec(NULL, 0);
        prfmsg(LINHDR);
        ctrlints.controlled = 0;
        for (found = 0; found < nterms; found++) {
          ctrllst[found].line_key[0] = '\0';
          ctrllst[found].state = 2;
          ctrllst[found].line_rate = 0;
        }
      }
      else dfaGetAbs(NULL, vda->position, 0);
      if ((found = sameto("L_", ctrlbt->data)) > 0) define_line();
      if (found && dfaQueryNX()) {
        vda->position = dfaAbs();
        btuinj(usrnum, CYCLE);
      }
      else {
        prfmsg(LINFTR);
        end_cycle();
      }
      break;
    case DUPHDR:
      dfaSetBlk(accbb);
      if (vda->position == 0L) {
        dfaQueryGT(&vda->acct, 0);
        vda->position = dfaAbs();
        prfmsg(DUPLIN, &vda->acct);
        if ((p = strrchr(vda->acct.usrad2, ' ')) != NULL) {
          p++;
          if (*p != '\0') {
            if (isdigit(*p)) {
              p++;
              while (isdigit(*p)) p++;
            }
            else {
              p++;
              if (*p != '\0') p++;
            }
            *p = '\0';
          }
        }
        for (p = vda->acct.usrad3; *p != '\0'; p++) {
          if (*p == ',') *p = '\0';
        }
      }
      count = 0;
      do {
        dfaGetAbs(NULL, vda->position, 0);
        i = 0;
        stzcpy(line, "--------", 10);
        if (config.rodent & DUPNAME) {
          found = count_matches(ACCREC->usrnam, vda->acct.usrnam);
          if (found > 1 || found && !(config.rodent & DUPEXACT)) {
            i += found;
            line[0] = 'N';
          }
        }
        if (config.rodent & DUPCOMP) {
          found = count_matches(ACCREC->usrad1, vda->acct.usrad1);
          if (found) {
            i += found;
            line[1] = 'M';
          }
        }
        if (config.rodent & DUPSTRT) {
          found = count_matches(ACCREC->usrad2, vda->acct.usrad2);
          if (found && (found == margc || !(config.rodent & DUPEXACT))) {
            i += found;
            line[2] = 'A';
          }
        }
        if (config.rodent & DUPCITY) {
          found = count_matches(ACCREC->usrad3, vda->acct.usrad3);
          if (found) {
            i += found;
            line[3] = 'C';
          }
        }
        if (config.rodent & DUPCTRY) {
          found = count_matches(ACCREC->usrad4, vda->acct.usrad4);
          if (found) {
            i += found;
            line[4] = 'O';
          }
        }
        if (config.rodent & DUPPHONE && vda->acct.usrpho[0] != '\0' && ACCREC->usrpho[0] != '\0') {
          if (strlen(ACCREC->usrpho) <= strlen(vda->acct.usrpho)
              && samein(ACCREC->usrpho, vda->acct.usrpho)) {
            i++;
            line[5] = '#';
          }
          else if (samein(vda->acct.usrpho, ACCREC->usrpho)) {
            i++;
            line[5] = '#';
          }
        }
        if (config.rodent & DUPBIRTH
            && (sameas(ACCREC->birthd, vda->acct.birthd)
                || !(config.rodent & DUPEXACT) && !strncmp(ACCREC->birthd, vda->acct.birthd, 5))) {
          i++;
          line[6] = 'B';
        }
        if (config.rodent & DUPPSWD && sameas(ACCREC->psword, vda->acct.psword)) {
          i++;
          line[7] = 'P';
        }
        if (i) {
          fprintf(vda->fp, "%-30s %-30s %s\n", vda->acct.userid, ACCREC->userid, line);
          prf("\33[0;1m+\33[0m");
        }
        else prf("-");
        count++;
        if (dfaQueryNX()) vda->position = dfaAbs();
        else count = 10;
      } while (count < 5);
      if (count == 5) btuinj(usrnum, CYCLE);
      else {
        dfaQueryGT(&vda->acct, 0);
        dfaAbsRec(&vda->acct, 0);
        vda->position = 0L;
        prf("\n");
        if (dfaQueryGT(&vda->acct, 0)) btuinj(usrnum, CYCLE);
        else {
          prfmsg(CNFEND, ncdate(today()), prntim(12, now()));
          file_output(vda->fp);
          fclose(vda->fp);
          prfmsg(DUPFTR, vda->key);
          end_cycle();
        }
      }
      break;
    case SCHHDR:
      dfaSetBlk(accbb);
      if (vda->position == 0L) {
        dfaQueryGE("", 0);
        vda->position = dfaAbs();
      }
      count = 0;
      do {
        dfaGetAbs(NULL, vda->position, 0);
        shwusr(accbb->data);
        stzcpy(vdatmp, xlttxv(stpans(prfbuf), vdasiz - 1), vdasiz);
        clrprf();
        if (samein(vda->text, vdatmp)) {
          for (p = vdatmp; *p != '\0'; p++) {
            if (*p == '\r') *p = '\n';
          }
          fprintf(vda->fp,
                  "-----------------------------------------------------------------------\n%s\n\n",
                  vdatmp);
          prf("\33[0;1m+\33[0m");
        }
        else if (user_has_key(accbb->data, vda->text)) {
          for (p = vdatmp; *p != '\0'; p++) {
            if (*p == '\r') *p = '\n';
          }
          fprintf(vda->fp, "User has key: %s", vda->text);
          fprintf(vda->fp,
                  "-----------------------------------------------------------------------\n%s\n\n",
                  vdatmp);
          prf("\33[0;1m+\33[0m");
        }
        else prf("-");
        outprf(usrnum);
        clrprf();
        count++;
        if (dfaQueryNX()) vda->position = dfaAbs();
        else count = 10;
      } while (count < 5);
      if (count == 5) btuinj(usrnum, CYCLE);
      else {
        prfmsg(CNFEND, ncdate(today()), prntim(12, now()));
        file_output(vda->fp);
        fclose(vda->fp);
        prfmsg(SCHFTR, vda->key);
        end_cycle();
      }
      break;
    case EXPHDR:
      dfaSetBlk(accbb);
      if (vda->position == 0L) {
        dfaQueryGE("", 0);
        vda->position = dfaAbs();
      }
      count = 0;
      do {
        dfaGetAbs(NULL, vda->position, 0);
        for (i = 0; i < strlen(vda->text); i++) {
          if (i != 0) fprintf(vda->fp, "\t");
          switch (toupper(vda->text[i])) {
          case 'A':
            fprintf(vda->fp, ACCREC->userid);
            break;
          case 'B':
            fprintf(vda->fp, ACCREC->usrnam);
            break;
          case 'C':
            fprintf(vda->fp, ACCREC->usrad1);
            break;
          case 'D':
            fprintf(vda->fp, ACCREC->usrad2);
            break;
          case 'E':
            fprintf(vda->fp, ACCREC->usrad3);
            break;
          case 'F':
            fprintf(vda->fp, ACCREC->usrad4);
            break;
          case 'G':
            fprintf(vda->fp, ACCREC->usrpho);
            break;
          case 'H':
            fprintf(vda->fp, ACCREC->birthd);
            break;
          case 'I':
            fprintf(vda->fp, ACCREC->sex == 'M' ? "Male" : "Female");
            break;
          case 'J':
            fprintf(vda->fp, ACCREC->psword);
            break;
          case 'K':
            fprintf(vda->fp, ncdate(ACCREC->credat));
            break;
          case 'L':
            fprintf(vda->fp, ncdate(ACCREC->usedat));
            break;
          case 'M':
            fprintf(vda->fp, sysstg[ACCREC->systyp]);
            break;
          case 'N':
            fprintf(vda->fp, ACCREC->prmcls);
            break;
          case 'O':
            fprintf(vda->fp, ACCREC->curcls);
            break;
          case 'P':
            fprintf(vda->fp, "%u", ACCREC->daystt);
            break;
          case 'Q':
            fprintf(vda->fp, "%ld", ACCREC->creds);
            break;
          case 'R':
            fprintf(vda->fp, "%ld", ACCREC->totcreds);
            break;
          case 'S':
            fprintf(vda->fp, "%ld", ACCREC->totpaid);
          }
        }
        fprintf(vda->fp, "\n");
        prf(".");
        count++;
        if (dfaQueryNX()) vda->position = dfaAbs();
        else count = 10;
      } while (count < 5);
      if (count == 5) btuinj(usrnum, CYCLE);
      else {
        fclose(vda->fp);
        prfmsg(EXPFTR, vda->key);
        end_cycle();
      }
      break;
    case LCLSHDR:
    case LLINHDR:
    case LTCPHDR:
    case LKEYHDR:
    case LGNTHDR:
    case LLCKHDR:
      if (vda->position == 0L) {
        dfaQueryGE(vda->key, 0);
        dfaAbsRec(NULL, 0);
        prfmsg(usrptr->substt);
      }
      else dfaGetAbs(NULL, vda->position, 0);
      if ((found = sameto(vda->key, ctrlbt->data)) > 0) {
        switch (usrptr->substt) {
        case LCLSHDR:
          prfmsg(usrptr->substt + 1, CLASS->name, CLASS->desc);
          break;
        case LLINHDR:
          prfmsg(usrptr->substt + 1, LINE->name, LINE->desc);
          break;
        case LKEYHDR:
          prfmsg(usrptr->substt + 1, KEYREC->name, KEYREC->desc);
          break;
        case LTCPHDR:
          prfmsg(usrptr->substt + 1, IPREC->ip_class, IPREC->name);
          break;
        case LLCKHDR:
          prfmsg(usrptr->substt + 1, LOCK->userid, LOCK->reason);
          break;
        case LGNTHDR:
          prfmsg(usrptr->substt + 1, GRANT->name, GRANT->desc);
        }
      }
      if (found && dfaQueryNX()) {
        vda->position = dfaAbs();
        btuinj(usrnum, CYCLE);
      }
      else {
        prfmsg(usrptr->substt + 2);
        outprf(usrnum);
        clrprf();
        end_cycle();
        if (vda->parent != 0) {
          clrprf();
          usrptr->substt = vda->parent;
          prfmsg(usrptr->substt);
        }
      }
      break;
    case CFGFILE:
      switch (vda->parent) {
      case 0:
        if ((vda->fp = fopen("DIALCTRL\\DIALCTRL.CFG", "wt")) == NULL) {
          prfmsg(CFGERROR);
          outprf(usrnum);
          return;
        }
        prfmsg(CFG10, verinfo, ncdate(config.demo_start), bbsttl, bturno, company, addres1, addres2,
               dataph, liveph, ncdate(today()), prntim(12, now()), names[ctrlints.tcpip], nterms,
               ctrllst[nterms - 1].state & 1 ? "*" : " ", channel[nterms - 1],
               grouptypes[grtype[grpnum[nterms - 1]]], (ctrllst + nterms - 1)->line_key + 2);
        for (i = 0; i < nterms - 1; i++) {
          prfmsg(CNF100, ctrllst[i].state & LINECTL ? "*" : " ", channel[i],
                 grouptypes[grtype[grpnum[i]]], grpnum[i], &ctrllst[i].line_key[2]);
          file_output(vda->fp);
        }
        prfmsg(CNF200, ctrlints.controlled);
        file_output(vda->fp);
        prfmsg(CFGFILE);
        vda->parent++;
        break;
      case 1:
        prfmsg(CFG303, config.actcod, config.master_key, yesno(config.options & OPTLOG),
               config.line_free_key, config.class_free_key, config.idle_free_key,
               config.invisible_key, config.protect_key, yesno(config.options & OPTPROT),
               config.dup_fields, config.max_logons, config.bump_minutes, config.lock_minutes,
               yesno(config.options & OPTGHOST), spr(config.ad_file, 0),
               yesno(config.options & OPTADON), yesno(config.options & OPTADOFF),
               ipfields[config.ip_field]);
        file_output(vda->fp);
        vda->parent++;
        break;
      case 2:
        prfmsg(CFG404, config.class_cmd, config.class_key, config.idle_cmd, config.idle_key,
               config.baud_cmd, config.baud_key, config.baud2_cmd, config.baud2_key,
               config.time_cmd, config.time_key, config.month_cmd, config.month_key,
               config.mail_cmd, config.mail_key, config.line_cmd, config.line_key,
               config.callerid_cmd, config.callerid_key);
        file_output(vda->fp);
        vda->parent++;
        break;
      case 3:
        prfmsg(CFG500, yesno(config.newuser & NEWRULES),
               npuns[config.newuser_punish], yesno(config.newuser & NEWFIRST),
               yesno(config.newuser & NEWADDR), yesno(config.newuser & NEWPHONE),
               yesno(config.newuser & NEWAGE), config.min_age, config.max_age,
               yesno(config.newuser & PRFUSER), yesno(config.newuser & PRFNAME),
               yesno(config.newuser & PRFCOMP), yesno(config.newuser & PRFSTRT),
               yesno(config.newuser & PRFCITY), yesno(config.newuser & PRFCTRY),
               yesno(config.newuser & PRFPSWD), config.forward_to, config.forward_to[1],
               config.forward_to[2], config.forward_to[3], config.forward_to[4],
               yesno(config.newuser & NEWMAILA), config.email_fields,
               yesno(config.newuser & NEWFILEA));
        file_output(vda->fp);
        vda->parent++;
        break;
      case 4:
        prfmsg(CFG600, yesno(config.newuser & KILUSER), yesno(config.newuser & KILNAME),
               yesno(config.newuser & KILCOMP), yesno(config.newuser & KILSTRT),
               yesno(config.newuser & KILCITY), yesno(config.newuser & KILCTRY),
               yesno(config.newuser & KILPSWD), config.bad_words, &config.bad_words[78],
               &config.bad_words[156], &config.bad_words[234], &config.bad_words[312],
               &config.bad_words[390], yesno(config.newuser & KILPHONE), config.bad_phones,
               &config.bad_phones[78], &config.bad_phones[156], &config.bad_phones[234],
               &config.bad_phones[312], &config.bad_phones[390]);
        file_output(vda->fp);
        vda->parent++;
        break;
      case 5:
        prfmsg(CFG701, yesno(config.rodent & TELEPROT), config.tele_module, config.input_limit,
               config.enter_limit, ppuns[config.input_punish], config.page_limit,
               ppuns[config.page_punish], config.lockout_len,
               yesno(config.rodent & PAGEBUSY), yesno(config.rodent & PAGENONE),
               yesno(config.rodent & LOGBADPW), yesno(config.rodent & LOGSUSP), config.bad_pswd_max,
               config.pswd_lock_len, yesno(config.rodent & DUPNAME), yesno(config.rodent & DUPCOMP),
               yesno(config.rodent & DUPSTRT), yesno(config.rodent & DUPCITY),
               yesno(config.rodent & DUPCTRY), yesno(config.rodent & DUPPHONE),
               yesno(config.rodent & DUPBIRTH), yesno(config.rodent & DUPPSWD),
               yesno(config.rodent & DUPEXACT));
        file_output(vda->fp);
        vda->parent++;
        break;
      case 6:
        prfmsg(
            CFG750, yesno(config.options & OPTSINGLE), config.spy_users, config.spy_users[1],
            config.spy_users[2], config.spy_users[3], config.spy_users[4], config.spy_users[5],
            config.spy_users[6], config.spy_users[7], config.spy_users[8], config.spy_users[9],
            config.spy_users[10], config.spy_users[11], config.spy_users[12], config.spy_users[13],
            config.spy_users[14], config.spy_users[15], config.spy_users[16], config.spy_users[17],
            config.spy_users[18], config.spy_users[19], config.spy_users[20], config.spy_users[21],
            config.spy_users[22], config.spy_users[23], config.spy_users[24], config.spy_users[25],
            config.spy_users[26], config.spy_users[27], config.spy_users[28], config.spy_users[29]);
        file_output(vda->fp);
        vda->parent++;
        vda->position = 0L;
        break;
      case 7:
        prfmsg(CFG804, config.sex_key, config.ansi_key, config.age_key, config.ip_key,
               config.not_key, config.tcreds_key, config.pcreds_key, config.fcreds_key,
               config.anti_key);
        file_output(vda->fp);
        vda->parent++;
        vda->position = 0L;
        break;
      case 8:
        prfmsg(CFG850, config.guest_keys, config.guest_keys2);
        file_output(vda->fp);
        vda->parent++;
        vda->position = 0L;
        break;
      case 9:
        if (vda->position == 0L) {
          prfmsg(CFG900);
          file_output(vda->fp);
          if (dfaQueryGE("L_", 0)) dfaAbsRec(NULL, 0);
          else {
            vda->parent++;
            break;
          }
        }
        else dfaGetAbs(NULL, vda->position, 0);
        if ((found = sameto("L_", ctrlbt->data)) > 0) {
          prfmsg(CFG1001, LINE->name, yesno(LINE->flags & RECACTIV), LINE->desc, LINE->channels,
                 LINE->accept_keys, LINE->reject_keys, yesno(LINE->flags & LINFULL),
                 yesno(LINE->flags & LINCLASS), yesno(LINE->flags & LINCS), LINE->give_keys,
                 LINE->give_keys[1], LINE->give_keys[2], ul2as((unsigned)LINE->min_baud),
                 LINE->max_time, LINE->min_time, LINE->idle_limit, LINE->credit_rate,
                 LINE->full_percent, ncdate(LINE->create_date), prntim(4, LINE->create_time),
                 ncdate(LINE->change_date), prntim(4, LINE->change_time));
          file_output(vda->fp);
        }
        if (found && dfaQueryNX()) vda->position = dfaAbs();
        else {
          vda->parent++;
          vda->position = 0L;
        }
        break;
      case 10:
        if (vda->position == 0L) {
          prfmsg(CFG1100);
          file_output(vda->fp);
          if (dfaQueryGE("K_", 0)) dfaAbsRec(NULL, 0);
          else {
            vda->parent++;
            break;
          }
        }
        else dfaGetAbs(NULL, vda->position, 0);
        if ((found = sameto("K_", ctrlbt->data)) > 0) {
          setday(KEYREC->hours[0], sun);
          setday(KEYREC->hours[1], mon);
          setday(KEYREC->hours[2], tue);
          setday(KEYREC->hours[3], wed);
          setday(KEYREC->hours[4], thu);
          setday(KEYREC->hours[5], fri);
          setday(KEYREC->hours[6], sat);
          prfmsg(CFG1202, KEYREC->name, yesno(KEYREC->flags & RECACTIV), KEYREC->desc,
                 priorities[KEYREC->priority], KEYREC->radius_minutes, KEYREC->credit_rate, sun,
                 mon, tue, wed, thu, fri, sat, ncdate(KEYREC->create_date),
                 prntim(4, KEYREC->create_time), ncdate(KEYREC->change_date),
                 prntim(4, KEYREC->change_time));
          file_output(vda->fp);
        }
        if (found && dfaQueryNX()) vda->position = dfaAbs();
        else {
          vda->parent++;
          vda->position = 0L;
        }
        break;
      case 11:
        if (vda->position == 0L) {
          prfmsg(CFG1300);
          file_output(vda->fp);
          if (dfaQueryGE("C_", 0)) dfaAbsRec(NULL, 0);
          else {
            vda->parent++;
            break;
          }
        }
        else dfaGetAbs(NULL, vda->position, 0);
        if ((found = sameto("C_", ctrlbt->data)) > 0) {
          setday(CLASS->hours[0], sun);
          setday(CLASS->hours[1], mon);
          setday(CLASS->hours[2], tue);
          setday(CLASS->hours[3], wed);
          setday(CLASS->hours[4], thu);
          setday(CLASS->hours[5], fri);
          setday(CLASS->hours[6], sat);
          prfmsg(CFG1400, CLASS->name, yesno(CLASS->flags & RECACTIV), CLASS->desc,
                 CLASS->unlocked_limit, CLASS->locked_limit, CLASS->full_limit, sun, mon, tue, wed,
                 thu, fri, sat, ncdate(CLASS->create_date), prntim(4, CLASS->create_time),
                 ncdate(CLASS->change_date), prntim(4, CLASS->change_time));
          file_output(vda->fp);
        }
        if (found && dfaQueryNX()) vda->position = dfaAbs();
        else {
          vda->parent++;
          vda->position = 0L;
        }
        break;
      case 12:
        if (vda->position == 0L) {
          prfmsg(CFG1500);
          file_output(vda->fp);
          if (dfaQueryGE("I_", 0)) dfaAbsRec(NULL, 0);
          else {
            vda->parent++;
            break;
          }
        }
        else dfaGetAbs(NULL, vda->position, 0);
        if ((found = sameto("I_", ctrlbt->data)) > 0) {
          prfmsg(CFG1600, IPREC->ip_class, yesno(IPREC->flags & RECACTIV),
                 yesno(IPREC->flags & IPSCOPE), IPREC->scope, IPREC->name, IPREC->domain, IPREC->ip,
                 IPREC->ignore_key, IPREC->start_class, IPREC->give_class,
                 yesno(IPREC->flags & IPPERM), IPREC->perm_class, yesno(IPREC->flags & IPINVIS),
                 IPREC->keys, IPREC->keys[1], IPREC->keys[2], l2as(IPREC->free_credits),
                 l2as(IPREC->paid_credits), ncdate(IPREC->create_date),
                 prntim(4, IPREC->create_time), ncdate(IPREC->change_date),
                 prntim(4, IPREC->change_time), l2as(IPREC->accepted), l2as(IPREC->denied));
          file_output(vda->fp);
        }
        if (found && dfaQueryNX()) vda->position = dfaAbs();
        else vda->parent++;
        break;
      case 13:
        if (vda->position == 0L) {
          prfmsg(CFG1700);
          file_output(vda->fp);
          if (dfaQueryGE("G_", 0)) dfaAbsRec(NULL, 0);
          else {
            vda->parent++;
            break;
          }
        }
        else dfaGetAbs(NULL, vda->position, 0);
        if ((found = sameto("G_", ctrlbt->data)) > 0) {
          setday(GRANT->hours[0], sun);
          setday(GRANT->hours[1], mon);
          setday(GRANT->hours[2], tue);
          setday(GRANT->hours[3], wed);
          setday(GRANT->hours[4], thu);
          setday(GRANT->hours[5], fri);
          setday(GRANT->hours[6], sat);
          prfmsg(CFG1800, GRANT->name, yesno(GRANT->flags & RECACTIV), GRANT->desc,
                 GRANT->class_name, GRANT->keys, GRANT->keys[1], GRANT->keys[2], sun, mon, tue, wed,
                 thu, fri, sat, ncdate(GRANT->create_date), prntim(4, GRANT->create_time),
                 ncdate(GRANT->change_date), prntim(4, GRANT->change_time));
          file_output(vda->fp);
        }
        if (found && dfaQueryNX()) vda->position = dfaAbs();
        else {
          vda->parent++;
          vda->position = 0L;
        }
        break;
      case 14:
        if (vda->position == 0L) {
          prfmsg(CFG1900);
          file_output(vda->fp);
          if (dfaQueryGE("U_", 0)) dfaAbsRec(NULL, 0);
          else {
            vda->parent++;
            break;
          }
        }
        else dfaGetAbs(NULL, vda->position, 0);
        if ((found = sameto("U_", ctrlbt->data)) > 0) {
          p = long_date(ncdate(LOCK->expire_date));
          prfmsg(CFG2001, LOCK->userid, yesno(LOCK->flags & LCKEXP), yesno(LOCK->flags & LCKSHOW),
                 p, prntim(4, LOCK->expire_time), LOCK->reason, ncdate(LOCK->create_date),
                 prntim(4, LOCK->create_time), ncdate(LOCK->change_date),
                 prntim(4, LOCK->change_time));
          file_output(vda->fp);
          galfree(p);
        }
        if (found && dfaQueryNX()) vda->position = dfaAbs();
        else {
          vda->parent++;
          vda->position = 0L;
        }
        break;
      case 15:
        if (vda->position == 0L) {
          prfmsg(CNF2100);
          file_output(vda->fp);
          if (dfaQueryGE("V_", 0)) dfaAbsRec(NULL, 0);
          else {
            vda->parent++;
            break;
          }
        }
        else dfaGetAbs(NULL, vda->position, 0);
        if ((found = sameto("V_", ctrlbt->data)) > 0) {
          prfmsg(CNF2200, NOTE->name, ncdate(NOTE->create_date), prntim(4, NOTE->create_time),
                 ncdate(NOTE->change_date), prntim(4, NOTE->change_time), NOTE->text);
          file_output(vda->fp);
        }
        if (found && dfaQueryNX()) vda->position = dfaAbs();
        else {
          vda->parent++;
          vda->position = 0L;
        }
        break;
      default:
        prfmsg(CNFEND, ncdate(today()), prntim(12, now()));
        file_output(vda->fp);
        fclose(vda->fp);
        prfmsg(CFGDONE);
        end_cycle();
        outprf(usrnum);
        return;
      }
      prf(".");
      btuinj(usrnum, CYCLE);
      break;
    default:
      dfsthn();
    }
    outprf(usrnum);
  }
  else dfsthn();
}

/* Apply CONTROL's line policy at connection time. */
void EXPORT ctrl_hdlcon(void)
{
  int first;
  SHORT known;
  char address[100];  /* Address used for matching */

  ctrllst[usrnum].flags = 0L;
  ctrllst[usrnum].key_rate = 0;
  ctrllst[usrnum].priority = 0;
  ctrllst[usrnum].bump_score = 0;
  ctrllst[usrnum].log = NULL;
  if (usrptr->baud > 14400) {
    ctrllst[usrnum].baud_high += usrptr->baud;
    ctrllst[usrnum].calls_high++;
  }
  else {
    ctrllst[usrnum].baud_low += usrptr->baud;
    ctrllst[usrnum].calls_low++;
  }
  if (usrptr->baud > ctrllst[usrnum].max_baud) ctrllst[usrnum].max_baud = usrptr->baud;
  if (ctrllst[usrnum].min_baud == 0 || usrptr->baud < ctrllst[usrnum].min_baud) {
    ctrllst[usrnum].min_baud = usrptr->baud;
  }
  if (!(DialCTRL & CTLHOOKS)) {
    if (findtvar("IP_CLIENT") != -1) {
      stzcpy(tcpipvar, "\001N!IP_CLIENT\001", 20);
      ctrlints.tcpip = 1;
    }
    else if (findtvar("TCP_IP") != -1) {
      stzcpy(tcpipvar, "\001N!TCP_IP\001", 20);
      ctrlints.tcpip = 2;
    }
    else {
      tcpipvar[0] = '\0';
      ctrlints.tcpip = 0;
    }
    tlcbomb();
    if (nglobs < 50) {
      if (nglobs > 2) first = 2;
      else first = 0;
      for (othusn = nglobs - 1; othusn >= first; othusn--) globs[othusn + 1] = globs[othusn];
      globs[first] = glogbl;
      nglobs++;
    }
    old_emlsdrou = emlsdrou;
    emlsdrou = ctrl_emlsdrou;
    rtkick(1, every_second);
    rtkick(120, every_2minutes);
    rtkick(60, every_minute);
    DialCTRL |= CTLHOOKS;
  }
  if (grtype[grpnum[usrnum]] == 6 && ctrlints.tcpip != 0 && DialCTRL & CTLOPEN) {
    curusr(usrnum);
    ctrllst[usrnum].flags |= USRTCPIP;
    dfaSetBlk(ctrlbt);
    known = 0;
    if (get_ipcontrol(&first) && IPREC->flags & RECACTIV) {
      if (IPREC->max_callers != 0 && in_scope(first)) {
        if (at_maxfromip(get_matching_ipcontrol(tvar_ipaddr()), IPREC->max_callers)) {
          IPREC->denied++;
          dfaUpdate(NULL);
          dfaRstBlk();
          stzcpy(usaptr->userid, "?", UIDSIZ);
          stzcpy(usaptr->curcls, "?", KEYSIZ);
          setmbk(ctrlmb);
          byenow(IPMAX);
          rstmbk();
          audit("Max callers from IP reached, call disconnected.", 0);
          return;
        }
      }
      else if ((!(IPREC->flags & IPSCOPE) || !in_scope(first)) && IPREC->max_callers == 0) {
        IPREC->denied++;
        dfaUpdate(NULL);
        dfaRstBlk();
        stzcpy(usaptr->userid, "?", UIDSIZ);
        stzcpy(usaptr->curcls, "?", KEYSIZ);
        setmbk(ctrlmb);
        byenow(IPBANNED);
        rstmbk();
        audit("IP not in scope, call disconnected.", 0);
        return;
      }
      known = 1;
    }
    strcpy(address, tvar_ipaddr());
    if (config.global_max_ip != 0 && at_maxfromip(address, config.global_max_ip)
        && !excluded_ip(address)) {
      IPREC->denied++;
      dfaUpdate(NULL);
      dfaRstBlk();
      stzcpy(usaptr->userid, "?", UIDSIZ);
      stzcpy(usaptr->curcls, "?", KEYSIZ);
      setmbk(ctrlmb);
      byenow(IPGMAX);
      rstmbk();
      audit("Global Max callers from IP reached, call disconnected.", 0);
      return;
    }
    if (known == 1) {
      IPREC->accepted++;
      dfaUpdate(NULL);
      dfaRstBlk();
      ctrllst[usrnum].flags |= USRKNOWN;
    }
  }
  (*old_hdlcon)();
}

/* Tell the caller why access was denied and end the login attempt. */
static int reject_logon(void)
{
  if (ctrllst[usrnum].flags & USRCHECK) {
    outprf(usrnum);
    byenow(PAMSG);
  }
  DialCTRL &= ~CTLRADIUS;
  dfaRstBlk();
  rstmbk();
  return (0);
}

/* Check whether the named account may start a RADIUS session. */
int EXPORT DIA__RADIUS(char *userid)
{
  struct usracc account;  /* Account being checked */
  int i;
  int access;  /* Result of the access checks */

  dfaSetBlk(accbb);
  access = dfaAcqEQ(&account, userid, 0);
  dfaRstBlk();
  if (!access) return (0);
  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  DialCTRL |= CTLRADIUS;
  usaptr = &account;
  if (!(usaptr->flags & HASMST)) {
    if (!check_lock()) return (reject_logon());
    ctrlints.radius = access = 0;
    stzcpy(input, config.guest_keys, 77);
    strcat(input, config.guest_keys2);
    parsin();
    for (i = 0; i < margc && !access; i++) {
      if (uidkey(usaptr->userid, margv[i])) {
        if (dfaAcqEQ(vdatmp, spr("K_%s", margv[i]), 0) && TMPKEY->flags & RECACTIV) {
          if (TMPKEY->radius_minutes > ctrlints.radius) ctrlints.radius = TMPKEY->radius_minutes;
          if (TMPKEY->hours[daytoday()][dthour(now())] != 'x') access = 1;
        }
        else access = 1;
      }
    }
    if (!access) {
      audit("User has no key access.", 0);
      return (reject_logon());
    }
    if (ctrlints.radius == 0)
      ;
  }
  return (1);
}

/* Return the RADIUS time allowance in seconds. */
long EXPORT DIA__RADTIME(void)
{
  return (ctrlints.radius * 60L);
}

/* Run CONTROL's account check from the host login sequence. */
int ctrl_chkacc(void)
{
  int result;

  if (!(*old_chkacc)()) return (0);
  ctrllst[usrnum].flags |= USRCHECK;
  result = ctrl_vallon();
  ctrllst[usrnum].flags &= ~USRCHECK;
  return (result);
}

/* Validate a login through CONTROL's host hook. */
GBOOL ctrl_vallon(void)
{
  char i;

  if (!(ctrllst[usrnum].flags & USRCHECK)) {
    if (ctrllst[usrnum].flags & USRVALID) return ((*old_vallon)());
    if (!(*old_vallon)()) return (0);
  }
  ctrllst[usrnum].flags |= USRVALID;
  if (!(DialCTRL & CTLOPEN)) return (1);
  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  if (usaptr->flags & HASMST) ctrllst[usrnum].priority = 4;
  else {
    if (ctrllst[usrnum].line_key[0] != '\0' && dfaAcqEQ(NULL, ctrllst[usrnum].line_key, 0)) {
      if (haskey(config.line_free_key)) ctrllst[usrnum].priority = 4;
      else {
        if (usrptr->baud < LINE->min_baud) {
          prfmsg(BAUD2LOW, LINE->min_baud);
          audit("Baud too low!", 0);
          return (reject_logon());
        }
        if (!key_check()) {
          prfmsg(NOACCESS);
          audit("Failed KEY access!", 0);
          return (reject_logon());
        }
        if (usrptr->flags & ISGCSU && !(LINE->flags & LINCS)) {
          prfmsg(NOCSUSER);
          audit("C/S Not allowed!", 0);
          return (reject_logon());
        }
        if (LINE->hours[daytoday()][dthour(now())] == 'x') {
          prfmsg(LINELOCK);
          audit("Line-inactive!", 0);
          return (reject_logon());
        }
      }
      if (LINE->give_keys[0][0] != '\0') givkey(usaptr->userid, LINE->give_keys[0]);
      if (LINE->give_keys[1][0] != '\0') givkey(usaptr->userid, LINE->give_keys[1]);
      if (LINE->give_keys[2][0] != '\0') givkey(usaptr->userid, LINE->give_keys[2]);
    }
    if (!class_check()) return (reject_logon());
  }
  if (ctrllst[usrnum].flags & USRINVIS && haskey(config.invisible_key)) {
    usrptr->flags |= INVISB;
    audit("Auto-invisible logon.", 0);
  }
  for (i = 0; i < 30; i++) {
    if (config.spy_users[i][0] != '\0' && sameas(usaptr->userid, config.spy_users[i])
        && (ctrllst[usrnum].log = fopen(create_filename(usaptr->userid), "at")) != NULL) {
      fprintf(ctrllst[usrnum].log, "%s:\n%s - %s: *** USER LOGGED ON ***\n\n", usaptr->userid,
              ncdate(today()), prntim(12, now()));
      ctrllst[usrnum].flags |= USRLOG;
      break;
    }
  }
  get_times(usaptr->userid, 0);
  dfaRstBlk();
  rstmbk();
  return (1);
}

/* Look for a lock that applies to the connecting caller. */
static int check_lock(void)
{
  if (usrnum != nterms - 1 && dfaAcqEQ(NULL, spr("U_%s", usaptr->userid), 0)) {
    if (LOCK->flags & LCKEXP
        && (today() > LOCK->expire_date
            || today() == LOCK->expire_date && (unsigned)now() >= LOCK->expire_time)) {
      dfaDelete();
      audit("User Lock expired, user ok to logon.", 0);
      return (1);
    }
    else {
      setmbk(ctrlmb);
      prfmsg(LOCKEDO, LOCK->reason);
      if (LOCK->flags & LCKSHOW)
        prfmsg(LOCK->flags & LCKEXP ? LOCKFREE : LOCKFRE2, ncdate(LOCK->expire_date),
               prntim(4, LOCK->expire_time));
      rstmbk();
      audit("User can't logon, lock active.", 0);
      return (0);
    }
  }
  return (1);
}

/* Test the caller against class restrictions. */
int EXPORT class_check(void)
{
  int users;

  if (ctrllst[usrnum].state & LINECLS && !haskey(config.class_free_key)
      && dfaAcqEQ(NULL, spr("C_%s", usaptr->curcls), 0) && CLASS->flags & RECACTIV
      && (CLASS->locked_limit < nterms || CLASS->unlocked_limit < nterms)) {
    users = 0;
    for (othusn = 0; othusn < nterms; othusn++) {
      othuap = uacoff(othusn);
      if (sameas(usaptr->curcls, othuap->curcls) && othusn != usrnum) users++;
    }
    if (CLASS->hours[daytoday()][dthour(now())] == 'x') {
      if (CLASS->locked_limit <= users) {
        ctrlints.turned_away++;
        prfmsg(SLOCKED, usaptr->curcls);
        audit("Disconnected, class is in controlled state.", 0);
        return (0);
      }
    }
    else if (CLASS->unlocked_limit <= users) {
      ctrlints.turned_away++;
      prfmsg(SLOCKED, usaptr->curcls);
      audit("Disconnected, class is in uncontrolled state.", 0);
      return (0);
    }
  }
  return (1);
}

/* Look for an access grant for this caller. */
void EXPORT grant_check(int remove)
{
  char *start, *start2, *end;
  char pppuser[30], pppuser2[30];

  DebugLog("G_%s", usaptr->curcls);
  if (ctrllst[usrnum].flags & USRGRANT) {
    dfaAcqEQ(NULL, spr("G_%s", ctrllst[usrnum].flags & USRGRCLS ? usaptr->prmcls : usaptr->curcls),
             0);
    if (remove || GRANT->hours[daytoday()][dthour(now())] != 'x') {
      if (ctrllst[usrnum].flags & USRGRCLS) {
        if (usaptr->userid[0] == '(' && (start = strchr(usaptr->userid, ':')) != NULL) {
          strcpy(vdatmp, start + 1);
          for (end = vdatmp; *end != '\0' && *end != ')'; end++)
            ;
          if (*end == ')') {
            *end = '\0';
            stzcpy(pppuser, usaptr->userid, UIDSIZ);
            stzcpy(usaptr->userid, vdatmp, UIDSIZ);
            DebugLog("Grant 1 swtcls userid is %s", usaptr->userid);
            swtcls(usaptr, 0, usaptr->prmcls, 3, usaptr->daystt);
            stzcpy(usaptr->userid, pppuser, UIDSIZ);
          }
          else DebugLog("Unable to switch %s", usaptr->userid);
        }
        else {
          DebugLog("Grant 1 swtcls userid is %s", usaptr->userid);
          swtcls(usaptr, 0, usaptr->prmcls, 3, usaptr->daystt);
        }
        DebugLog("Switching to %s", usaptr->prmcls);
        dfaAcqEQ(NULL, spr("G_%s", usaptr->curcls), 0);
      }
      if (GRANT->keys[0][0] != '\0') rmvkey(usaptr->userid, GRANT->keys[0]);
      if (GRANT->keys[1][0] != '\0') rmvkey(usaptr->userid, GRANT->keys[1]);
      if (GRANT->keys[2][0] != '\0') rmvkey(usaptr->userid, GRANT->keys[2]);
      ctrllst[usrnum].flags &= ~(USRGRANT | USRGRCLS);
    }
  }
  else if (dfaAcqEQ(NULL, spr("G_%s", usaptr->curcls), 0) && GRANT->flags & RECACTIV
           && GRANT->hours[daytoday()][dthour(now())] == 'x') {
    ctrllst[usrnum].flags |= USRGRANT;
    if (!(usrptr->flags & MASTER)) {
      if (GRANT->keys[0][0] != '\0') givkey(usaptr->userid, GRANT->keys[0]);
      if (GRANT->keys[1][0] != '\0') givkey(usaptr->userid, GRANT->keys[1]);
      if (GRANT->keys[2][0] != '\0') givkey(usaptr->userid, GRANT->keys[2]);
      if (fndcls(GRANT->class_name) != NULL) {
        if (usaptr->userid[0] == '(' && (start2 = strchr(usaptr->userid, ':')) != NULL) {
          strcpy(vdatmp, start2 + 1);
          for (end = vdatmp; *end != '\0' && *end != ')'; end++)
            ;
          if (*end == ')') {
            *end = '\0';
            stzcpy(pppuser2, usaptr->userid, UIDSIZ);
            stzcpy(usaptr->userid, vdatmp, UIDSIZ);
            DebugLog("Grant 2 swtcls userid is %s", usaptr->userid);
            swtcls(usaptr, 0, GRANT->class_name, 0, 0);
            stzcpy(usaptr->userid, pppuser2, UIDSIZ);
          }
          else DebugLog("Unable to switch %s", usaptr->userid);
        }
        else {
          DebugLog("Grant 2 swtcls userid is %s", usaptr->userid);
          swtcls(usaptr, 0, GRANT->class_name, 0, 0);
        }
        DebugLog("Switching to %s", GRANT->class_name);
        ctrllst[usrnum].flags |= USRGRCLS;
      }
    }
    audit("Granted special access.", 0);
  }
}

/* Test the caller's access keys against line restrictions. */
int EXPORT key_check(void)
{
  int i;
  int access;  /* Result of the access checks */
  int minutes;
  int weight;

  ctrllst[usrnum].priority = 0;
  if (LINE->accept_keys[0] != '\0') {
    access = 0;
    stzcpy(input, LINE->accept_keys, 77);
    strcat(input, LINE->reject_keys);
    parsin();
    for (i = 0; i < margc; i++) {
      if (haskey(margv[i])) {
        if (dfaAcqEQ(vdatmp, spr("K_%s", margv[i]), 0) && TMPKEY->flags & RECACTIV) {
          if (TMPKEY->priority > ctrllst[usrnum].priority)
            ctrllst[usrnum].priority = TMPKEY->priority;
          if (TMPKEY->hours[daytoday()][dthour(now())] == 'x') access = 1;
        }
        else access = 1;
      }
    }
  }
  else access = 1;
  if (config.bump_type) minutes = (SHORT)((usaptr->timtdy + 30L) / 60L);
  else minutes = usrptr->minut4 / 4;
  if (ctrllst[usrnum].state & LINECTL && usrptr->minut4 / 4 > LINE->min_time) {
    weight = 4 - ctrllst[usrnum].priority;
    for (i = 1; i < config.max_logons; i++) weight = weight * weight;
    ctrllst[usrnum].bump_score = weight * minutes;
  }
  else ctrllst[usrnum].bump_score = 0;
  return (access);
}

/* Apply the signup rules to a new caller. */
int EXPORT new_check(char *result)
{
  int i;
  int month;
  int year;
  char birth[20];
  int len;

  ctrlints.rejected++;
  if (config.newuser & NEWFIRST && !samein(" ", usaptr->usrnam)) {
    stzcpy(result, "User did not pass new user control: No last name.", 80);
    audit(result, 1);
    return (0);
  }
  if (config.newuser & NEWADDR) {
    len = strlen(usaptr->usrad2);
    for (i = 0; i < len; i++) {
      if (isdigit(usaptr->usrad2[i])) break;
    }
    if (i == len) {
      stzcpy(result, "User did not pass new user control: No street number entered.", 80);
      audit(result, 1);
      return (0);
    }
    for (i = 0; i < len; i++) {
      if (isalpha(usaptr->usrad2[i])) break;
    }
    if (i == len || !samein(" ", usaptr->usrad2)) {
      stzcpy(result, "User did not pass new user control: No street entered.", 80);
      audit(result, 1);
      return (0);
    }
  }
  if (config.newuser & KILFIELDS) {
    for (month = 0; month < 390; month += 78) {
      stzcpy(input, &config.bad_words[month], 77);
      parsin();
      for (i = 0; i < margc; i++) {
        if (config.newuser & KILUSER && samein(margv[i], usaptr->userid)
            || config.newuser & KILNAME && samein(margv[i], usaptr->usrnam)
            || config.newuser & KILCOMP && samein(margv[i], usaptr->usrad1)
            || config.newuser & KILSTRT && samein(margv[i], usaptr->usrad2)
            || config.newuser & KILCITY && samein(margv[i], usaptr->usrad3)
            || config.newuser & KILCTRY && samein(margv[i], usaptr->usrad4)
            || config.newuser & KILPSWD && samein(margv[i], usaptr->psword)) {
          stzcpy(result, spr("User did not pass new user control: Kill word %s.", margv[i]), 80);
          audit(result, 1);
          return (0);
        }
      }
    }
  }
  if (config.newuser & PRFFIELDS) {
    stzcpy(input, "fuck shit bitch cunt twat fuk", 256);
    parsin();
    for (i = 0; i < margc; i++) {
      if (config.newuser & PRFUSER && samein(margv[i], usaptr->userid)
          || config.newuser & PRFNAME && samein(margv[i], usaptr->usrnam)
          || config.newuser & PRFCOMP && samein(margv[i], usaptr->usrad1)
          || config.newuser & PRFSTRT && samein(margv[i], usaptr->usrad2)
          || config.newuser & PRFCITY && samein(margv[i], usaptr->usrad3)
          || config.newuser & PRFCTRY && samein(margv[i], usaptr->usrad4)
          || config.newuser & PRFPSWD && samein(margv[i], usaptr->psword)) {
        stzcpy(result, "User did not pass new user control: Profanity.", 80);
        audit(result, 1);
        return (0);
      }
    }
  }
  if (config.newuser & NEWPHONE) {
    len = strlen(usaptr->usrpho);
    for (i = 0; i < len; i++) {
      if (isalpha(usaptr->usrpho[i])) {
        stzcpy(result, "User did not pass new user control: Used letters in phone number.", 80);
        audit(result, 1);
        return (0);
      }
    }
  }
  if (config.newuser & KILPHONE) {
    for (month = 0; month < 390; month += 78) {
      stzcpy(input, &config.bad_phones[month], 77);
      parsin();
      for (i = 0; i < margc; i++) {
        if (samein(margv[i], usaptr->usrpho)) {
          stzcpy(result, spr("User did not pass new user control: Kill number %s.", margv[i]), 80);
          audit(result, 1);
          return (0);
        }
      }
    }
  }
  if (config.newuser & NEWAGE) {
    strcpy(birth, usaptr->birthd); // YYYYMMDD
    i = atol(birth + 6);
    birth[6] = '\0';
    month = atol(birth + 4);
    birth[4] = '\0';
    year = atol(birth);
    i = ddyear(today()) - year
        - (ddmon(today()) < month || (ddmon(today()) == month && i > ddday(today())) ? 1 : 0);
    if (i < config.min_age) {
      stzcpy(result, "User did not pass new user control: Too young.", 80);
      audit(result, 1);
      return (0);
    }
    if (i > config.max_age) {
      stzcpy(result, "User did not pass new user control: Too old.", 80);
      audit(result, 1);
      return (0);
    }
  }
  ctrlints.rejected--;
  if (config.newuser & NEWRULES) ctrllst[usrnum].flags |= USRRULES;
  stzcpy(result, "User passed new user control.", 80);
  audit(result, 1);
  return (1);
}

/* Handle the host's mail notification hook. */
void EXPORT ctrl_emlsdrou(void)
{
  static struct message newmsg;
  int i;
  int save_clingo;
  int passed;
  int offset;
  char result[80];
  void *work;

  dfaSetBlk(ctrlbt);
  get_times(usaptr->userid, 1);
  dfaRstBlk();
  setmbk(ctrlmb);
  save_clingo = clingo;
  clingo = 0;
  passed = new_check(result);
  if (passed || config.newuser & NEWMAILA) {
    ctrlints.signups++;
    for (offset = 0; offset < 150; offset += 30) {
      if (config.forward_to[0][offset] != '\0') {
        memset(&newmsg, 0, sizeof(struct message));
        if (config.forward_to[0][offset] == '/') {
          newmsg.forum = getfid(&config.forward_to[0][offset + 1]);
          if (newmsg.forum == 0) continue;
        }
        else newmsg.forum = 0;
        strcpy(newmsg.to, &config.forward_to[0][offset]);
        stzcpy(newmsg.from, "Sysop", UIDSIZ);
        stzcpy(newmsg.topic,
               passed ? "* New User Notification *" : "* New User Notification * Bad user!", 51);
        newmsg.flags = NODEL | NOMOD;
        clrprf();
        prfmsg(NEW100);
        shwusr(usaptr);
        prfmsg(NEW110, usrptr->baud);
        if (ctrllst[usrnum].flags & USRTCPIP) {
          prfmsg(NEW121);
          if (ctrllst[usrnum].flags & USRKNOWN) prfmsg(NEW131);
        }
        prf("%s\r", result);
        *vdatmp = '\r';
        stzcpy(&vdatmp[1], xlttxv(stpans(prfbuf), vdasiz - 1), vdasiz - 1);
        newmsg.msgid = ++sv.msgtot;
        newmsg.crdate = today();
        newmsg.crtime = now();
        work = galmalloc(GMEWRKSZ);
        inigmerq(work);
        if (valadr(work, newmsg.from, newmsg.to, 0)) gmeSendMsg(work, &newmsg, vdatmp, "", "");
        clsgmerq(work);
        galfree(work);
        clrprf();
        if (onsys(&config.forward_to[0][offset])) {
          prfmlt(passed ? NEWUSEM : NEWUSEM2, usaptr);
          injoth();
        }
      }
    }
    clrprf();
  }
  if ((passed || config.newuser & NEWFILEA)
      && (ctrllst[usrnum].log = fopen("DIALCTRL\\NEWUSERS.TXT", "at")) != NULL) {
    for (i = 0; i < strlen(config.email_fields); i++) {
      if (i != 0) fprintf(ctrllst[usrnum].log, "\t");
      switch (toupper(config.email_fields[i])) {
      case 'A':
        fprintf(ctrllst[usrnum].log, usaptr->userid);
        break;
      case 'B':
        fprintf(ctrllst[usrnum].log, usaptr->usrnam);
        break;
      case 'C':
        fprintf(ctrllst[usrnum].log, usaptr->usrad1);
        break;
      case 'D':
        fprintf(ctrllst[usrnum].log, usaptr->usrad2);
        break;
      case 'E':
        fprintf(ctrllst[usrnum].log, usaptr->usrad3);
        break;
      case 'F':
        fprintf(ctrllst[usrnum].log, usaptr->usrad4);
        break;
      case 'G':
        fprintf(ctrllst[usrnum].log, usaptr->usrpho);
        break;
      case 'H':
        fprintf(ctrllst[usrnum].log, usaptr->birthd);
        break;
      case 'I':
        fprintf(ctrllst[usrnum].log, usaptr->sex == 'M' ? "Male" : "Female");
        break;
      case 'J':
        fprintf(ctrllst[usrnum].log, usaptr->psword);
        break;
      case 'K':
        fprintf(ctrllst[usrnum].log, ncdate(usaptr->credat));
      }
    }
    fprintf(ctrllst[usrnum].log, "\n");
    fclose(ctrllst[usrnum].log);
    ctrllst[usrnum].log = NULL;
  }
  if (!passed) {
    switch (config.newuser_punish) {
    case 1:
      dfaSetBlk(accbb);
      if (dfaAcqEQ(NULL, usaptr, 0)) {
        ACCREC->flags |= SUSPEN;
        dfaUpdate(NULL);
      }
      dfaRstBlk();
    case 0:
      byenow(LATERMAN);
      break;
    case 2:
      delacct(usaptr->userid);
      break;
    }
  }
  else {
    clingo = save_clingo;
    rstmbk();
    if (old_emlsdrou != NULL) (*old_emlsdrou)();
  }
}

/* Check the proposed user ID through the host hook. */
int ctrl_chkuid(char *userid)
{
  int result;
  int unlocked;

  if (!(DialCTRL & CTLOPEN)) return ((*old_chkuid)(userid));
  if (sameto("I:", userid)) {
    ctrllst[usrnum].flags |= USRINVIS;
    strcpy(userid, &userid[2]);
  }
  if (is_online(userid) && config.options & OPTGHOST) {
    strcpy(input, userid);
    parsin();
    if (load_account()) {
      ctrllst[usrnum].flags |= USRGHOST;
      audit("User might be ghosted.", 0);
      shochl("User Logging on (might be ghosted)...", 15, baudat(usrptr->baud, 0));
      usrptr->usetmr = 0;
      return (0);
    }
  }
  result = (*old_chkuid)(userid);
  if (config.rodent & LOGSUSP && result == 3 && usaptr->flags & SUSPEN) {
    audit("Suspended user attempted to logon.", 0);
    return (result);
  }
  if (result == 0) {
    dfaSetBlk(ctrlbt);
    unlocked = check_lock();
    dfaRstBlk();
    if (unlocked == 0) {
      byenow(PAMSG);
      result = 5;
      audit("Locked user attempted to logon.", 0);
    }
  }
  return (result);
}

/* Check the proposed password through the host hook. */
int ctrl_chkpsw(char *password)
{
  int ok, saved;

  ok = (*old_chkpsw)(password);
  dfaSetBlk(ctrlbt);
  get_times(usaptr->userid, 0);
  if (ok) TIMREC->bad_passwords = 0;
  else TIMREC->bad_passwords++;
  dfaUpdateDup(NULL);
  dfaRstBlk();
  if (!ok) {
    if (config.rodent & LOGBADPW) {
      audit(spr("Invalid Password Attempt: %s", password), 2);
    }
    if (config.bad_pswd_max != 0 && TIMREC->bad_passwords > config.bad_pswd_max) {
      setmbk(ctrlmb);
      lock_user(config.pswd_lock_len, getmsg(PSWRSN), 0);
      byenow(PSWRSN);
      rstmbk();
      dfaSetBlk(ctrlbt);
      get_times(usaptr->userid, 0);
      TIMREC->bad_passwords = 0;
      dfaUpdateDup(NULL);
      dfaRstBlk();
      usrptr->countr = 3;
      audit(spr("Account locked, %d invalid password attempts.", config.bad_pswd_max), 2);
    }
  }
  else if (ok && ctrllst[usrnum].flags & USRGHOST) {
    othusn = ctrllst[usrnum].target;
    othuap = uacoff(othusn);
    setmbk(ctrlmb);
    if (usroff(othusn)->usrcls == ACTUSR) {
      saved = usrnum;
      curusr(othusn);
      byenow(GHOST1);
      curusr(saved);
    }
    else btuinj(othusn, 1);
    prfmsg(GHOST2);
    outprf(usrnum);
    rstmbk();
    audit("User was ghosted.", 0);
  }
  return (ok);
}

/* Apply the configured Teleconference protection. */
void tlcbomb(void)
{
  int i;

  if (config.rodent & TELEPROT && config.tele_module[0] != '\0')
    for (i = 1; i < nmods; i++) {
      if (sameas(module[i]->descrp, config.tele_module)) {
        if (old_dfsthn == NULL) old_dfsthn = module[i]->stsrou;
        module[i]->stsrou = ctrl_dfsthn;
        return;
      }
    }
}

/* Process a status change from the host. */
void ctrl_dfsthn(void)
{
  if (config.rodent & TELEPROT && usrptr->substt == 2 && usrptr->flags & NOGLOB
      && (status == 254 || status == 251 || btuibw(usrnum) > 127)) {
    btulok(usrnum, 1);
    btucli(usrnum);
    btuclo(usrnum);
    btuinj(usrnum, 3);
    btulok(usrnum, 0);
  }
  else if (old_dfsthn != NULL) (*old_dfsthn)();
}

/* Handle the new message notification from the host. */
void ctrl_newmsghook(char *work, struct message *msg, char *text)
{
  int found;

  dfaSetBlk(accbb);
  found = dfaAcqEQ(NULL, msg->to, 0);
  dfaRstBlk();
  if (found != 0) {
    dfaSetBlk(ctrlbt);
    memset(ctrlbt->data, 0, sizeof(struct time_rec));
    found = dfaAcqEQ(NULL, spr("T_%s", accbb->data), 0);
    TIMREC->new_mail += 1L;
    TIMREC->total_mail += 1L;
    if (found != 0) dfaUpdateDup(NULL);
    else {
      stzcpy(TIMREC->key, spr("T_%s", usaptr->userid), 32);
      dfaInsertDup(NULL);
    }
    dfaRstBlk();
  }
  if (old_newmsghook != NULL) (*old_newmsghook)(work, msg, text);
}

/* Apply CONTROL's credit adjustments for this caller. */
void ctrl_decusr(void)
{
  if (usroff(decusn)->usrcls != 0) {
    deccst +=
        (ctrllst[decusn].key_rate >> 2) + ((ctrllst[decusn].key_rate & 3) > (decusp->minut4 & 3));
    deccst +=
        (ctrllst[decusn].line_rate >> 2) + ((ctrllst[decusn].line_rate & 3) > (decusp->minut4 & 3));
    if (uacoff(decusn)->userid[0] == '(' && strchr(uacoff(decusn)->userid, ':') != NULL) {
      usroff(decusn)->crdrat = deccst << 2;
      DebugLog("%s crdrat:%d deccst=%d", uacoff(decusn), usroff(decusn)->crdrat, deccst);
    }
  }
  (*old_decusr)();
}

/* Run the per-second connection checks. */
static void every_second(void)
{
  static int seconds = 0;

  seconds ^= 1;
  for (usrnum = 0; usrnum < nterms; usrnum++) {
    curusr(usrnum);
    if (usrptr->usrcls >= BBSPRV) {
      if (seconds != 0) ctrllst[usrnum].page_count = ctrllst[usrnum].input_count = 0;
      if (!btuibw(usrnum)) ctrllst[usrnum].idle_secs++;
      else ctrllst[usrnum].idle_secs = 0;
    }
  }
  rtkick(1, every_second);
}

/* Run the minute timer for active sessions. */
static void every_minute(void)
{
  ctrlints.yearday = ddday(today()) - 1;
  ctrlints.yearday += daymons[ddmon(today()) - 1];
  setmbk(ctrlmb);
  for (usrnum = 0; usrnum < nterms; usrnum++) {
    curusr(usrnum);
    if (usrptr->usrcls > VACANT) {
      if (usrptr->baud > 14400) ctrllst[usrnum].minutes_high++;
      else ctrllst[usrnum].minutes_low++;
      if (ctrllst[usrnum].flags & USRIDLE) {
        prfmsg(IDLEWARN, "1 minute");
        othusn = usrnum;
        injoth();
        clrprf();
      }
    }
  }
  rstmbk();
  rtkick(60, every_minute);
  if (!(DialCTRL & CTLRATES)) {
    initask(check_rates);
    DialCTRL |= CTLRATES;
  }
}

/* Run the two-minute maintenance cycle. */
static void every_2minutes(void)
{
  struct message msg;

  initask(check_users);
  if ((config.actcod == NULL && config.demo_days > 14 && DialCTRL & CTLOPEN
       || today() == config.demo_start)
      && !(DialCTRL & CTLNOTIFY)) {
    DialCTRL |= CTLNOTIFY;
    memset(&msg, 0, sizeof(struct message));
    msg.forum = 0;
    strcpy(msg.to, "INT:dialsoft@jungle.net");
    stlcpy(msg.from, "Sysop", 30);
    stlcpy(msg.topic, spr("%s: %s", verinfo, bturno), 51);
    msg.flags = NODEL | NOMOD;
    clrprf();
    setmbk(ctrlmb);
    prfmsg(SYSINFO, config.demo_days, verinfo, ncdate(today()), prntim(12, now()), bbsttl, bturno,
           company, addres1, addres2, dataph, liveph);
    rstmbk();
    stlcpy(vdatmp, xlttxv(stpans(prfbuf), vdasiz - 1), _txtlen);
    simpsnd(&msg, vdatmp, NULL);
    clrprf();
  }
}

/* Review connected users for line and time limits. */
static void check_users(int taskid)
{
  static int channo = 0;  /* Host channel number */
  int target;  /* Target of the current action */
  int best;
  int unum;  /* User channel number */
  char *start, *end;
  char *group;

  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  if (channo < nterms) {
    curusr(channo);
    channo++;
    if (usrptr->usrcls >= BBSPRV && usrptr->usrcls != SUPIPG) {
      if (usaptr->userid[0] == '(' && (start = strchr(usaptr->userid, ':')) != NULL) {
        strcpy(vdatmp, ++start);
        for (end = vdatmp; *end != '\0' && *end != ')'; end++)
          ;
        if (*end == ')') {
          *end = '\0';
          get_times(vdatmp, 0);
          TIMREC->minutes[ctrlints.yearday] = (int)((usaptr->timtdy + 30L) / 60L);
          for (best = ctrlints.yearday + 1; best < daymons[ddmon(today())]; best++)
            TIMREC->minutes[best] = 0;
          dfaUpdateDup(NULL);
        }
        else DebugLog("Unable to switch %s", usaptr->userid);
      }
      else if (dthour(now()) == 23 && dtmin(now()) >= 55) {
        get_times(usaptr->userid, 0);
        TIMREC->minutes[ctrlints.yearday] = (int)((usaptr->timtdy + 30L) / 60L);
        for (best = ctrlints.yearday + 1; best < daymons[ddmon(today())]; best++)
          TIMREC->minutes[best] = 0;
        dfaUpdateDup(NULL);
      }
      if (!(usrptr->flags & MASTER)) {
        if (ctrllst[usrnum].flags & USRBUMP) {
          audit("User disconnected, system full.", 2);
          byenow(BUMPED);
          ctrllst[usrnum].flags = 0L;
          return;
        }
        if (ctrllst[usrnum].line_key[0] != '\0' && !haskey(config.line_free_key)
            && dfaAcqEQ(NULL, ctrllst[usrnum].line_key, 0)) {
          if (!key_check()) {
            byenow(NOACCESS);
            audit("No key access!", 0);
            return;
          }
          if (LINE->max_time != 0 && usrptr->minut4 / 4 > LINE->max_time) {
            byenow(ON2LONG, LINE->max_time);
            audit(spr("Maximum line time disconnect: %d minutes.", LINE->max_time), 2);
            return;
          }
          if (LINE->idle_limit != 0 && !haskey(config.idle_free_key)) {
            if (ctrllst[usrnum].flags & USRIDLE) {
              byenow(IDLE2LNG, LINE->idle_limit);
              audit(spr("Idle disconnect: %d minutes.", LINE->idle_limit), 2);
              return;
            }
            if (ctrllst[usrnum].idle_secs / 60 > LINE->idle_limit - 2) {
              ctrllst[usrnum].flags |= USRIDLE;
              prfmsg(IDLEWARN, "2 minutes");
              if (usrptr->flags & NOINJO && config.options & OPTWARN) outprf(usrnum);
              else {
                othusn = usrnum;
                injoth();
              }
              clrprf();
              return;
            }
          }
        }
        if (!class_check()) byenow(PAMSG);
        dfaSetBlk(ctrlbt);
        grant_check(0);
        dfaRstBlk();
      }
    }
  }
  else {
    *vdatmp = '\0';
    for (unum = 0; unum < nterms; unum++) {
      group = spr("%s,", ctrllst[unum].line_key);
      if (ctrllst[unum].line_key[0] != '\0' && ctrllst[unum].state & LINECTL && !samein(group, vdatmp)
          && dfaAcqEQ(NULL, ctrllst[unum].line_key, 0) && LINE->full_percent != 0
          && line_usage(ctrllst[unum].line_key) >= LINE->full_percent) {
        strcat(vdatmp, group);
        target = 0;
        for (channo = 0; channo < config.bump_minutes && target != -1; channo++) {
          target = -1;
          best = 0;
          for (usrnum = 0; usrnum < nterms; usrnum++) {
            curusr(usrnum);
            if (sameas(ctrlbt->data, ctrllst[usrnum].line_key) && !(ctrllst[usrnum].flags & USRBUMP)
                && ctrllst[usrnum].bump_score > best) {
              best = ctrllst[usrnum].bump_score;
              target = usrnum;
            }
          }
          if (target != -1) {
            curusr(target);
            if (config.lock_minutes != 0) {
              lock_user(config.lock_minutes, getmsg(BLOCKRSN), 1);
              audit(spr("2 minute warning, system full. Lock out for %d minutes enabled.",
                        config.lock_minutes),
                    2);
            }
            else audit("2 minute warning, system full.", 2);
            ctrllst[target].flags |= USRBUMP;
            prfmsg(BUMPWARN);
            if (usrptr->flags & NOINJO && config.options & OPTWARN) outprf(usrnum);
            else {
              othusn = target;
              injoth();
            }
            clrprf();
          }
        }
      }
    }
    channo = 0;
    mfytask(taskid, NULL);
    rtkick(120, every_2minutes);
  }
  rstmbk();
  dfaRstBlk();
}

/* Recalculate the credit rates for active callers. */
static void check_rates(int taskid)
{
  static long keypos = 0;  /* Position in the access key list */
  int found;

  dfaSetBlk(ctrlbt);
  if (keypos == 0L) {
    for (usrnum = 0; usrnum < nterms; usrnum++) ctrllst[usrnum].key_rate = 0;
    dfaQueryGE("K_", 0);
    dfaAbsRec(NULL, 0);
  }
  else dfaGetAbs(NULL, keypos, 0);
  if ((found = sameto("K_", KEYREC->key)) > 0 && KEYREC->credit_rate != 0)
    for (usrnum = 0; usrnum < nterms; usrnum++) {
      curusr(usrnum);
      if (usrptr->usrcls != VACANT && !(usaptr->flags & HASMST)
          && KEYREC->hours[daytoday()][dthour(now())] != 'x' && haskey(KEYREC->name))
        ctrllst[usrnum].key_rate += KEYREC->credit_rate;
    }
  if (found != 0 && dfaQueryNX()) keypos = dfaAbs();
  else {
    keypos = 0L;
    mfytask(taskid, NULL);
    DialCTRL &= ~CTLRATES;
  }
  dfaRstBlk();
}

/* Handle the arrival of a client/server user. */
void CSUserConnect(void) // a client/server user is on
{
  int host;  /* Host selected for the connection */
  struct clstab *class;

  class = usrptr->cltptr;
  DebugLog("%s %s", usaptr->userid, usrptr->usrcls == SUPLON ? "logon" : "logoff");
  if (DialCTRL & CTLOPEN) {
    setmbk(ctrlmb);
    dfaSetBlk(ctrlbt);
    if (!(usaptr->flags & UNDAXS)
        && (haskey(config.protect_key)
            || !(class->flags & DAYEXP) && config.options & OPTPROT)) {
      usaptr->flags |= UNDAXS;
      dfaSetBlk(accbb);
      if (dfaAcqEQ(NULL, usaptr, 0)) dfaUpdate(usaptr);
      dfaRstBlk();
      audit("User automatically protected from deletion.", 0);
    }
    if (!(usrptr->flags & MASTER)) {
      if (ctrllst[usrnum].flags & USRKNOWN && get_ipcontrol(&host)) {
        if (IPREC->keys[0][0] != '\0') givkey(usaptr->userid, IPREC->keys[0]);
        if (IPREC->keys[1][0] != '\0') givkey(usaptr->userid, IPREC->keys[1]);
        if (IPREC->keys[2][0] != '\0') givkey(usaptr->userid, IPREC->keys[2]);
        if (!haskey(IPREC->ignore_key)
            && (IPREC->start_class[0] == '\0' || sameas(IPREC->start_class, usaptr->curcls))
            && fndcls(IPREC->give_class) != NULL) {
          DebugLog("TCP/IP Checking swtcls userid is %s", usaptr->userid);
          swtcls(usaptr, IPREC->flags & IPPERM, IPREC->give_class, 0, 0);
          DebugLog("Switching to %s", IPREC->give_class);
        }
        ctrllst[usrnum].flags |= USRIPCLS;
        if (fndcls(IPREC->perm_class) != NULL)
          stzcpy(usaptr->prmcls, IPREC->perm_class, KEYSIZ);
      }
      if (IPREC->flags & IPINVIS) usrptr->flags |= INVISB;
      audit("IP Control active on this channel.", 0);
      dfaSetBlk(ctrlbt);
      grant_check(0);
      dfaRstBlk();
    }
  }
}

/* Initialize the line when the user logs on. */
GBOOL ulogon(void)
{
  int host;  /* Host selected for the connection */
  int stay;
  char *field;
  struct clstab *class;
  int substt;  /* Input state within the module */
  char *start, *end;
  char pppuser[30];

  stay = 0;
  class = usrptr->cltptr;
  DebugLog("%s %s", usaptr->userid, usrptr->usrcls == SUPLON ? "logon" : "logoff");
  if (!(DialCTRL & CTLOPEN)) return (0);
  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  substt = usrptr->substt;
  switch (substt) {
  case -1:
    stay = 1;
    break;
  case 163:
    if (toupper(*margv[0]) == 'N') {
      byenow(BADBOY);
      audit(spr("Disconnected: User didn't accept our rules."), 0);
      stay = -1;
    }
    else if (toupper(*margv[0]) == 'Y') {
      prfmsg(GOODBOY);
      get_times(usaptr->userid, 0);
      TIMREC->flags &= ~TIMRULES;
      dfaUpdateDup(NULL);
      ctrllst[usrnum].flags &= ~USRRULES;
      usrptr->substt = 0;
    }
    else {
      prfmsg(THERULES);
      stay = 1;
    }
  case 0:
    if (usrptr->substt == 0) {
      if (usrptr->usrcls == SUPLON) {
        if (!(usaptr->flags & UNDAXS)
            && (haskey(config.protect_key)
                || !(class->flags & DAYEXP) && config.options & OPTPROT)) {
          usaptr->flags |= UNDAXS;
          dfaSetBlk(accbb);
          if (dfaAcqEQ(NULL, usaptr, 0)) dfaUpdate(usaptr);
          dfaRstBlk();
          audit("User automatically protected from deletion.", 0);
        }
        if (!(usrptr->flags & MASTER)) {
          if (ctrllst[usrnum].flags & USRRULES) {
            usrptr->substt = THERULES;
            prfmsg(THERULES);
            outprf(usrnum);
            return (1);
          }
          if (ctrllst[usrnum].flags & USRTCPIP && config.ip_field != 0) {
            switch (config.ip_field) {
            case 1:
              field = usaptr->usrad1;
              break;
            case 2:
              field = usaptr->usrad2;
              break;
            case 3:
              field = usaptr->usrad3;
              break;
            case 4:
              field = usaptr->usrad4;
              break;
            case 5:
              field = usaptr->usrpho;
            }
            stzcpy(field, tvar_ipaddr(), 30);
          }
          if (ctrllst[usrnum].flags & USRKNOWN && get_ipcontrol(&host)) {
            if (IPREC->keys[0][0] != '\0') givkey(usaptr->userid, IPREC->keys[0]);
            if (IPREC->keys[1][0] != '\0') givkey(usaptr->userid, IPREC->keys[1]);
            if (IPREC->keys[2][0] != '\0') givkey(usaptr->userid, IPREC->keys[2]);
            if (!haskey(IPREC->ignore_key)
                && (IPREC->start_class[0] == '\0' || sameas(IPREC->start_class, usaptr->curcls))
                && fndcls(IPREC->give_class) != NULL) {
              if (usaptr->userid[0] == '(' && (start = strchr(usaptr->userid, ':')) != NULL) {
                strcpy(vdatmp, ++start);
                for (end = vdatmp; *end != '\0' && *end != ')'; end++)
                  ;
                if (*end == ')') {
                  *end = '\0';
                  stzcpy(pppuser, usaptr->userid, UIDSIZ);
                  stzcpy(usaptr->userid, vdatmp, UIDSIZ);
                  DebugLog("TCP/IP Checking swtcls userid is %s", usaptr->userid);
                  swtcls(usaptr, IPREC->flags & IPPERM, IPREC->give_class, 0, 0);
                  stzcpy(usaptr->userid, pppuser, UIDSIZ);
                }
                else DebugLog("Unable to switch %s", usaptr->userid);
              }
              else {
                DebugLog("TCP/IP Checking swtcls userid is %s", usaptr->userid);
                swtcls(usaptr, IPREC->flags & IPPERM, IPREC->give_class, 0, 0);
              }
              DebugLog("Switching to %s", IPREC->give_class);
              ctrllst[usrnum].flags |= USRIPCLS;
              if (fndcls(IPREC->perm_class) != NULL)
                stzcpy(usaptr->prmcls, IPREC->perm_class, KEYSIZ);
            }
            if (IPREC->flags & IPINVIS) usrptr->flags |= INVISB;
            audit("IP Control active on this channel.", 0);
          }
          dfaSetBlk(ctrlbt);
          grant_check(0);
          dfaRstBlk();
        }
      }
      if ((usrptr->usrcls == SUPLON && config.options & OPTADON
           || usrptr->usrcls == SUPLOF && config.options & OPTADOFF)
          && show_ad())
        stay = 1;
    }
    break;
  case 75:
    stay = 1;
    break;
  case 76:
    prfmsg(DONEAD);
  }
  outprf(usrnum);
  return (stay);
}

/* Dispatch input for the active CONTROL session. */
GBOOL uinput(void)
{
  char *p;
  char *start;
  char *next;
  int first, last;

  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  if (margc > 0 && (sameas("x", margv[0]) || sameas("exit", margv[0]))) {
    clrxrf();
    switch (usrptr->substt) {
    case MAINPRM1:
      return (0);
    case VIEWLOG:
    case CFGFILE:
    case DUPHDR:
    case SCHHDR:
    case EXPHDR:
      fclose(vda->fp);
    case LCLSHDR:
    case LLINHDR:
    case LTCPHDR:
    case LKEYHDR:
    case LGNTHDR:
    case LLCKHDR:
    case LINHDR:
      prfmsg(ABORTED);
      end_cycle();
      break;
    default:
      goback();
    }
  }
  else {
    do {
      bgncnc();
      switch (usrptr->substt) {
      case 0:
        cncchr();
        if (!(DialCTRL & CTLOPEN)) prfmsg(REGNOW);
        else if (DialCTRL & CTLDEMO) prfmsg(ISDEMO, config.demo_days);
        show_menu();
        usrptr->substt = MAINPRM1;
        break;
      case VIEWLOG:
      case CFGFILE:
      case DUPHDR:
      case SCHHDR:
      case EXPHDR:
        fclose(vda->fp);
      case LCLSHDR:
      case LLINHDR:
      case LTCPHDR:
      case LKEYHDR:
      case LGNTHDR:
      case LLCKHDR:
      case LINHDR:
        prfmsg(ABORTED);
        cncall();
        end_cycle();
        break;
      case MAINPRM1:
        if (sameas(margv[0], "config")) {
          cncall();
          coptions();
        }
        else if (DialCTRL & CTLOPEN) main_menu();
        else {
          cncall();
          prfmsg(REGNOW);
          goback();
        }
        break;
      case CLSNAME:
        if (margc == 0) prfmsg(CLSNAME);
        else if (sameas(nxtcmd, "?")) list_records();
        else classoptions(0);
        break;
      case LINNAME:
        if (margc == 0) prfmsg(LINNAME);
        else if (sameas(nxtcmd, "?")) list_records();
        else lineoptions(0);
        break;
      case TCPNAME:
        if (margc == 0) prfmsg(TCPNAME);
        else if (sameas(nxtcmd, "?")) list_records();
        else tcpipoptions(0);
        break;
      case KEYNAME:
        if (margc == 0) prfmsg(KEYNAME);
        else if (sameas(nxtcmd, "?")) list_records();
        else keyoptions(0);
        break;
      case GNTNAME:
        if (margc == 0) prfmsg(GNTNAME);
        else if (sameas(nxtcmd, "?")) list_records();
        else grantoptions(0);
        break;
      case LCKNAME:
        if (margc == 0) prfmsg(LCKNAME);
        else if (sameas(nxtcmd, "?")) list_records();
        else lockoptions(0);
        break;
      case BUSYWCH:
      case NORMWCH:
      case NANSWCH:
        if (margc == 0) prfmsg(usrptr->substt);
        else if (sameas(nxtcmd, "?")) list_records();
        else {
          if (sameas(nxtcmd, "!")) sprintf(LINE->channels, "0-%02X", nterms - 1);
          else {
            stzcpy(vda->text, cncall(), 77);
            if (!dfaAcqEQ(vdatmp, spr("L_%s", vda->text), 0)) {
              if (linevfy(3, vda->text) == VFYREJ) {
                prfmsg(BUSYBAD);
                prfmsg(usrptr->substt);
                break;
              }
              stzcpy(LINE->channels, vda->text, 77);
            }
          }
          othusn = usrnum;
          next = LINE->channels;
          while (*next != '\0') {
            for (start = next; *next != '\0' && *next != ','; next++);
            if (*next != '\0') {
              *next = '\0';
              next++;
            }
            if (strchr(start, '-') != NULL) sscanf(start, "%X-%X", &first, &last);
            else {
              sscanf(start, "%X", &first);
              last = first;
            }
            for (; first <= last; first++) {
              if ((usrnum = usridx(first)) != -1) {
                curusr(usrnum);
                if (usrnum == nterms - 1) prfmsg(BUSYCON);
                else if (usroff(othusn)->substt == BUSYWCH) {
                  rsmodes[usrnum] = 'B';
                  if (usrptr->usrcls >= BBSPRV) {
                    if (usrnum == othusn) prfmsg(BUSYIGN);
                    else byenow(0);
                    prfmlt(BUSYLIN);
                  }
                  else {
                    prfmsg(BUSYNUS);
                    rstchn();
                  }
                }
                else if (usroff(othusn)->substt == NANSWCH) {
                  rsmodes[usrnum] = 'N';
                  if (usrptr->usrcls >= BBSPRV) {
                    if (usrnum == othusn) prfmsg(NANSIGN);
                    else byenow(0);
                    prfmlt(NANSLIN);
                  }
                  else {
                    prfmsg(NANSNUS);
                    rstchn();
                  }
                }
                else if (usroff(othusn)->substt == NORMWCH) {
                  prfmlt(SETNORM);
                  rsmodes[usrnum] = 0;
                  if (usrptr->usrcls == VACANT) rstchn();
                }
              }
              else prfmlt(BUSYINV);
              outmlt(othusn);
              clrmlt();
            }
          }
          curusr(othusn);
          goback();
        }
        cncall();
        break;
      case DCLSNAME:
      case DLINNAME:
      case DTCPNAME:
      case DKEYNAME:
      case DGNTNAME:
      case DLCKNAME:
        if (margc == 0) prfmsg(usrptr->substt);
        else if (sameas(nxtcmd, "?")) list_records();
        else {
          strcpy(vda->text, vda->key);
          strcat(vda->text, cncall());
          if (dfaAcqGE(vdatmp, vda->text, 0) && sameto(vda->key, vdatmp)) {
            usrptr->substt++;
            stzcpy(vda->text, vdatmp, 32);
            prfmsg(usrptr->substt, &vda->text[2]);
          }
          else {
            prfmsg(usrptr->substt - 1);
            prfmsg(usrptr->substt);
          }
        }
        cncall();
        break;
      case DCLSSURE:
      case DLINSURE:
      case DTCPSURE:
      case DKEYSURE:
      case DGNTSURE:
      case DLCKSURE:
        if (margc == 0 || sameas(nxtcmd, "?")) prfmsg(usrptr->substt, &vda->text[2]);
        else {
          if (cncyesno() == 'Y') {
            if (dfaAcqEQ(NULL, vda->text, 0)) {
              dfaDelete();
              if (usrptr->substt == DLCKSURE && dfaAcqEQ(NULL, spr("T_%s", &vdatmp[2]), 0)) {
                TIMREC->bad_passwords = 0;
                dfaUpdateDup(NULL);
              }
            }
            prfmsg(usrptr->substt + 1);
            goback();
          }
          else {
            prfmsg(REMABTD);
            goback();
          }
        }
        cncall();
        break;
      case DUPFNAME:
      case SCHFNAME:
      case EXPFNAME:
        if (sameas(nxtcmd, "?")) prfmsg(usrptr->substt, vda->key);
        else {
          stzcpy(vda->answers, cncall(), 256);
          if (vda->answers[0] != '\0') {
            if (*fnroot(vda->answers) != '\0' && rsvnam(vda->answers)) {
              prfmsg(ILLFNAME);
              prfmsg(usrptr->substt, vda->key);
              break;
            }
            strcpy(vda->key, strupr(vda->answers));
          }
          if (strchr(vda->key, '\\') == NULL) strcpy(vda->key, spr(".\\DIALCTRL\\%s", vda->key));
          switch (usrptr->substt) {
          case SCHFNAME:
            dfaSetBlk(accbb);
            dfaQueryGE("", 0);
            dfaAbsRec(&vda->acct, 0);
            vda->position = 0L;
            if ((vda->fp = fopen(vda->key, "wt")) == NULL) goback();
            else {
              prfmsg(SCH100, verinfo, ncdate(today()), prntim(12, now()), vda->text);
              file_output(vda->fp);
              start_cycle(SCHHDR);
            }
            prfmsg(SCHHDR);
            break;
          case EXPFNAME:
            dfaSetBlk(accbb);
            dfaQueryGE("", 0);
            dfaAbsRec(&vda->acct, 0);
            vda->position = 0L;
            if ((vda->fp = fopen(vda->key, "wt")) == NULL) goback();
            else {
              start_cycle(EXPHDR);
              prfmsg(EXPHDR);
            }
            break;
          case DUPFNAME:
            usrptr->substt = DUPHDR;
            dfaSetBlk(accbb);
            dfaQueryGE("", 0);
            dfaAbsRec(&vda->acct, 0);
            vda->position = 0L;
            if ((vda->fp = fopen(vda->key, "wt")) == NULL) goback();
            else {
              prfmsg(DUP101, verinfo, ncdate(today()), prntim(12, now()));
              file_output(vda->fp);
              start_cycle(DUPHDR);
            }
            prfmsg(DUPHDR);
          }
        }
        cncall();
        break;
      case SCHWHAT:
        if (margc == 0 || sameas(nxtcmd, "?")) {
          prfmsg(SCHWHAT);
          cncall();
        }
        else {
          stzcpy(vda->text, cncall(), UIDSIZ);
          stzcpy(vda->key, "DIALCTRL.SEA", 256);
          usrptr->substt = SCHFNAME;
          prfmsg(SCHFNAME, vda->key);
        }
        break;
      case EXPWHAT:
        if (sameas(nxtcmd, "?")) {
          prfmsg(EXPWHAT, config.dup_fields);
          cncall();
        }
        else {
          if (margc == 0) stzcpy(vda->text, config.dup_fields, 30);
          else stzcpy(vda->text, strupr(cncall()), 26);
          for (p = vda->text; *p != '\0'; p++) {
            if (*p < 'A' || *p > 'S') break;
          }
          if (*p == '\0') {
            stzcpy(vda->key, "ACCOUNTS.TXT", 256);
            usrptr->substt = EXPFNAME;
            prfmsg(EXPFNAME, vda->key);
          }
          else {
            prfmsg(EXPBAD);
            prfmsg(EXPWHAT, config.dup_fields);
          }
        }
        break;
      }
    } while (!endcnc());
  }
  outprf(usrnum);
  return (1);
}

/* Release session state when the line disconnects. */
void uhngup(void)
{
  int i;
  char *start, *end;
  char pppuser[30];

  DebugLog("%s hangup", usaptr->userid);
  dfaSetBlk(ctrlbt);
  get_times(usaptr->userid, 0);
  TIMREC->minutes[ctrlints.yearday] = (int)((usaptr->timtdy + 30L) / 60L);
  for (i = ctrlints.yearday + 1; daymons[ddmon(today())] > i; i++) TIMREC->minutes[i] = 0;
  TIMREC->total_mail = 0L;
  dfaUpdateDup(NULL);
  if (ctrllst[usrnum].flags & USRLOG) {
    fprintf(ctrllst[usrnum].log, "\n\n%s - %s: *** USER LOGGED OFF ***\n\n", ncdate(today()),
            prntim(12, now()));
    fclose(ctrllst[usrnum].log);
  }
  if (dfaAcqEQ(NULL, ctrllst[usrnum].line_key, 0)) {
    if (LINE->give_keys[0][0] != '\0') rmvkey(usaptr->userid, LINE->give_keys);
    if (LINE->give_keys[1][0] != '\0') rmvkey(usaptr->userid, LINE->give_keys[1]);
    if (LINE->give_keys[2][0] != '\0') rmvkey(usaptr->userid, LINE->give_keys[2]);
  }
  if (ctrllst[usrnum].flags & USRKNOWN && get_ipcontrol(&i)) {
    if (ctrllst[usrnum].flags & USRIPCLS) {
      if (usaptr->userid[0] == '(' && (start = strchr(usaptr->userid, ':')) != NULL) {
        strcpy(vdatmp, ++start);
        for (end = vdatmp; *end != '\0' && *end != ')'; end++)
          ;
        if (*end == ')') {
          *end = '\0';
          stzcpy(pppuser, usaptr->userid, UIDSIZ);
          stzcpy(usaptr->userid, vdatmp, UIDSIZ);
          DebugLog("swtcls 3 userid is %s", usaptr->userid);
          swtcls(usaptr, 0, usaptr->prmcls, 3, usaptr->daystt);
          stzcpy(usaptr->userid, pppuser, UIDSIZ);
        }
        else DebugLog("Unable to switch %s", usaptr->userid);
      }
      else {
        DebugLog("swtcls 3 userid is %s", usaptr->userid);
        swtcls(usaptr, 0, usaptr->prmcls, 3, usaptr->daystt);
      }
      DebugLog("Switching to %s", GRANT->class_name);
    }
    if (IPREC->keys[0][0] != '\0') rmvkey(usaptr->userid, IPREC->keys);
    if (IPREC->keys[1][0] != '\0') rmvkey(usaptr->userid, IPREC->keys[1]);
    if (IPREC->keys[2][0] != '\0') rmvkey(usaptr->userid, IPREC->keys[2]);
  }
  grant_check(1);
  dfaRstBlk();
  ctrllst[usrnum].flags = 0L;
  ctrllst[usrnum].bump_score = 0;
}

/* Run the host's daily cleanup callback. */
void cleanup(void)
{
  long minutes;
  int i;
  FILE *fp;  /* Open file stream */

  setmbk(ctrlmb);
  if ((fp = fopen("DIALCTRL\\CLSSTATS.TXT", "at")) != NULL) {
    clrprf();
    prfmsg(CLS100, ncdate(today()), prntim(12, now()));
    for (clsptr = clshead; clsptr != NULL; clsptr = clsptr->next) {
      if (!(clsptr->flags & HASCRD) || !(clsptr->flags & NOCRED)) {
        minutes = (24L * clsptr->seconds + dtrack / 2) / dtrack;
        minutes = (minutes / (clsptr->users > 0 ? clsptr->users : 1) + 30L) / 60L;
        prfmsg(CLS200, clsptr, l2as((clsptr->seconds + 1800L) / 3600L),
               l2as((24L * ((clsptr->seconds + 1800L) / 3600L) + dtrack / 2) / dtrack),
               clsptr->users, l2as(minutes));
      }
    }
    prfmsg(CLS300, ctrlints.signups);
    file_output(fp);
    fclose(fp);
  }
  if ((fp = fopen("DIALCTRL\\MODSTATS.TXT", "at")) != NULL) {
    clrprf();
    prfmsg(MOD100, ncdate(today()), prntim(12, now()));
    for (i = 0; i < nmods; i++) {
      prfmsg(MOD200, module[i], l2as((mdstats[i].seconds + 1800L) / 3600L), l2as(mdstats[i].creds));
    }
    prfmsg(MOD300);
    file_output(fp);
    fclose(fp);
  }
  rstmbk();
}

/* Remove the deleted user's CONTROL records. */
void udeltd(char *userid)
{
  dfaSetBlk(ctrlbt);
  if (dfaAcqEQ(NULL, spr("U_%s", userid), 0)) dfaDelete();
  if (dfaAcqEQ(NULL, spr("T_%s", userid), 0)) dfaDelete();
  dfaRstBlk();
}

/* Release CONTROL resources at host shutdown. */
void shtdwn(void)
{
  int msgnum;
  FILE *fp;  /* Open file stream */

  setmbk(ctrlmb);
  if ((fp = fopen(spr("DIALCTRL\\%s.LOG", prndat(4, today(), '-')), "at")) != NULL) {
    clrprf();
    prfmsg(SHTDWN10, ncdate(today()), prntim(12, now()));
    for (msgnum = BAUDHDR; msgnum <= BAUDHDR2; msgnum += BAUDHDR2 - BAUDHDR) {
      prfmsg(msgnum);
      file_output(fp);
      for (usrnum = 0; usrnum < nterms; usrnum++) {
        prfmsg(msgnum + 1);
        file_output(fp);
      }
      prfmsg(msgnum + 2);
      file_output(fp);
    }
    fclose(fp);
  }
  if (radiusdll != NULL) FreeLibrary(radiusdll);
}

/* Dispatch CONTROL's global commands. */
int glogbl(void)
{
  int i;
  char *userid;  /* Account identifier */

  ctrllst[usrnum].idle_secs = 0;
  ctrllst[usrnum].flags &= ~USRIDLE;
  if (ctrllst[usrnum].flags & USRPOLL) {
    if (ctrllst[usrnum].flags & USRNOINJ) usrptr->flags &= ~NOINJO;
    ctrllst[usrnum].flags &= ~USRPOLL;
    stop_polling(usrnum);
  }
  if (margc == 0 || !(DialCTRL & CTLOPEN)) return (0);
  setmbk(ctrlmb);
  if (ctrllst[usrnum].flags & USRLOG) {
    rstrin();
    if (inplen > 1 || config.options & OPTSINGLE) {
      fprintf(ctrllst[usrnum].log, "%s: %s\n", prntim(12, now()), input);
    }
    parsin();
  }
  ctrllst[usrnum].input_count += inplen + config.enter_limit;
  if (config.input_limit != 0 && ctrllst[usrnum].input_count > config.input_limit
      && !haskey(config.master_key)) {
    if (!(ctrllst[usrnum].flags & USRBUMP)) {
      switch (config.input_punish) {
      case 1:
        usaptr->flags |= SUSPEN;
        sprintf(vdatmp, "User suspended for input bombing!\nInput flood count=%d\nInput=%s",
                ctrllst[usrnum].input_count, input);
        audit(vdatmp, 2);
        break;
      case 0:
        sprintf(vdatmp, "User disconnected for input bombing!\nInput flood count=%d\nInput=%s",
                ctrllst[usrnum].input_count, input);
        audit(vdatmp, 2);
        break;
      case 2:
        lock_user(config.lockout_len, getmsg(IBOMBRSN), 1);
        sprintf(vdatmp,
                "User locked out for input bombing until %s - %s!\nInput flood count=%d\nInput=%s",
                ncdate(LOCK->expire_date), nctime(LOCK->expire_time), ctrllst[usrnum].input_count,
                input);
        audit(vdatmp, 2);
      }
    }
    byenow(IMORON);
    ctrllst[usrnum].flags |= USRBUMP;
    return (-1);
  }
  if (sameas("/p", margv[0]) && margc > 1 && !sameas(margv[1], "ok") && !sameas(margv[1], "off")
      && !sameas(margv[1], "on")) {
    if (ctrllst[usrnum].flags & USRNOPAGE) {
      prfmsg(NOPLOSR);
      outprf(usrnum);
      return (1);
    }
    if (usrptr->flags & NOINJO && config.rodent & PAGEBUSY) {
      prfmsg(NOPBUSY);
      outprf(usrnum);
      return (1);
    }
    if (config.rodent & PAGENONE && pageset != NULL && (*pageset)() == 2) {
      prfmsg(NOPOK);
      outprf(usrnum);
      return (1);
    }
    if (config.page_limit != 0 && ++ctrllst[usrnum].page_count > config.page_limit
        && !haskey(config.master_key)) {
      rstrin();
      if (strlen(input) > 100) input[99] = '\0';
      switch (config.page_punish) {
      case 3:
        ctrllst[usrnum].flags |= USRNOPAGE;
        sprintf(vdatmp, "User is /P bombing!\n/P's sent: %d\nInput=%s", ctrllst[usrnum].page_count,
                input);
        audit(vdatmp, 2);
        return (1);
      case 1:
        usaptr->flags |= SUSPEN;
        sprintf(vdatmp, "User suspended for /P bombing!\n/P's sent: %d\nInput=%s",
                ctrllst[usrnum].page_count, input);
        audit(vdatmp, 2);
        break;
      case 0:
        sprintf(vdatmp, "User disconnected for /P bombing!\n/P's sent: %d\nInput=%s",
                ctrllst[usrnum].page_count, input);
        audit(vdatmp, 2);
        break;
      case 2:
        lock_user(config.lockout_len, getmsg(PBOMBRSN), 1);
        sprintf(vdatmp, "User locked out for /P bombing until %s - %s!\n/P's sent: %d\nInput=%s",
                ncdate(LOCK->expire_date), nctime(LOCK->expire_time), ctrllst[usrnum].page_count,
                input);
        audit(vdatmp, 2);
      }
      byenow(MORON);
      return (-1);
    }
    return (0);
  }
  else {
    if (sameas(margv[0], config.class_cmd) && margc == 1 && haskey(config.class_key)) {
      dfaSetBlk(ctrlbt);
      if (dfaAcqGE(NULL, "C_", 0) && sameto("C_", ctrlbt->data)) {
        ctrllst[usrnum].position = 0L;
        begin_polling(usrnum, poll_classes);
      }
      else prfmsg(NOCLSS);
      outprf(usrnum);
      return (-1);
    }
    if (sameas(margv[0], config.line_cmd) && margc == 1 && haskey(config.line_key)) {
      dfaSetBlk(ctrlbt);
      if (dfaAcqGE(NULL, "L_", 0) && sameto("L_", ctrlbt->data)) {
        ctrllst[usrnum].position = 0L;
        begin_polling(usrnum, poll_lines);
      }
      else prfmsg(NOLINS);
      outprf(usrnum);
      return (-1);
    }
    if (sameas(margv[0], config.idle_cmd) && haskey(config.idle_key)) {
      rstrin();
      i = haskey(config.master_key) ? 93 : 90;
      prfmsg(i);
      outprf(usrnum);
      othusn = usrnum;
      clrprf();
      rstrin();
      for (usrnum = 0; usrnum < nterms; usrnum++) {
        curusr(usrnum);
        if (usrptr->usrcls > SUPIPG && (!(usrptr->flags & INVISB) || i == 93)) {
          prfmsg(i + 1);
          if (margc > 1 && !samein(margv[1], prfbuf)) clrprf();
          else outprf(othusn);
        }
      }
      curusr(othusn);
      prfmsg(i + 2);
      outprf(usrnum);
      return (-1);
    }
    if (sameas(margv[0], config.baud_cmd) && haskey(config.baud_key)) {
      ctrllst[usrnum].position = 0L;
      ctrllst[usrnum].message = BAUDHDR;
      if (margc > 1) sscanf(margv[1], "%x", &ctrllst[usrnum].target);
      else ctrllst[usrnum].target = -1;
      begin_polling(usrnum, poll_baud);
      return (-1);
    }
    if (sameas(margv[0], config.baud2_cmd) && haskey(config.baud2_key)) {
      ctrllst[usrnum].position = 0L;
      ctrllst[usrnum].message = BAUDHDR2;
      if (margc > 1) sscanf(margv[1], "%x", &ctrllst[usrnum].target);
      else ctrllst[usrnum].target = -1;
      begin_polling(usrnum, poll_baud);
      return (-1);
    }
    if (sameas(margv[0], config.time_cmd) && haskey(config.time_key)) {
      rstrin();
      input[100] = '\0';
      if (haskey(config.master_key) && margc > 1) show_time(margv[1]);
      else show_time(usaptr->userid);
      outprf(usrnum);
      return (-1);
    }
    if (sameas(margv[0], config.month_cmd) && haskey(config.month_key)) {
      rstrin();
      input[100] = '\0';
      if (margc == 1) show_month(usaptr->userid, ddmon(today()));
      else {
        for (i = 0; i < 12; i++) {
          if (sameto(margv[margc - 1], months[i])) {
            *margn[margc - 2] = '\0';
            break;
          }
        }
        if (margc == 2) userid = usaptr->userid;
        else userid = margv[1];
        if (i == 12) {
          if (haskey(config.master_key)) {
            i = ddmon(today());
            userid = margv[1];
          }
          else i = -1;
        }
        else i++;
        if (haskey(config.master_key)) show_month(userid, i);
        else show_month(usaptr->userid, i);
      }
      outprf(usrnum);
      return (-1);
    }
    if (sameas(margv[0], config.callerid_cmd) && haskey(config.callerid_key)) {
      list_callerids();
      return (-1);
    }
    if (sameas(margv[0], config.mail_cmd) && haskey(config.mail_key)) {
      rstrin();
      input[100] = '\0';
      dfaSetBlk(ctrlbt);
      userid = spr("T_%s", margc > 1 ? margv[1] : usaptr->userid);
      if (dfaAcqGE(NULL, userid, 0) && sameto(userid, ctrlbt->data)) {
        if (sameas(usaptr->userid, TIMREC->userid)) {
          prfmsg(MAILST1, insrt_comma(TIMREC->total_mail), insrt_comma(TIMREC->new_mail),
                 TIMREC->start_date != 0 ? ncdate(TIMREC->start_date) : "???");
        }
        else if (haskey(config.master_key) && margc > 1) {
          prfmsg(MAILST3, TIMREC->userid, insrt_comma(TIMREC->total_mail),
                 insrt_comma(TIMREC->new_mail),
                 TIMREC->start_date != 0 ? ncdate(TIMREC->start_date) : "???");
        }
        else prfmsg(MAILST2, TIMREC->userid, insrt_comma(TIMREC->total_mail));
      }
      else prfmsg(NOSUCHUS);
      dfaRstBlk();
      outprf(usrnum);
      return (1);
    }
    rstmbk();
  }
  return (0);
}

/* Collect connection speed statistics. */
static void poll_baud(void)
{
  int count;

  if (btuoba(usrnum) < outbsz - 512) return;
  setmbk(ctrlmb);
  count = 0;
  othusn = usrnum;
  if (ctrllst[othusn].position == 0L) {
    prfmsg(ctrllst[othusn].message);
    if (!(usrptr->flags & NOINJO)) {
      usrptr->flags |= NOINJO;
      ctrllst[usrnum].flags |= USRNOINJ;
    }
    ctrllst[usrnum].flags |= USRPOLL;
  }
  while (ctrllst[othusn].position < nterms && count < 5) {
    if (ctrllst[othusn].target == -1
        || ctrllst[othusn].target == channel[(int)ctrllst[othusn].position]) {
      usrnum = (int)ctrllst[othusn].position;
      prfmsg(ctrllst[othusn].message + 1);
      outprf(othusn);
      clrprf();
    }
    ctrllst[othusn].position++;
    count++;
  }
  curusr(othusn);
  if ((int)ctrllst[usrnum].position == nterms) end_poll(ctrllst[usrnum].message + 2);
  else outprf(usrnum);
}

/* Collect usage by account class. */
static void poll_classes(void)
{
  int locked;
  int online;

  if (btuoba(usrnum) < outbsz - 512) return;
  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  if (ctrllst[usrnum].position == 0L) {
    prfmsg(LOCKHDR);
    dfaQueryGE("C_", 0);
    dfaAbsRec(NULL, 0);
    if (!(usrptr->flags & NOINJO)) {
      usrptr->flags |= NOINJO;
      ctrllst[usrnum].flags |= USRNOINJ;
    }
    ctrllst[usrnum].flags |= USRPOLL;
  }
  else dfaGetAbs(NULL, ctrllst[usrnum].position, 0);
  if (sameto("C_", ctrlbt->data)) {
    locked = CLASS->hours[daytoday()][dthour(now())] == 'x';
    online = 0;
    for (othusn = 0; othusn < nterms; othusn++) {
      othuap = uacoff(othusn);
      if (sameas(CLASS->name, othuap->curcls)) online++;
    }
    prfmsg(LOCKLIN, CLASS->name, CLASS->locked_limit, CLASS->unlocked_limit, CLASS->full_limit,
           online, locked ? "Locked" : "Un-Locked");
    if (dfaQueryNX()) {
      ctrllst[usrnum].position = dfaAbs();
      outprf(usrnum);
      return;
    }
  }
  end_poll(LOCKFTR);
}

/* Collect usage by connection line. */
static void poll_lines(void)
{
  if (btuoba(usrnum) < outbsz - 512) return;
  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  if (ctrllst[usrnum].position == 0L) {
    prfmsg(LINEHDR);
    dfaQueryGE("L_", 0);
    dfaAbsRec(NULL, 0);
    if (!(usrptr->flags & NOINJO)) {
      usrptr->flags |= NOINJO;
      ctrllst[usrnum].flags |= USRNOINJ;
    }
    ctrllst[usrnum].flags |= USRPOLL;
  }
  else dfaGetAbs(NULL, ctrllst[usrnum].position, 0);
  if (sameto("L_", ctrlbt->data)) {
    prfmsg(LINELIN, LINE->name, ctrlints.in_use, ctrlints.lines, line_usage(ctrlbt->data));
    if (dfaQueryNX()) {
      ctrllst[usrnum].position = dfaAbs();
      outprf(usrnum);
      return;
    }
    prfmsg(LINEFTRA, ctrlints.in_use, ctrlints.lines, line_usage("*"));
  }
  end_poll(LINEFTR);
}

/* Finish the current statistics poll. */
static void end_poll(int msgnum)
{
  prfmsg(msgnum);
  stop_polling(usrnum);
  if (ctrllst[usrnum].flags & USRNOINJ) usrptr->flags &= ~NOINJO;
  ctrllst[usrnum].flags &= ~USRPOLL;
  if (usrptr->state == ctrlints.state) goback();
  outprf(usrnum);
}

/* Display the menu for the current input state. */
static void show_menu(void)
{
  prfmsg(MAIN14);
  if (DialCTRL & CTLUPD) {
    DialCTRL &= ~CTLUPD;
    prfmsg(UPDNOTE2);
  }
  prfmsg(MAINPRM1, verinfo);
}

/* Return the caller to CONTROL's main prompt. */
void goback(void)
{
  condex();
  usrptr->state = ctrlints.state;
  usrptr->substt = MAINPRM1;
  prfmsg(MAINPRM1, verinfo);
}

/* Dispatch the caller's main menu selection. */
static void main_menu(void)
{
  if (margc == 0) {
    if (usrptr->flags & INJOIP) {
      goback();
      return;
    }
    show_menu();
    return;
  }
  switch (cncchr()) {
  case 'A':
    switch (cncchr()) {
    case 'C':
      classoptions(1);
      break;
    case 'L':
      lineoptions(1);
      break;
    case 'K':
      keyoptions(1);
      break;
    case 'T':
      tcpipoptions(1);
      break;
    case 'G':
      grantoptions(1);
      break;
    case 'U':
      lockoptions(1);
      break;
    default:
      prfmsg(NOSUCH);
      goback();
    }
    cncall();
    break;
  case 'C':
    usrptr->substt = CFGFILE;
    vda->parent = 0;
    btuinj(usrnum, CYCLE);
    cncall();
    break;
  case 'D':
    switch (cncchr()) {
    case 'C':
      prfmsg(DCLSNAME);
      stzcpy(vda->key, "C_", 3);
      usrptr->substt = DCLSNAME;
      break;
    case 'L':
      prfmsg(DLINNAME);
      stzcpy(vda->key, "L_", 3);
      usrptr->substt = DLINNAME;
      break;
    case 'K':
      prfmsg(DKEYNAME);
      stzcpy(vda->key, "K_", 3);
      usrptr->substt = DKEYNAME;
      break;
    case 'T':
      prfmsg(DTCPNAME);
      stzcpy(vda->key, "I_", 3);
      usrptr->substt = DTCPNAME;
      break;
    case 'G':
      prfmsg(DGNTNAME);
      stzcpy(vda->key, "G_", 3);
      usrptr->substt = DGNTNAME;
      break;
    case 'U':
      prfmsg(DLCKNAME);
      stzcpy(vda->key, "U_", 3);
      usrptr->substt = DLCKNAME;
      break;
    default:
      stzcpy(vda->key, "DIALCTRL.DUP", 256);
      usrptr->substt = DUPFNAME;
      prfmsg(DUPFNAME, vda->key);
      return;
    }
    vda->parent = usrptr->substt;
    break;
  case 'E':
    switch (cncchr()) {
    case 'C':
      stzcpy(vda->key, "C_", 3);
      prfmsg(CLSNAME);
      usrptr->substt = CLSNAME;
      break;
    case 'L':
      stzcpy(vda->key, "L_", 3);
      prfmsg(LINNAME);
      usrptr->substt = LINNAME;
      break;
    case 'K':
      stzcpy(vda->key, "K_", 3);
      prfmsg(KEYNAME);
      usrptr->substt = KEYNAME;
      break;
    case 'T':
      stzcpy(vda->key, "I_", 3);
      prfmsg(TCPNAME);
      usrptr->substt = TCPNAME;
      break;
    case 'G':
      stzcpy(vda->key, "G_", 3);
      prfmsg(GNTNAME);
      usrptr->substt = GNTNAME;
      break;
    case 'U':
      stzcpy(vda->key, "U_", 3);
      prfmsg(LCKNAME);
      usrptr->substt = LCKNAME;
      break;
    default:
      usrptr->substt = EXPWHAT;
      prfmsg(EXPWHAT, config.dup_fields);
      return;
    }
    vda->parent = usrptr->substt;
    break;
  case 'G':
    globaloptions();
    cncall();
    break;
  case 'I':
    prfmsg(INFORM);
    goback();
    break;
  case 'K':
    killoptions();
    cncall();
    break;
  case 'L':
    switch (cncchr()) {
    case 'C':
      usrptr->substt = LCLSHDR;
      break;
    case 'L':
      usrptr->substt = LLINHDR;
      break;
    case 'K':
      usrptr->substt = LKEYHDR;
      break;
    case 'T':
      usrptr->substt = LTCPHDR;
      break;
    case 'G':
      usrptr->substt = LGNTHDR;
      break;
    case 'U':
      usrptr->substt = LLCKHDR;
      break;
    default:
      cncall();
      logoptions();
      return;
    }
    vda->key[0] = '\0';
    vda->parent = 0;
    list_records();
    break;
  case 'N':
    newoptions();
    cncall();
    break;
  case 'P':
    pseudooptions();
    cncall();
    break;
  case 'M':
    miscoptions();
    break;
  case 'R':
    if (cncchr() == 'A') radiusoptions();
    else rodentoptions();
    cncall();
    break;
  case 'S':
    switch (cncchr()) {
    case 'B':
      usrptr->substt = BUSYWCH;
      prfmsg(BUSYWCH);
      break;
    case 'A':
      usrptr->substt = NORMWCH;
      prfmsg(NORMWCH);
      break;
    case 'N':
      usrptr->substt = NANSWCH;
      prfmsg(NANSWCH);
      break;
    default:
      usrptr->substt = SCHWHAT;
      prfmsg(SCHWHAT);
    }
    break;
  case 'U':
    if (dfaQueryGE("L_", 0)) {
      dfaAbsRec(NULL, 0);
      if (sameto("L_", ctrlbt->data)) {
        start_cycle(LINHDR);
        return;
      }
    }
    prfmsg(NOLINS);
    cncall();
    goback();
    break;
  case 'V':
    switch (cncchr()) {
    case '1':
      stzcpy(vda->key, "V_CYCLE1", 32);
      break;
    case '2':
      stzcpy(vda->key, "V_CYCLE2", 32);
      break;
    case '3':
      stzcpy(vda->key, "V_CYCLE3", 32);
      break;
    case '4':
      stzcpy(vda->key, "V_CYCLE4", 32);
      break;
    case '5':
      stzcpy(vda->key, "V_CYCLE5", 32);
      break;
    default:
      if ((vda->fp = fopen(spr("DIALCTRL\\%s.LOG", prndat(4, today(), '-')), "rt")) != NULL) {
        prfmsg(VIEWLOG);
        start_cycle(VIEWLOG);
      }
      else {
        prfmsg(LOGNFND);
        goback();
      }
      cncall();
      return;
    }
    memset(ctrlbt->data, 0, RECSIZ);
    if (dfaAcqEQ(NULL, vda->key, 0)) stzcpy(vda->answers, NOTE->text, 881);
    else vda->answers[0] = '\0';
    stzcpy(vda->text, spr("Editing Variable: DIA_%s", &vda->key[2]), 51);
    (*bgnedt)(801, vda->answers, 51, vda->text, tvarfinish, 64);
    break;
  case '?':
    show_menu();
    cncall();
    break;
  default:
    prfmsg(NOSUCH);
    cncall();
    goback();
  }
}

/* Test whether the selected entry falls within the current scope. */
static int in_scope(int host)
{
  char *start;
  char *p;
  int first, last;

  p = IPREC->scope;
  while (*p != '\0') {
    for (start = p; *p != '\0' && *p != ','; p++);
    if (*p != '\0') {
      *p = '\0';
      p++;
    }
    if (strchr(start, '-') != NULL) {
      sscanf(start, "%d-%d", &first, &last);
      if (host >= first && host <= last) return (1);
    }
    else if (atoi(start) == host) return (1);
  }
  return (0);
}

/* Set up the control settings for a line. */
static void define_line(void)
{
  int first, last;
  int unum;  /* User channel number */
  char *start;
  char *p;
  char channel[10];

  prfmsg(LODLIN, LINE->name);
  p = LINE->channels;
  if (LINE->flags & RECACTIV) {
    while (*p != '\0') {
      for (start = p; *p != '\0' && *p != ','; p++);
      if (*p != '\0') {
        *p = '\0';
        p++;
      }
      if (strchr(start, '-') != NULL) sscanf(start, "%X-%X", &first, &last);
      else {
        sscanf(start, "%X", &first);
        last = first;
      }
      for (; first <= last; first++) {
        sprintf(channel, "%02X", first);
        if ((unum = usridx(first)) != -1) {
          if (ctrllst[unum].line_key[0] != '\0') {
            prfmsg(LINEDEFD, channel, &ctrllst[unum].line_key[2]);
          }
          else {
            prfmsg(LINEINST, channel, &ctrllst[unum].line_key[2]);
            stzcpy(ctrllst[unum].line_key, ctrlbt->data, 20);
            ctrllst[unum].line_rate = LINE->credit_rate;
            if (LINE->flags & LINFULL) {
              ctrlints.controlled++;
              ctrllst[unum].state |= LINECTL;
            }
            if (!(LINE->flags & LINCLASS)) ctrllst[unum].state &= ~LINECLS;
          }
        }
        else prfmsg(INVLLINE, channel);
      }
    }
  }
  else prfmsg(LININAC);
  prfmsg(ENDLIN);
}

/* Construct the name of the session log. */
char *create_filename(char *userid)
{
  char n;
  char name[9];
  FILE *fp;  /* Open file stream */
  char i;
  char line[80];

  for (i = n = 0; n < 8 && userid[i] != '\0'; i++) {
    if (isalpha(userid[i]) || isdigit(userid[i]) || userid[i] == '_') {
      name[n] = userid[i];
      n++;
    }
  }
  name[n] = '\0';
  if (rsvnam(name)) {
    if (n < 8) name[++n] = '\0';
    name[n - 1] = 'A';
  }
  while ((fp = fopen(spr("DIALCTRL\\%s.TXT", name), "rt")) != NULL) {
    if (fgets(line, 80, fp) != NULL && !sameto(spr("%s:", usaptr->userid), line)) {
      if (n < 8) name[++n] = '\0';
      name[n - 1] = 'A';
      fclose(fp);
    }
    else {
      fclose(fp);
      break;
    }
  }
  return (spr("DIALCTRL\\%s.TXT", name));
}

/* Count records matching the current selection. */
static int count_matches(char *text, char *words)
{
  int i;
  int matches;
  int more;
  char *word;
  char *next;

  if (*words == '\0' || *text == '\0') return (0);
  stzcpy(input, text, 256);
  parsin();
  matches = 0;
  next = words;
  while (*next != '\0') {
    word = next;
    for (; *next != '\0' && *next != ' '; next++);
    more = *next == ' ' ? 1 : 0;
    *next = '\0';
    for (i = 0; i < margc; i++)
      if ((strlen(margv[i]) > 1 || isdigit(*margv[i])) && sameas(margv[i], word)) matches++;
    if (more != 0) *next = ' ';
    for (; *next == ' '; next++);
  }
  return (matches);
}

/* Read the selected account for inspection. */
static int load_account(void)
{
  char ansi;
  char *p;
  int start;
  int fix;

  start = 1;
  rstrin();
  depad(input);
  inplen = strlen(input);
  fix = one_case(input);
  for (p = input; *p != '\0'; p++)
    if (fix != 0)
      if (*p == ' ') start = 1;
      else if (start != 0) {
        *p = toupper(*p);
        start = 0;
      }
      else *p = tolower(*p);
  while (++p - input < UIDSIZ) *p = '\0';
  ansi = usaptr->ansifl;
  dfaSetBlk(accbb);
  if (dfaAcqEQ(usaptr, input, 0) && !(usaptr->flags & DELTAG)) {
    if ((usrptr->cltptr = fndcls(usaptr->curcls)) == NULL) {
      delacct(usaptr->userid);
    }
    else {
      loadkeys(usaptr->curcls);
      btutsw(usrnum, usaptr->scnwid);
      if (usaptr->scnbrk == 0) usaptr->scnbrk = 24;
      if (!(usaptr->ansifl & 2)) {
        accacct(usaptr, -1);
        usaptr->ansifl = ansi;
        accacct(usaptr, 1);
      }
      stansi();
      rstrxf();
      dfaRstBlk();
      return (1);
    }
  }
  memset(usaptr, 0, sizeof(struct usracc));
  usaptr->ansifl = ansi;
  dfaRstBlk();
  return (0);
}

/* Display records matching the current selection. */
static void list_records(void)
{
  cncall();
  switch (usrptr->substt) {
  case TCPNAME:
  case DTCPNAME:
  case LTCPHDR:
    stzcpy(vda->key, "I_", 3);
    usrptr->substt = LTCPHDR;
    break;
  case KEYNAME:
  case DKEYNAME:
  case LKEYHDR:
    stzcpy(vda->key, "K_", 3);
    usrptr->substt = LKEYHDR;
    break;
  case CLSNAME:
  case DCLSNAME:
  case LCLSHDR:
    stzcpy(vda->key, "C_", 3);
    usrptr->substt = LCLSHDR;
    break;
  case GNTNAME:
  case DGNTNAME:
  case LGNTHDR:
    stzcpy(vda->key, "G_", 3);
    usrptr->substt = LGNTHDR;
    break;
  case LCKNAME:
  case DLCKNAME:
  case LLCKHDR:
    stzcpy(vda->key, "U_", 3);
    usrptr->substt = LLCKHDR;
    break;
  case LINNAME:
  case DLINNAME:
  case LLINHDR:
    stzcpy(vda->key, "L_", 3);
    usrptr->substt = LLINHDR;
  }
  if (dfaQueryGE(vda->key, 0)) {
    dfaAbsRec(NULL, 0);
    if (sameto(vda->key, ctrlbt->data)) {
      start_cycle(usrptr->substt);
      return;
    }
  }
  prfmsg(usrptr->substt - 1);
  if (vda->parent == 0) goback();
  else {
    usrptr->substt = vda->parent;
    prfmsg(usrptr->substt);
  }
}

/* Register CONTROL's key handlers with the host. */
void regpks(void)
{
  if (!(DialCTRL & KEYSEX)) register_pseudok(config.sex_key, (pseudoKeyFunc)sex_key);
  if (!(DialCTRL & KEYANSI)) register_pseudok(config.ansi_key, (pseudoKeyFunc)ansi_key);
  if (!(DialCTRL & KEYAGE)) register_pseudok(config.age_key, (pseudoKeyFunc)number_key);
  if (!(DialCTRL & KEYIP)) register_pseudok(config.ip_key, (pseudoKeyFunc)ip_key);
  if (!(DialCTRL & KEYNOT)) register_pseudok(config.not_key, (pseudoKeyFunc)not_key);
  if (!(DialCTRL & KEYTCREDS)) register_pseudok(config.tcreds_key, (pseudoKeyFunc)number_key);
  if (!(DialCTRL & KEYPCREDS)) register_pseudok(config.pcreds_key, (pseudoKeyFunc)number_key);
  if (!(DialCTRL & KEYFCREDS)) register_pseudok(config.fcreds_key, (pseudoKeyFunc)number_key);
  if (!(DialCTRL & KEYANTI)) register_pseudok(config.anti_key, (pseudoKeyFunc)anti_key);
  DialCTRL |= KEYALL;
}

/* Match the account's sex field against the requested value. */
static int sex_key(int unum, const char *lock)
{
  if (usroff(unum)->flags & MASTER) return (1);
  if (samend(lock, "=MALE")) return (uacoff(unum)->sex == 'M');
  if (samend(lock, "=FEMALE")) return (uacoff(unum)->sex == 'F');
  return (0);
}

/* Grant access when the account lacks the named key. */
static int not_key(int unum, const char *lock)
{
  char *key;  /* Access key being checked */

  if (usroff(unum)->flags & MASTER) return (1);
  key = &lock[strlen(config.not_key)];
  return (*key != '\0' && *key != '_' ? !uidkey(uacoff(unum)->userid, key) : 0);
}

/* Match the account's ANSI preference against the lock. */
static int ansi_key(int unum, const char *lock)
{
  return (usroff(unum)->flags & MASTER
              ? 1
              : (samend(lock, "=ON") ? ansion(unum) : (samend(lock, "=OFF") ? !ansion(unum) : 0)));
}

/* Test the caller's IP address against the configured lock. */
static int ip_key(int unum, const char *lock)
{
  char *test;
  int match;  /* Text comparison result */
  int save_usrnum;  /* Channel to restore after switching users */

  match = 0;
  save_usrnum = usrnum;
  if (usroff(unum)->flags & MASTER) return (1);
  test = &lock[strlen(config.ip_key)];
  usrnum = unum;
  switch (*test) {
  case '=':
    match = sameas(&test[1], tvar_ipaddr());
    break;
  case '<':
    if (test[1] == '>') match = !sameas(&test[2], tvar_ipaddr());
  }
  usrnum = save_usrnum;
  return (match);
}

/* Compare age or credit totals with a numeric lock. */
static int number_key(int unum, const char *lock)
{
  char *test;
  long number;
  long low, high;

  if (usroff(unum)->flags & MASTER) return (1);
  if (sameto(config.age_key, lock)) {
    test = lock + strlen(config.age_key);
    number = uacoff(unum)->age;
  }
  else if (sameto(config.tcreds_key, lock)) {
    test = lock + strlen(config.tcreds_key);
    number = uacoff(unum)->totcreds;
  }
  else if (sameto(config.pcreds_key, lock)) {
    test = lock + strlen(config.pcreds_key);
    number = uacoff(unum)->totpaid;
  }
  else if (sameto(config.fcreds_key, lock)) {
    test = lock + strlen(config.fcreds_key);
    number = uacoff(unum)->totcreds - uacoff(unum)->totpaid;
  }
  else return (0);
  switch (*test) {
  case '=':
    return (atol(test + 1) == number);
  case '>':
    if (test[1] == '=') return (atol(test + 2) <= number);
    return (atol(test + 1) < number);
  case '<':
    if (test[1] == '=') return (atol(test + 2) >= number);
    if (test[1] == '>') return (atol(test + 2) != number);
    return (atol(test + 1) > number);
  }
  if (sscanf(test, "%ld_%ld", &low, &high) == 2 && number >= low && number <= high) {
    return (1);
  }
  return (0);
}

/* Require the named key and reject its ANTI counterpart. */
static int anti_key(int unum, const char *lock)
{
  char *key;  /* Access key being checked */

  if (usroff(unum)->flags & MASTER) return (1);
  key = &lock[strlen(config.anti_key)];
  return (uidkey(uacoff(unum)->userid, key) && !uidkey(uacoff(unum)->userid, spr("ANTI%s", key)));
}

/* Write a CONTROL event to the audit log. */
static void audit(char *text, int style)
{
  FILE *fp;  /* Open file stream */

  if ((fp = fopen(spr("DIALCTRL\\%s.LOG", prndat(4, today(), '-')), "at")) == NULL)
    shocst("Error opening log file!", "(ERROR: Can't open log file for updating!)");
  else if (usrptr->usrcls != VACANT) {
    fprintf(fp,
            "-------------------------------------------------------------------------------\n");
    fprintf(fp, "%s - %s\n", ncdate(today()), prntim(12, now()));
    fprintf(fp, "  User-ID: %s\n", usaptr);
    fprintf(fp, "    Class: %s\n", usaptr->curcls);
    if (style & 2) fprintf(fp, "   Module: %s\n", module[usrptr->state]);
    if (DialCTRL & CTLRADIUS) fprintf(fp, "  Channel: RADIUS Authentication\n");
    else fprintf(fp, "  Channel: %02X (%u bps)\n", channel[usrnum], usrptr->baud);
    if (!(DialCTRL & CTLRADIUS) && ctrllst[usrnum].flags & USRTCPIP) {
      fprintf(fp, "       IP: %s\n", tvar_ipaddr());
      if (ctrllst[usrnum].flags & USRKNOWN) fprintf(fp, "From host: %s\n", tvar_fromhost());
    }
    if (style & 1) {
      fprintf(fp, "     Name: %-29s  Born: %-10s  Sex: %c\n", usaptr->usrnam, usaptr->birthd,
              usaptr->sex == '\0' ? ' ' : usaptr->sex);
      fprintf(fp, "    Phone: %s\n", usaptr->usrpho);
      fprintf(fp, "  Address: %s\n", usaptr->usrad1);
      fprintf(fp, "           %s\n", usaptr->usrad2);
      fprintf(fp, "           %s\n", usaptr->usrad3);
      fprintf(fp, "           %s\n", usaptr->usrad4);
    }
    fprintf(fp, "  %s\n", text);
    fprintf(fp, "\n");
    fclose(fp);
  }
}

/* Apply a lock to the selected account. */
static void lock_user(SHORT minutes, char *reason, char show)
{
  USHORT hour;
  USHORT minute;
  USHORT day;  /* Time reference from cofdat */

  dfaSetBlk(ctrlbt);
  memset(ctrlbt->data, 0, RECSIZ);
  stzcpy(ctrlbt->data, spr("U_%s", usaptr->userid), 32);
  day = cofdat(today());
  hour = dthour(now());
  minute = dtmin(now()) + minutes;
  if (minute >= 60) {
    minute -= 60;
    if (hour < 23) hour++;
    else {
      hour = 0;
      day++;
    }
  }
  if (minutes != 0) LOCK->flags |= LCKEXP;
  if (show & 1) LOCK->flags |= LCKSHOW;
  LOCK->expire_date = datofc(day);
  LOCK->expire_time = dctime(spr("%02d:%02d:00", hour, minute));
  stzcpy(LOCK->reason, reason, 801);
  LOCK->create_date = today();
  LOCK->create_time = now();
  LOCK->change_date = today();
  LOCK->change_time = now();
  if (dfaAcqEQ(vdatmp, ctrlbt->data, 0)) dfaUpdateDup(NULL);
  else dfaInsertDup(NULL);
  dfaRstBlk();
}

/* Find the IP control record for this address. */
int get_ipcontrol(int *host)
{
  int octet1;
  int octet2;
  int octet3;
  int octet4;
  int found;
  char address[20];  /* Address used for matching */

  found = 0;
  stzcpy(address, tvar_ipaddr(), 20);
  if (sscanf(address, "%d.%d.%d.%d", &octet1, &octet2, &octet3, &octet4) == 4) {
    *host = atol(&strrchr(address, '.')[1]);
    if (dfaAcqEQ(NULL, spr("I_%s", address), 0)) found = 1;
    else if (dfaAcqEQ(NULL, spr("I_%d.%d.%d.*", octet1, octet2, octet3), 0)) found = 1;
    else if (dfaAcqEQ(NULL, spr("I_%d.%d.*.*", octet1, octet2), 0)) found = 1;
    else if (dfaAcqEQ(NULL, spr("I_%d.*.*.*", octet1), 0)) found = 1;
    else if (dfaAcqEQ(NULL, "I_*.*.*.*", 0)) found = 1;
  }
  return (found);
}

/* Return the name of the rule covering an IP address. */
char *get_matching_ipcontrol(char *address) // name of the IP record that covers an address
{
  int octet1, octet2, octet3, octet4;

  if (sscanf(address, "%d.%d.%d.%d", &octet1, &octet2, &octet3, &octet4) == 4) {
    if (dfaAcqEQ(NULL, spr("I_%s", address), 0)) strcpy(g_buffer1, spr("%s", address));
    else if (dfaAcqEQ(NULL, spr("I_%d.%d.%d.*", octet1, octet2, octet3), 0))
      strcpy(g_buffer1, spr("%d.%d.%d.*", octet1, octet2, octet3));
    else if (dfaAcqEQ(NULL, spr("I_%d.%d.*.*", octet1, octet2), 0))
      strcpy(g_buffer1, spr("%d.%d.*.*", octet1, octet2));
    else if (dfaAcqEQ(NULL, spr("I_%d.*.*.*", octet1), 0)) strcpy(g_buffer1, spr("%d.*.*.*", octet1));
    else if (dfaAcqEQ(NULL, "I_*.*.*.*", 0)) strcpy(g_buffer1, "*.*.*.*");
    else strcpy(g_buffer1, "ERROR");
  }
  else strcpy(g_buffer1, "ERROR");
  return (g_buffer1);
}

/* Display the configured advertisement to the caller. */
static int show_ad(void)
{
  static int adnum = 1;
  FILE *fp;  /* Open file stream */

  cncall();
  if (config.ad_file[0] != '\0' && (vda->fp = fopen(spr(config.ad_file, adnum), "rt")) != NULL) {
    prfmsg(VIEWAD);
    start_cycle(VIEWAD);
    adnum++;
    if ((fp = fopen(spr(config.ad_file, adnum), "rt")) != NULL) fclose(fp);
    else adnum = 1;
    return (1);
  }
  adnum = 1;
  return (0);
}

/* Send file contents to the current caller. */
static void file_output(FILE *fp)
{
  char *p;

  for (p = prfbuf; *p != '\0'; p++)
    if (*p == '\r') *p = '\n';
  fprintf(fp, stpans(prfbuf));
  clrprf();
}

/* Display the selected account's connection time totals. */
static void show_time(char *userid)
{
  int i;
  int month;
  char *key;  /* Account time record key */
  long minutes;
  long total;

  minutes = 0L;
  total = 0L;
  dfaSetBlk(ctrlbt);
  if (dfaAcqGE(NULL, key = spr("T_%s", userid), 0) && sameto(key, ctrlbt->data)) {
    prfmsg(TIMEHDR, TIMREC->userid);
    if (!onsys(TIMREC->userid)) othusn = -1;
    month = 1;
    for (i = 0; i <= 365; i++) {
      if (ctrlints.yearday == i && othusn != -1) minutes += (othuap->timtdy + 30L) / 60L;
      else minutes += TIMREC->minutes[i];
      if (daymons[month] - 1 == i) {
        prfmsg(TIMELIN, months[month - 1], insrt_comma(minutes));
        month++;
        total += minutes;
        minutes = 0L;
      }
    }
    prfmsg(TIMEFTR, insrt_comma(total));
  }
  else prfmsg(NOSUCHUS);
  dfaRstBlk();
}

/* Display one month of daily connection time for the account. */
static void show_month(char *userid, int month)
{
  int i;
  int weekday;
  char *key;  /* Account time record key */
  long total;
  int first;

  total = 0L;
  if (month < 0) prfmsg(NOSCHMON);
  else {
    dfaSetBlk(ctrlbt);
    if (dfaAcqGE(NULL, key = spr("T_%s", userid), 0) && sameto(key, ctrlbt->data)) {
      first = (daytoday()
               - (cofdat(today()) - cofdat(dcdate(spr("%d/01/%d", month, ddyear(today()))))) % 7)
              % 7;
      if (first < 0) first += 7;
      prfmsg(MONHDR, TIMREC->userid, months[month - 1],
             spr("%d", ddmon(today()) >= month ? ddyear(today()) : ddyear(today()) - 1));
      prfmsg(MONLIN10);
      for (weekday = 0; weekday < first; weekday++) prfmsg(MONLIN20, "", "");
      if (!onsys(TIMREC->userid)) othusn = -1;
      for (i = daymons[month - 1]; i < daymons[month]; i++) {
        if (weekday == 7) {
          weekday = 0;
          prfmsg(MONLIN30);
          prfmsg(MONLIN50);
          prfmsg(MONLIN10);
        }
        weekday++;
        if (ctrlints.yearday == i && othusn != -1) {
          total += (othuap->timtdy + 30L) / 60L;
          prfmsg(MONLIN20, spr("%d", i - daymons[month - 1] + 1),
                 insrt_comma((othuap->timtdy + 30UL) / 60));
        }
        else {
          prfmsg(MONLIN20, spr("%d", i - daymons[month - 1] + 1),
                 insrt_comma((long)TIMREC->minutes[i]));
          total += TIMREC->minutes[i];
        }
      }
      for (; weekday < 7; weekday++) prfmsg(MONLIN20, "", "");
      prfmsg(MONFTR, insrt_comma(total));
    }
    else prfmsg(NOSUCHUS);
    dfaRstBlk();
  }
}

/* Insert thousands separators in the displayed number. */
char *insrt_comma(long number)
{
  char n;
  char *p;
  char text[18];

  n = 15;
  stzcpy(text, ul2as(number), 17);
  for (p = text + strlen(text) - 1; p != text; p--) {
    text[n--] = *p;
    if (n % 4 == 0) text[n--] = ',';
  }
  text[n] = *p;
  return (spr("%s", &text[n]));
}

/* Load or initialize the time record keyed by user ID. */
static void get_times(char *userid, int newuser)
{
  char *key;  /* Account time record key */

  key = spr("T_%s", userid);
  if (!dfaQueryEQ(key, 0)) {
    memset(ctrlbt->data, 0, sizeof(struct time_rec));
    stzcpy(ctrlbt->data, key, 32);
    TIMREC->start_date = today();
    if (newuser != 0 && config.newuser & NEWRULES) TIMREC->flags |= TIMRULES;
    dfaInsertDup(NULL);
  }
  if (dfaAcqEQ(NULL, key, 0)) {
    if (TIMREC->start_date == 0) TIMREC->start_date = today();
    if (TIMREC->flags & TIMRULES) ctrllst[usrnum].flags |= USRRULES;
  }
}

/* Test whether all letters in the text have the same case. */
static int one_case(char *text)
{
  char *p;

  for (p = text; *p != '\0'; p++) {
    if (isalpha(*p) && !islower(*p)) break;
  }
  if (*p == '\0') return (1);
  for (p = text; *p != '\0'; p++) {
    if (isalpha(*p) && !isupper(*p)) break;
  }
  if (*p == '\0') return (1);
  return (0);
}

/* Check whether the named account has an active session. */
static int is_online(char *userid)
{
  SHORT i;

  if (*userid != '\0' && strlen(userid) < 40)
    for (i = 0; i < nterms; i++)
      if (i != usrnum
          && (sameas(userid, uacoff(i)->userid)
              || grtype[grpnum[usrnum]] < 4 && uacoff(i)->userid[1] == 'P'
                     && samend(uacoff(i)->userid, spr(":%s)", userid)))) {
        ctrllst[usrnum].target = i;
        return (1);
      }
  return (0);
}

/* Count matching lines and return the percentage occupied. */
static SHORT line_usage(char *line_key)
{
  int i;

  ctrlints.lines = 0;
  ctrlints.in_use = 0;
  for (i = 0; i < nterms; i++)
    if (sameas(ctrllst[i].line_key, line_key) || sameas(line_key, "*")) {
      ctrlints.lines++;
      if (usroff(i)->usrcls >= 2) ctrlints.in_use++;
    }
  return (ctrlints.lines != 0 ? ctrlints.in_use * 100 / ctrlints.lines : 0);
}

/* Check the user's access to the requested key. */
static int user_has_key(char *userid, char *lock)
{
  int found;
  char keyring[18];

  if (*lock == '\0') return (1);
  found = getlst(userid, NULL) && findkey(lock, &kysbuf[30], 0);
  if (found == 0) {
    dfaSetBlk(accbb);
    if (dfaAcqEQ(&acctmp, userid, 0)) {
      memset(keyring, 0, 17);
      keyring[0] = '&';
      strncat(keyring, acctmp.curcls, 15);
      found = getlst(keyring, NULL) && findkey(lock, &kysbuf[30], 0);
    }
    dfaRstBlk();
  }
  return (found);
}

/* Reset CONTROL's state for the channel. */
void ctrl_reset(void) // a channel is reset
{
  if (uacoff(usrnum)->userid[0] == '(' && strchr(uacoff(usrnum)->userid, ':') != NULL) {
    uhngup();
    DebugLog("PPP Killing off %s", usaptr->userid);
  }
  (*oldrst)();
}

/* Expand a two-digit year and return a caller-owned date string. */
char *long_date(char *date) // MM/DD/YY as MM/DD/YYYY, in memory the caller has to free
{
  char *text;
  char year[5];

  text = alczer(20);
  strncpy(text, date, 6);
  year[0] = date[6];
  year[1] = date[7];
  year[2] = '\0';
  if (atol(year) < 80) {
    strcat(text, "20");
    strcat(text, year);
  }
  else {
    strcat(text, "19");
    strcat(text, year);
  }
  return (text);
}
