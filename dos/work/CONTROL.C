/****************************************************************************/
/*     File: CONTROL.C                                                      */
/*  Purpose: DialSoft CONTROL - module entry points, logon control and menus*/
/****************************************************************************/

#include "CONTROL.H"

#ifdef GCWINNT
char verinfo[] = "CONTROL 1.7";  /* Module version shown to the host */
#else
char verinfo[] = "CONTROL 2.0";  /* Module version shown to the host */
#endif
void (*old_stsrou)(void) = NULL;  /* Previous host handler for stsrou */
int month_days[13] = {0, 30, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365};  /* Cumulative days before each month */
char *month_names[12] = {"January", "February", "March",     "April",   "May",      "June",  /* Month labels for date output */
                         "July",    "August",   "September", "October", "November", "December"};
char *newuser_punish_names[3] = {"Hangup", "Suspend", "Delete"};  /* Actions available for signup violations */
char *rodent_punish_names[4] = {"Hangup", "Suspend", "LockOut", "NoMore/P's"};  /* Actions available for abuse violations */
char *priority_names[5] = {"None", "Low", "Medium", "High", "Top"};  /* Display labels indexed by priority */
char *group_names[7] = {"*Empty*", "Modem", "Locked Modem",   "Serial",  /* Display labels indexed by line group */
                        "X.25",    "LAN",   "TCP/IP or Other"};
char *bump_type_names[2] = {"Time/Call", "Time/Day"};  /* Time limits available in the editor */
char *ip_field_names[6] = {"None",       "Company", "StreetAddress",  /* Account fields available for IP storage */
                           "City/State", "Country", "PhoneNumber"};

struct module block = {"",         user_logon,  user_input, status_input, NULL,  /* Callbacks registered with the host */
#ifdef GCWINNT
                       user_logon, user_hangup, midnight,   delete_user,  shut_down};
#else
                       user_logon, user_hangup, midnight,   delete_user,  shutdown};
#endif

#ifdef GCWINNT
DFAFILE *ctlbt;  /* DFA handle for CONTROL records */
HMCVFILE ctlmb;  /* CONTROL message catalog */
#else
struct btvblk *ctlbt;  /* Btrieve handle for CONTROL records */
FILE *ctlmb;  /* CONTROL message catalog */
#endif
char tcpip_var[20];  /* Text variable for the TCP/IP address */
struct ctl_status ctl;  /* Shared CONTROL runtime state */
long ctl_flags;  /* Active CONTROL options */
struct config_rec config;  /* Module configuration in memory */
struct ctl_user *ctlusr;  /* Session state indexed by channel */
#ifdef GCWINNT
GBOOL (*old_vallon)(void);  /* Previous host handler for vallon */
#else
int (*old_vallon)(void);  /* Previous host handler for vallon */
#endif
int (*old_chkacc)(void);  /* Previous host handler for chkacc */
void (*old_hdlcon)(void);  /* Previous host handler for hdlcon */
void (*old_emlsdrou)(void);  /* Previous host handler for emlsdrou */
int (*old_chkuid)(char *userid);  /* Previous host handler for chkuid */
int (*old_chkpsw)(char *password);  /* Previous host handler for chkpsw */
void (*old_decusr)(void);  /* Previous host handler for decusr */
void (*old_newmsghook)(char *work, struct message *msg, char *text);  /* Previous host handler for newmsghook */

#ifdef GCWINNT
/* Return the file stem without the path or extension. */
char *fnroot(char *filename) // the name of a file without its folder and extension
{
  static char root[128];  /* File stem returned to the caller */

  return (fileparts(GCPART_FILE, filename, root, sizeof(root)));
}

#endif
/* Check the supplied module code against the host installation. */
int check_code(char *code)
{
  char expected[8];  /* Comparison buffer for the supplied code */

#ifdef GCWINNT
  expected[0] = bturno[5] + bturno[0] + 220;
  expected[1] = bturno[2] + bturno[2] + 219;
  expected[2] = bturno[5] + bturno[4] + 218;
  expected[3] = bturno[1] + bturno[5] + 221;
#else
  expected[0] = bturno[5] + bturno[0] + 225;
  expected[1] = bturno[2] + bturno[2] + 224;
  expected[2] = bturno[5] + bturno[4] + 224;
  expected[3] = bturno[1] + bturno[5] + 225;
#endif
  expected[4] = bturno[7] + bturno[0] + 222;
#ifdef GCWINNT
  expected[5] = bturno[6] + expected[2] + 224;
  expected[6] = bturno[1] + expected[5] + 224;
#else
  expected[5] = bturno[6] + expected[2] + 223;
  expected[6] = bturno[1] + expected[5] + 222;
#endif
  expected[7] = 0;
  return (sameas(expected, code));
}

/* Register CONTROL and install its connection and accounting hooks. */
void EXPORT init__dialctrl(void)
{
  FILE *fp;  /* Open file stream */
  int first;

  if ((fp = fopen("DIALCTRL.RST", "rt")) != NULL) {
    fclose(fp);
    unlink("DIALCTRL.RST");
    first = 1;
  }
  else first = 0;
  stzcpy(block.descrp, gmdnam("DIALCTRL.MDF"), 25);
  ctl.state = register_module(&block);
  ctlmb = opnmsg("DIALCTRL.MCV");
#ifdef GCWINNT
  ctlbt = dfaOpen("DIALCTRL.DAT", RECSIZ, NULL);
  dclvda(sizeof(struct ctl_vda));
#else
  ctlbt = opnbtv("DIALCTRL.DAT", DATSIZ);
  dclvda(4700);
#endif
  dclvda(fsdroom(CNF17, main_spec, 0));
  dclvda(fsdroom(CNF21, newuser_spec, 0));
  dclvda(fsdroom(CNF32, line_spec, 0));
  dclvda(fsdroom(CNF43, rodent_spec, 0));
  dclvda(fsdroom(CNF50, class_spec, 0));
  dclvda(fsdroom(CNF61, ip_spec, 0));
  dclvda(fsdroom(CNF72, key_spec, 0));
  dclvda(fsdroom(CNF80, words_spec, 0));
  dclvda(fsdroom(CNF90, spy_spec, 0));
  dclvda(fsdroom(CNFA0, grant_spec, 0));
  dclvda(fsdroom(CNFB2, lock_spec, 0));
  dclvda(fsdroom(CNFC4, pseudo_spec, 0));
  dclvda(fsdroom(CNFD4, commands_spec, 0));
  dclvda(fsdroom(CNFE0, guest_spec, 0));
  ctlusr = alczer(nterms * sizeof(struct ctl_user));
  ctl_flags |= CTLOPEN;
  usrnum = -1;
#ifdef GCWINNT
  dfaSetBlk(genbb);
  memset(&config, 0, sizeof(config));
#else
  setbtv(genbb);
  setmem(&config, sizeof(config), 0);
#endif
  stzcpy(config.userid, "Sysop", 30);
  stzcpy(config.module_name, "DIALCTRL", 25);
#ifdef GCWINNT
  if (dfaAcqEQ(&config, &config, 0)) {
#else
  if (acqbtv(&config, &config, 0)) {
#endif
    if (check_code(config.actcod)) shocst("CONTROL: Registered!", verinfo);
    else {
      ctl_flags |= CTLDEMO;
      if (today() > config.demo_last) {
        config.demo_last = today();
        config.demo_days++;
#ifdef GCWINNT
        dfaUpdateV(&config, sizeof(config));
#else
        upvbtv(&config, sizeof(config));
#endif
      }
      if (cofdat(today()) - cofdat(config.demo_start) > 14 || config.demo_days > 14
          || today() < config.demo_start || today() < config.demo_last) {
        ctl_flags &= ~CTLOPEN;
        shocst("CONTROL: DEMO EXPIRED!", "DialSoft - (201) 586-1550");
      }
      else shocst("CONTROL: 14 Day demo!", "DialSoft - (201) 586-1550");
    }
  }
  else {
    ctl_flags |= CTLDEMO;
    shocst("CONTROL: 14 Day demo!", "DialSoft - (201) 586-1550");
    config.demo_start = config.demo_last = today();
    config.demo_days = 1;
    first = 1;
#ifdef GCWINNT
    dfaInsertV(&config, sizeof(config));
#else
    invbtv(&config, sizeof(config));
#endif
  }
  if (first) {
#ifdef GCWINNT
    dfaAcqEQ(&config, &config, 0);
#else
    acqbtv(&config, &config, 0);
#endif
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
    strcpy(config.ad_file, "ADVERTIS.%d");
#ifdef GCWINNT
    dfaUpdateV(&config, sizeof(config));
#endif
  }
  else {
#ifdef GCWINNT
    dfaAcqEQ(&config, &config, 0);
#else
    acqbtv(&config, &config, 0);
#endif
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
#ifdef GCWINNT
    dfaUpdateV(&config, sizeof(config));
#endif
  }
#ifdef GCWINNT
  dfaRstBlk();
#else
  upvbtv(&config, sizeof(config));
  rstbtv();
#endif
  mkdir("DIALCTRL");
  register_textvar("DIA_CREDITRATE", tvar_creditrate);
  register_textvar("DIA_KILL", tvar_kill);
  register_textvar("DIA_IPADDRESS", tvar_ipaddress);
  register_textvar("DIA_IDLE", tvar_idle);
  register_textvar("DIA_PRIORITY", tvar_priority);
  register_textvar("DIA_FULL", tvar_full);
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
  register_textvar("DIA_CYCLE1", tvar_cycle1);
  register_textvar("DIA_CYCLE2", tvar_cycle2);
  register_textvar("DIA_CYCLE3", tvar_cycle3);
  register_textvar("DIA_CYCLE4", tvar_cycle4);
  register_textvar("DIA_CYCLE5", tvar_cycle5);
  register_textvar("DIA_NEWMAILS", tvar_newmails);
  register_textvar("DIA_TOTALMAILS", tvar_totalmails);
  old_hdlcon = hdlcon;
  hdlcon = new_connect;
  old_chkacc = chkacc;
  chkacc = check_account;
  old_vallon = vallon;
  vallon = validate_logon;
  old_newmsghook = newmsghook;
  newmsghook = new_message;
  hook_disconnect(user_hangup);
  old_chkuid = chkuid;
  chkuid = check_userid;
  old_chkpsw = chkpsw;
  chkpsw = check_password;
  old_decusr = decusr;
  decusr = charge_user;
  ctl.rejected = 0;
  ctl.turned_away = 0;
  for (othusn = 0; othusn < nterms; othusn++) ctlusr[othusn].state = 2;
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  ctl.controlled = 0;
#ifdef GCWINNT
  if (dfaAcqGE(NULL, "L_", 0) && sameto("L_", ctlbt->data)) {
#else
  if (agebtv(NULL, "L_", 0) && sameto("L_", ctlbt->data)) {
#endif
    do {
      define_line();
      clrprf();
#ifdef GCWINNT
    } while (dfaAcqNX(NULL) && sameto("L_", ctlbt->data));
#else
    } while (aqnbtv(NULL) && sameto("L_", ctlbt->data));
#endif
  }
  ctl.yearday = ddday(today()) - 1;
  ctl.yearday += month_days[ddmon(today()) - 1];
  register_keys();
}

/* Enter the requested input state while suppressing interruptions. */
void start_cycle(int substt)
{
  if (!(usrptr->flags & NOINJO)) {
    usrptr->flags |= NOINJO;
    ctlusr[usrnum].flags |= USRNOINJ;
  }
  vda->position = 0L;
  usrptr->substt = substt;
  btuinj(usrnum, CYCLE);
}

/* Restore the interruption settings saved on entry to the menu. */
void end_cycle(void)
{
  if (ctlusr[usrnum].flags & USRNOINJ) usrptr->flags &= ~NOINJO;
#ifdef GCWINNT
  if (usrptr->usrcls == ACTUSR) main_prompt();
#else
  if (usrptr->class == ACTUSR) main_prompt();
#endif
  else {
    usrptr->substt = DONEAD;
    btuinj(usrnum, 3);
  }
}

/* Route host status events to the active CONTROL session. */
void status_input(void)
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

  if (usrptr->state == ctl.state) {
    setmbk(ctlmb);
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
#else
    setbtv(ctlbt);
#endif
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
#ifdef GCWINNT
        dfaQueryGE("L_", 0);
        dfaAbsRec(NULL, 0);
#else
        qgebtv("L_", 0);
        gcrbtv(NULL, 0);
#endif
        prfmsg(LINHDR);
        ctl.controlled = 0;
        for (found = 0; found < nterms; found++) {
          ctlusr[found].line_key[0] = '\0';
          ctlusr[found].state = 2;
          ctlusr[found].line_rate = 0;
        }
      }
#ifdef GCWINNT
      else dfaGetAbs(NULL, vda->position, 0);
#else
      else gabbtv(NULL, vda->position, 0);
#endif
      if ((found = sameto("L_", ctlbt->data)) > 0) define_line();
#ifdef GCWINNT
      if (found && dfaQueryNX()) {
        vda->position = dfaAbs();
#else
      if (found && qnxbtv()) {
        vda->position = absbtv();
#endif
        btuinj(usrnum, CYCLE);
      }
      else {
        prfmsg(LINFTR);
        end_cycle();
      }
      break;
    case DUPHDR:
#ifdef GCWINNT
      dfaSetBlk(accbb);
#else
      setbtv(accbb);
#endif
      if (vda->position == 0L) {
#ifdef GCWINNT
        dfaQueryGT(&vda->acct, 0);
        vda->position = dfaAbs();
#else
        qgtbtv(&vda->acct, 0);
        vda->position = absbtv();
#endif
        prfmsg(DUPLIN, &vda->acct);
        if ((p = strrchr(vda->acct.usrad2, ' ')) != NULL) {
          p++;
          if (*p != '\0') {
            if (isdigit(*p)) {
#ifdef GCWINNT
              p++;
              while (isdigit(*p)) p++;
#else
              while (isdigit(*++p));
#endif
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
#ifdef GCWINNT
        dfaGetAbs(NULL, vda->position, 0);
#else
        gabbtv(NULL, vda->position, 0);
#endif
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
#ifdef GCWINNT
        if (dfaQueryNX()) vda->position = dfaAbs();
#else
        if (qnxbtv()) vda->position = absbtv();
#endif
        else count = 10;
      } while (count < 5);
      if (count == 5) btuinj(usrnum, CYCLE);
      else {
#ifdef GCWINNT
        dfaQueryGT(&vda->acct, 0);
        dfaAbsRec(&vda->acct, 0);
#else
        qgtbtv(&vda->acct, 0);
        gcrbtv(&vda->acct, 0);
#endif
        vda->position = 0L;
        prf("\n");
#ifdef GCWINNT
        if (dfaQueryGT(&vda->acct, 0)) btuinj(usrnum, CYCLE);
#else
        if (qgtbtv(&vda->acct, 0)) btuinj(usrnum, CYCLE);
#endif
        else {
#ifdef GCWINNT
          prfmsg(CNFEND, ncdate(today()), prntim(12, now()));
#else
          prfmsg(CNFEND, ncdate(today()), fmt_time(12, now()));
#endif
          file_output(vda->fp);
          fclose(vda->fp);
          prfmsg(DUPFTR, vda->key);
          end_cycle();
        }
      }
      break;
    case SCHHDR:
#ifdef GCWINNT
      dfaSetBlk(accbb);
#else
      setbtv(accbb);
#endif
      if (vda->position == 0L) {
#ifdef GCWINNT
        dfaQueryGE("", 0);
        vda->position = dfaAbs();
#else
        qgebtv("", 0);
        vda->position = absbtv();
#endif
      }
      count = 0;
      do {
#ifdef GCWINNT
        dfaGetAbs(NULL, vda->position, 0);
#else
        gabbtv(NULL, vda->position, 0);
#endif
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
#ifdef GCWINNT
        if (dfaQueryNX()) vda->position = dfaAbs();
#else
        if (qnxbtv()) vda->position = absbtv();
#endif
        else count = 10;
      } while (count < 5);
      if (count == 5) btuinj(usrnum, CYCLE);
      else {
#ifdef GCWINNT
        prfmsg(CNFEND, ncdate(today()), prntim(12, now()));
#else
        prfmsg(CNFEND, ncdate(today()), fmt_time(12, now()));
#endif
        file_output(vda->fp);
        fclose(vda->fp);
        prfmsg(SCHFTR, vda->key);
        end_cycle();
      }
      break;
    case EXPHDR:
#ifdef GCWINNT
      dfaSetBlk(accbb);
#else
      setbtv(accbb);
#endif
      if (vda->position == 0L) {
#ifdef GCWINNT
        dfaQueryGE("", 0);
        vda->position = dfaAbs();
#else
        qgebtv("", 0);
        vda->position = absbtv();
#endif
      }
      count = 0;
      do {
#ifdef GCWINNT
        dfaGetAbs(NULL, vda->position, 0);
#else
        gabbtv(NULL, vda->position, 0);
#endif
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
#ifdef GCWINNT
        if (dfaQueryNX()) vda->position = dfaAbs();
#else
        if (qnxbtv()) vda->position = absbtv();
#endif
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
#ifdef GCWINNT
        dfaQueryGE(vda->key, 0);
        dfaAbsRec(NULL, 0);
#else
        qgebtv(vda->key, 0);
        gcrbtv(NULL, 0);
#endif
        prfmsg(usrptr->substt);
      }
#ifdef GCWINNT
      else dfaGetAbs(NULL, vda->position, 0);
#else
      else gabbtv(NULL, vda->position, 0);
#endif
      if ((found = sameto(vda->key, ctlbt->data)) > 0) {
        switch (usrptr->substt) {
        case LCLSHDR:
#ifdef GCWINNT
          prfmsg(usrptr->substt + 1, CLASS->name, CLASS->desc);
          break;
#endif
        case LLINHDR:
          prfmsg(usrptr->substt + 1, LINE->name, LINE->desc);
#ifdef GCWINNT
          break;
        case LKEYHDR:
          prfmsg(usrptr->substt + 1, KEYREC->name, KEYREC->desc);
#endif
          break;
        case LTCPHDR:
          prfmsg(usrptr->substt + 1, IPREC->ip_class, IPREC->name);
          break;
        case LLCKHDR:
          prfmsg(usrptr->substt + 1, LOCK->userid, LOCK->reason);
          break;
#ifndef GCWINNT
        case LKEYHDR:
#endif
        case LGNTHDR:
#ifdef GCWINNT
          prfmsg(usrptr->substt + 1, GRANT->name, GRANT->desc);
#else
          prfmsg(usrptr->substt + 1, KEYREC->name, KEYREC->desc);
#endif
        }
      }
#ifdef GCWINNT
      if (found && dfaQueryNX()) {
        vda->position = dfaAbs();
#else
      if (found && qnxbtv()) {
        vda->position = absbtv();
#endif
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
#ifdef GCWINNT
               dataph, liveph, ncdate(today()), prntim(12, now()), names[ctl.tcpip], nterms,
#else
               dataph, liveph, ncdate(today()), fmt_time(12, now()), names[ctl.tcpip], nterms,
#endif
               ctlusr[nterms - 1].state & 1 ? "*" : " ", channel[nterms - 1],
               group_names[grtype[grpnum[nterms - 1]]], &ctlusr[nterms - 1].line_key[2]);
        for (i = 0; i < nterms - 1; i++) {
          prfmsg(CNF100, ctlusr[i].state & LINECTL ? "*" : " ", channel[i],
                 group_names[grtype[grpnum[i]]], grpnum[i], &ctlusr[i].line_key[2]);
          file_output(vda->fp);
        }
        prfmsg(CNF200, ctl.controlled);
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
               ip_field_names[config.ip_field]);
        file_output(vda->fp);
        vda->parent++;
        break;
      case 2:
        prfmsg(CFG404, config.class_cmd, config.class_key, config.idle_cmd, config.idle_key,
               config.baud_cmd, config.baud_key, config.baud2_cmd, config.baud2_key,
               config.time_cmd, config.time_key, config.month_cmd, config.month_key,
               config.mail_cmd, config.mail_key, config.line_cmd, config.line_key);
        file_output(vda->fp);
        vda->parent++;
        break;
      case 3:
        prfmsg(CFG500, yesno(config.newuser & NEWRULES),
               newuser_punish_names[config.newuser_punish], yesno(config.newuser & NEWFIRST),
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
               config.enter_limit, rodent_punish_names[config.input_punish], config.page_limit,
               rodent_punish_names[config.page_punish], config.lockout_len,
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
#ifdef GCWINNT
          if (dfaQueryGE("L_", 0)) dfaAbsRec(NULL, 0);
          else {
#else
          if (!qgebtv("L_", 0)) {
#endif
            vda->parent++;
            break;
          }
#ifndef GCWINNT
          gcrbtv(NULL, 0);
#endif
        }
#ifdef GCWINNT
        else dfaGetAbs(NULL, vda->position, 0);
#else
        else gabbtv(NULL, vda->position, 0);
#endif
        if ((found = sameto("L_", ctlbt->data)) > 0) {
          prfmsg(CFG1001, LINE->name, yesno(LINE->flags & RECACTIV), LINE->desc, LINE->channels,
                 LINE->accept_keys, LINE->reject_keys, yesno(LINE->flags & LINFULL),
                 yesno(LINE->flags & LINCLASS), yesno(LINE->flags & LINCS), LINE->give_keys,
                 LINE->give_keys[1], LINE->give_keys[2], ul2as((unsigned)LINE->min_baud),
                 LINE->max_time, LINE->min_time, LINE->idle_limit, LINE->credit_rate,
#ifdef GCWINNT
                 LINE->full_percent, ncdate(LINE->create_date), prntim(4, LINE->create_time),
                 ncdate(LINE->change_date), prntim(4, LINE->change_time));
#else
                 LINE->full_percent, ncdate(LINE->create_date), fmt_time(4, LINE->create_time),
                 ncdate(LINE->change_date), fmt_time(4, LINE->change_time));
#endif
          file_output(vda->fp);
        }
#ifdef GCWINNT
        if (found && dfaQueryNX()) vda->position = dfaAbs();
#else
        if (found && qnxbtv()) vda->position = absbtv();
#endif
        else {
          vda->parent++;
          vda->position = 0L;
        }
        break;
      case 10:
        if (vda->position == 0L) {
          prfmsg(CFG1100);
          file_output(vda->fp);
#ifdef GCWINNT
          if (dfaQueryGE("K_", 0)) dfaAbsRec(NULL, 0);
          else {
#else
          if (!qgebtv("K_", 0)) {
#endif
            vda->parent++;
            break;
          }
#ifndef GCWINNT
          gcrbtv(NULL, 0);
#endif
        }
#ifdef GCWINNT
        else dfaGetAbs(NULL, vda->position, 0);
#else
        else gabbtv(NULL, vda->position, 0);
#endif
        if ((found = sameto("K_", ctlbt->data)) > 0) {
          unpack_hours(KEYREC->hours[0], sun);
          unpack_hours(KEYREC->hours[1], mon);
          unpack_hours(KEYREC->hours[2], tue);
          unpack_hours(KEYREC->hours[3], wed);
          unpack_hours(KEYREC->hours[4], thu);
          unpack_hours(KEYREC->hours[5], fri);
          unpack_hours(KEYREC->hours[6], sat);
          prfmsg(CFG1202, KEYREC->name, yesno(KEYREC->flags & RECACTIV), KEYREC->desc,
                 priority_names[KEYREC->priority], KEYREC->radius_minutes, KEYREC->credit_rate, sun,
                 mon, tue, wed, thu, fri, sat, ncdate(KEYREC->create_date),
#ifdef GCWINNT
                 prntim(4, KEYREC->create_time), ncdate(KEYREC->change_date),
                 prntim(4, KEYREC->change_time));
#else
                 fmt_time(4, KEYREC->create_time), ncdate(KEYREC->change_date),
                 fmt_time(4, KEYREC->change_time));
#endif
          file_output(vda->fp);
        }
#ifdef GCWINNT
        if (found && dfaQueryNX()) vda->position = dfaAbs();
#else
        if (found && qnxbtv()) vda->position = absbtv();
#endif
        else {
          vda->parent++;
          vda->position = 0L;
        }
        break;
      case 11:
        if (vda->position == 0L) {
          prfmsg(CFG1300);
          file_output(vda->fp);
#ifdef GCWINNT
          if (dfaQueryGE("C_", 0)) dfaAbsRec(NULL, 0);
          else {
#else
          if (!qgebtv("C_", 0)) {
#endif
            vda->parent++;
            break;
          }
#ifndef GCWINNT
          gcrbtv(NULL, 0);
#endif
        }
#ifdef GCWINNT
        else dfaGetAbs(NULL, vda->position, 0);
#else
        else gabbtv(NULL, vda->position, 0);
#endif
        if ((found = sameto("C_", ctlbt->data)) > 0) {
          unpack_hours(CLASS->hours[0], sun);
          unpack_hours(CLASS->hours[1], mon);
          unpack_hours(CLASS->hours[2], tue);
          unpack_hours(CLASS->hours[3], wed);
          unpack_hours(CLASS->hours[4], thu);
          unpack_hours(CLASS->hours[5], fri);
          unpack_hours(CLASS->hours[6], sat);
          prfmsg(CFG1400, CLASS->name, yesno(CLASS->flags & RECACTIV), CLASS->desc,
                 CLASS->unlocked_limit, CLASS->locked_limit, CLASS->full_limit, sun, mon, tue, wed,
#ifdef GCWINNT
                 thu, fri, sat, ncdate(CLASS->create_date), prntim(4, CLASS->create_time),
                 ncdate(CLASS->change_date), prntim(4, CLASS->change_time));
#else
                 thu, fri, sat, ncdate(CLASS->create_date), fmt_time(4, CLASS->create_time),
                 ncdate(CLASS->change_date), fmt_time(4, CLASS->change_time));
#endif
          file_output(vda->fp);
        }
#ifdef GCWINNT
        if (found && dfaQueryNX()) vda->position = dfaAbs();
#else
        if (found && qnxbtv()) vda->position = absbtv();
#endif
        else {
          vda->parent++;
          vda->position = 0L;
        }
        break;
      case 12:
        if (vda->position == 0L) {
          prfmsg(CFG1500);
          file_output(vda->fp);
#ifdef GCWINNT
          if (dfaQueryGE("I_", 0)) dfaAbsRec(NULL, 0);
          else {
#else
          if (!qgebtv("I_", 0)) {
#endif
            vda->parent++;
            break;
          }
#ifndef GCWINNT
          gcrbtv(NULL, 0);
#endif
        }
#ifdef GCWINNT
        else dfaGetAbs(NULL, vda->position, 0);
#else
        else gabbtv(NULL, vda->position, 0);
#endif
        if ((found = sameto("I_", ctlbt->data)) > 0) {
          prfmsg(CFG1600, IPREC->ip_class, yesno(IPREC->flags & RECACTIV),
                 yesno(IPREC->flags & IPSCOPE), IPREC->scope, IPREC->name, IPREC->domain, IPREC->ip,
                 IPREC->ignore_key, IPREC->start_class, IPREC->give_class,
                 yesno(IPREC->flags & IPPERM), IPREC->perm_class, yesno(IPREC->flags & IPINVIS),
                 IPREC->keys, IPREC->keys[1], IPREC->keys[2], l2as(IPREC->free_credits),
                 l2as(IPREC->paid_credits), ncdate(IPREC->create_date),
#ifdef GCWINNT
                 prntim(4, IPREC->create_time), ncdate(IPREC->change_date),
                 prntim(4, IPREC->change_time), l2as(IPREC->accepted), l2as(IPREC->denied));
#else
                 fmt_time(4, IPREC->create_time), ncdate(IPREC->change_date),
                 fmt_time(4, IPREC->change_time), l2as(IPREC->accepted), l2as(IPREC->denied));
#endif
          file_output(vda->fp);
        }
#ifdef GCWINNT
        if (found && dfaQueryNX()) vda->position = dfaAbs();
#else
        if (found && qnxbtv()) vda->position = absbtv();
#endif
        else vda->parent++;
        break;
      case 13:
        if (vda->position == 0L) {
          prfmsg(CFG1700);
          file_output(vda->fp);
#ifdef GCWINNT
          if (dfaQueryGE("G_", 0)) dfaAbsRec(NULL, 0);
          else {
#else
          if (!qgebtv("G_", 0)) {
#endif
            vda->parent++;
            break;
          }
#ifndef GCWINNT
          gcrbtv(NULL, 0);
#endif
        }
#ifdef GCWINNT
        else dfaGetAbs(NULL, vda->position, 0);
#else
        else gabbtv(NULL, vda->position, 0);
#endif
        if ((found = sameto("G_", ctlbt->data)) > 0) {
          unpack_hours(GRANT->hours[0], sun);
          unpack_hours(GRANT->hours[1], mon);
          unpack_hours(GRANT->hours[2], tue);
          unpack_hours(GRANT->hours[3], wed);
          unpack_hours(GRANT->hours[4], thu);
          unpack_hours(GRANT->hours[5], fri);
          unpack_hours(GRANT->hours[6], sat);
          prfmsg(CFG1800, GRANT->name, yesno(GRANT->flags & RECACTIV), GRANT->desc,
                 GRANT->class_name, GRANT->keys, GRANT->keys[1], GRANT->keys[2], sun, mon, tue, wed,
#ifdef GCWINNT
                 thu, fri, sat, ncdate(GRANT->create_date), prntim(4, GRANT->create_time),
                 ncdate(GRANT->change_date), prntim(4, GRANT->change_time));
#else
                 thu, fri, sat, ncdate(GRANT->create_date), fmt_time(4, GRANT->create_time),
                 ncdate(GRANT->change_date), fmt_time(4, GRANT->change_time));
#endif
          file_output(vda->fp);
        }
#ifdef GCWINNT
        if (found && dfaQueryNX()) vda->position = dfaAbs();
#else
        if (found && qnxbtv()) vda->position = absbtv();
#endif
        else {
          vda->parent++;
          vda->position = 0L;
        }
        break;
      case 14:
        if (vda->position == 0L) {
          prfmsg(CFG1900);
          file_output(vda->fp);
#ifdef GCWINNT
          if (dfaQueryGE("U_", 0)) dfaAbsRec(NULL, 0);
          else {
#else
          if (!qgebtv("U_", 0)) {
#endif
            vda->parent++;
            break;
          }
#ifndef GCWINNT
          gcrbtv(NULL, 0);
#endif
        }
#ifdef GCWINNT
        else dfaGetAbs(NULL, vda->position, 0);
#else
        else gabbtv(NULL, vda->position, 0);
#endif
        if ((found = sameto("U_", ctlbt->data)) > 0) {
          prfmsg(CFG2001, LOCK->userid, yesno(LOCK->flags & LCKEXP), yesno(LOCK->flags & LCKSHOW),
#ifdef GCWINNT
                 ncdate(LOCK->expire_date), prntim(4, LOCK->expire_time), LOCK->reason,
                 ncdate(LOCK->create_date), prntim(4, LOCK->create_time), ncdate(LOCK->change_date),
                 prntim(4, LOCK->change_time));
#else
                 ncdate(LOCK->expire_date), fmt_time(4, LOCK->expire_time), LOCK->reason,
                 ncdate(LOCK->create_date), fmt_time(4, LOCK->create_time),
                 ncdate(LOCK->change_date), fmt_time(4, LOCK->change_time));
#endif
          file_output(vda->fp);
        }
#ifdef GCWINNT
        if (found && dfaQueryNX()) vda->position = dfaAbs();
#else
        if (found && qnxbtv()) vda->position = absbtv();
#endif
        else {
          vda->parent++;
          vda->position = 0L;
        }
        break;
      case 15:
        if (vda->position == 0L) {
          prfmsg(CNF2100);
          file_output(vda->fp);
#ifdef GCWINNT
          if (dfaQueryGE("V_", 0)) dfaAbsRec(NULL, 0);
          else {
#else
          if (!qgebtv("V_", 0)) {
#endif
            vda->parent++;
            break;
          }
#ifndef GCWINNT
          gcrbtv(NULL, 0);
#endif
        }
#ifdef GCWINNT
        else dfaGetAbs(NULL, vda->position, 0);
#else
        else gabbtv(NULL, vda->position, 0);
#endif
        if ((found = sameto("V_", ctlbt->data)) > 0) {
#ifdef GCWINNT
          prfmsg(CNF2200, NOTE->name, ncdate(NOTE->create_date), prntim(4, NOTE->create_time),
                 ncdate(NOTE->change_date), prntim(4, NOTE->change_time), NOTE->text);
#else
          prfmsg(CNF2200, NOTE->name, ncdate(NOTE->create_date), fmt_time(4, NOTE->create_time),
                 ncdate(NOTE->change_date), fmt_time(4, NOTE->change_time), NOTE->text);
#endif
          file_output(vda->fp);
        }
#ifdef GCWINNT
        if (found && dfaQueryNX()) vda->position = dfaAbs();
#else
        if (found && qnxbtv()) vda->position = absbtv();
#endif
        else {
          vda->parent++;
          vda->position = 0L;
        }
        break;
      default:
#ifdef GCWINNT
        prfmsg(CNFEND, ncdate(today()), prntim(12, now()));
#else
        prfmsg(CNFEND, ncdate(today()), fmt_time(12, now()));
#endif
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

/* Apply line restrictions when a connection arrives. */
void new_connect(void)
{
  int first;

  ctlusr[usrnum].flags = 0L;
  ctlusr[usrnum].key_rate = 0;
  ctlusr[usrnum].priority = 0;
  ctlusr[usrnum].bump_score = 0;
  ctlusr[usrnum].log = NULL;
  if (usrptr->baud > 14400) {
    ctlusr[usrnum].baud_high += usrptr->baud;
    ctlusr[usrnum].calls_high++;
  }
  else {
    ctlusr[usrnum].baud_low += usrptr->baud;
    ctlusr[usrnum].calls_low++;
  }
  if (usrptr->baud > ctlusr[usrnum].max_baud) ctlusr[usrnum].max_baud = usrptr->baud;
  if (ctlusr[usrnum].min_baud == 0 || usrptr->baud < ctlusr[usrnum].min_baud) {
    ctlusr[usrnum].min_baud = usrptr->baud;
  }
  if (!(ctl_flags & CTLHOOKS)) {
    if (findtvar("IP_CLIENT") != -1) {
      stzcpy(tcpip_var, "\001N!IP_CLIENT\001", 20);
      ctl.tcpip = 1;
    }
    else if (findtvar("TCP_IP") != -1) {
      stzcpy(tcpip_var, "\001N!TCP_IP\001", 20);
      ctl.tcpip = 2;
    }
    else {
      tcpip_var[0] = '\0';
      ctl.tcpip = 0;
    }
    hook_teleconf();
    if (nglobs < 50) {
      if (nglobs > 2) first = 2;
      else first = 0;
      for (othusn = nglobs - 1; othusn >= first; othusn--) globs[othusn + 1] = globs[othusn];
      globs[first] = global_command;
      nglobs++;
    }
    old_emlsdrou = emlsdrou;
    emlsdrou = new_user;
    rtkick(1, every_second);
    rtkick(120, every_2minutes);
    rtkick(60, every_minute);
    ctl_flags |= CTLHOOKS;
  }
  if (grtype[grpnum[usrnum]] == 6 && ctl.tcpip != 0 && ctl_flags & CTLOPEN) {
    curusr(usrnum);
    ctlusr[usrnum].flags |= USRTCPIP;
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
#else
    setbtv(ctlbt);
#endif
    if (find_ip(&first) && IPREC->flags & RECACTIV) {
      if (!(IPREC->flags & IPSCOPE) || !in_scope(first)) {
        IPREC->denied++;
#ifdef GCWINNT
        dfaUpdate(NULL);
        dfaRstBlk();
#else
        updbtv(NULL);
        rstbtv();
#endif
        stzcpy(usaptr->userid, "?", UIDSIZ);
        stzcpy(usaptr->curcls, "?", KEYSIZ);
        setmbk(ctlmb);
        byenow(IPBANNED);
        rstmbk();
        audit("IP not in scope, call disconnected.", 0);
        return;
      }
      IPREC->accepted++;
#ifdef GCWINNT
      dfaUpdate(NULL);
      dfaRstBlk();
#else
      updbtv(NULL);
      rstbtv();
#endif
      ctlusr[usrnum].flags |= USRKNOWN;
    }
  }
  (*old_hdlcon)();
}

/* Tell the caller why access was denied and end the login attempt. */
int reject_logon(void)
{
  if (ctlusr[usrnum].flags & USRCHECK) {
    outprf(usrnum);
    byenow(PAMSG);
  }
  ctl_flags &= ~CTLRADIUS;
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
  rstmbk();
  return (0);
}

#ifdef GCWINNT
/* Check whether the named account may start a RADIUS session. */
int EXPORT DIA__RADIUS(char *userid)
#else
/* Check whether the named account may start a RADIUS session. */
int EXPORT dia__radius(char *userid)
#endif
{
  struct usracc account;  /* Account being checked */
  int i;
  int access;  /* Result of the access checks */

#ifdef GCWINNT
  dfaSetBlk(accbb);
  access = dfaAcqEQ(&account, userid, 0);
  dfaRstBlk();
#else
  setbtv(accbb);
  access = acqbtv(&account, userid, 0);
  rstbtv();
#endif
  if (!access) return (0);
  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  ctl_flags |= CTLRADIUS;
  usaptr = &account;
  if (!(usaptr->flags & HASMST)) {
    if (!check_lock()) return (reject_logon());
    ctl.radius = access = 0;
    stzcpy(input, config.guest_keys, 77);
    strcat(input, config.guest_keys2);
    parsin();
    for (i = 0; i < margc && !access; i++) {
      if (uidkey(usaptr->userid, margv[i])) {
#ifdef GCWINNT
        if (dfaAcqEQ(vdatmp, spr("K_%s", margv[i]), 0) && TMPKEY->flags & RECACTIV) {
#else
        if (acqbtv(vdatmp, spr("K_%s", margv[i]), 0) && TMPKEY->flags & RECACTIV) {
#endif
          if (TMPKEY->radius_minutes > ctl.radius) ctl.radius = TMPKEY->radius_minutes;
          if (TMPKEY->hours[daytoday()][dthour(now())] != 'x') access = 1;
        }
        else access = 1;
      }
    }
    if (!access) {
      audit("User has no key access.", 0);
      return (reject_logon());
    }
    if (ctl.radius == 0)
      ;
  }
  return (1);
}

#ifdef GCWINNT
/* Return the RADIUS time allowance in seconds. */
long EXPORT DIA__RADTIME(void)
#else
/* Return the RADIUS time allowance in seconds. */
long EXPORT dia__radtime(void)
#endif
{
  return (ctl.radius * 60L);
}

/* Apply CONTROL's account checks during login. */
int check_account(void)
{
  int result;

  if (!(*old_chkacc)()) return (0);
  ctlusr[usrnum].flags |= USRCHECK;
  result = validate_logon();
  ctlusr[usrnum].flags &= ~USRCHECK;
  return (result);
}

#ifdef GCWINNT
/* Check the caller against the configured login restrictions. */
GBOOL validate_logon(void)
#else
/* Check the caller against the configured login restrictions. */
int validate_logon(void)
#endif
{
  char i;
#ifndef GCWINNT
  char *userid;  /* Account identifier */
#endif

  if (!(ctlusr[usrnum].flags & USRCHECK)) {
    if (ctlusr[usrnum].flags & USRVALID) return ((*old_vallon)());
    if (!(*old_vallon)()) return (0);
  }
  ctlusr[usrnum].flags |= USRVALID;
  if (!(ctl_flags & CTLOPEN)) return (1);
  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (usaptr->flags & HASMST) ctlusr[usrnum].priority = 4;
  else {
#ifdef GCWINNT
    if (ctlusr[usrnum].line_key[0] != '\0' && dfaAcqEQ(NULL, ctlusr[usrnum].line_key, 0)) {
#else
    if (ctlusr[usrnum].line_key[0] != '\0' && acqbtv(NULL, ctlusr[usrnum].line_key, 0)) {
#endif
      if (haskey(config.line_free_key)) ctlusr[usrnum].priority = 4;
      else {
        if (usrptr->baud < LINE->min_baud) {
          prfmsg(BAUD2LOW, LINE->min_baud);
          audit("Baud too low!", 0);
          return (reject_logon());
        }
        if (!check_keys()) {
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
    if (!check_class()) return (reject_logon());
  }
  if (ctlusr[usrnum].flags & USRINVIS && haskey(config.invisible_key)) {
    usrptr->flags |= INVISB;
    audit("Auto-invisible logon.", 0);
  }
  for (i = 0; i < 30; i++) {
    if (config.spy_users[i][0] != '\0' && sameas(usaptr->userid, config.spy_users[i])
        && (ctlusr[usrnum].log = fopen(spy_filename(usaptr->userid), "at")) != NULL) {
      fprintf(ctlusr[usrnum].log, "%s:\n%s - %s: *** USER LOGGED ON ***\n\n", usaptr->userid,
#ifdef GCWINNT
              ncdate(today()), prntim(12, now()));
#else
              ncdate(today()), fmt_time(12, now()));
#endif
      ctlusr[usrnum].flags |= USRLOG;
      break;
    }
  }
  get_times(usaptr->userid, 0);
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
  rstmbk();
  return (1);
}

/* Look for a lock that applies to the connecting caller. */
int check_lock(void)
{
#ifdef GCWINNT
  if (usrnum != nterms - 1 && dfaAcqEQ(NULL, spr("U_%s", usaptr->userid), 0)) {
#else
  if (usrnum != nterms - 1 && acqbtv(NULL, spr("U_%s", usaptr->userid), 0)) {
#endif
    if (LOCK->flags & LCKEXP
#ifdef GCWINNT
        && (today() > LOCK->expire_date
#else
        && ((unsigned)today() > LOCK->expire_date
#endif
            || today() == LOCK->expire_date && (unsigned)now() >= LOCK->expire_time)) {
#ifdef GCWINNT
      dfaDelete();
#else
      delbtv();
#endif
      audit("User Lock expired, user ok to logon.", 0);
      return (1);
    }
#ifdef GCWINNT
    else {
      setmbk(ctlmb);
      prfmsg(LOCKEDO, LOCK->reason);
      if (LOCK->flags & LCKSHOW)
        prfmsg(LOCK->flags & LCKEXP ? LOCKFREE : LOCKFRE2, ncdate(LOCK->expire_date),
               prntim(4, LOCK->expire_time));
      rstmbk();
      audit("User can't logon, lock active.", 0);
      return (0);
    }
#else
    setmbk(ctlmb);
    prfmsg(LOCKEDO, LOCK->reason);
    if (LOCK->flags & LCKSHOW)
      prfmsg(LOCK->flags & LCKEXP ? LOCKFREE : LOCKFRE2, ncdate(LOCK->expire_date),
             fmt_time(4, LOCK->expire_time));
    rstmbk();
    audit("User can't logon, lock active.", 0);
    return (0);
#endif
  }
  return (1);
}

/* Test the caller's class against the line policy. */
int check_class(void)
{
  int users;

  if (ctlusr[usrnum].state & LINECLS && !haskey(config.class_free_key)
#ifdef GCWINNT
      && dfaAcqEQ(NULL, spr("C_%s", usaptr->curcls), 0) && CLASS->flags & RECACTIV
#else
      && acqbtv(NULL, spr("C_%s", usaptr->curcls), 0) && CLASS->flags & RECACTIV
#endif
      && (CLASS->locked_limit < nterms || CLASS->unlocked_limit < nterms)) {
    users = 0;
    for (othusn = 0; othusn < nterms; othusn++) {
      othuap = uacoff(othusn);
      if (sameas(usaptr->curcls, othuap->curcls) && othusn != usrnum) users++;
    }
    if (CLASS->hours[daytoday()][dthour(now())] == 'x') {
      if (CLASS->locked_limit <= users) {
        ctl.turned_away++;
        prfmsg(SLOCKED, usaptr->curcls);
        audit("Disconnected, class is in controlled state.", 0);
        return (0);
      }
    }
    else if (CLASS->unlocked_limit <= users) {
      ctl.turned_away++;
      prfmsg(SLOCKED, usaptr->curcls);
      audit("Disconnected, class is in uncontrolled state.", 0);
      return (0);
    }
  }
  return (1);
}

/* Look for a matching access grant. */
void check_grant(int remove)
{
  if (ctlusr[usrnum].flags & USRGRANT) {
#ifdef GCWINNT
    dfaAcqEQ(NULL, spr("G_%s", ctlusr[usrnum].flags & USRGRCLS ? usaptr->prmcls : usaptr->curcls),
             0);
#else
    acqbtv(NULL, spr("G_%s", ctlusr[usrnum].flags & USRGRCLS ? usaptr->prmcls : usaptr->curcls), 0);
#endif
    if (remove || GRANT->hours[daytoday()][dthour(now())] != 'x') {
      if (ctlusr[usrnum].flags & USRGRCLS) {
        swtcls(usaptr, 0, usaptr->prmcls, 3, usaptr->daystt);
#ifdef GCWINNT
        dfaAcqEQ(NULL, spr("G_%s", usaptr->curcls), 0);
#else
        acqbtv(NULL, spr("G_%s", usaptr->curcls), 0);
#endif
      }
      if (GRANT->keys[0][0] != '\0') rmvkey(usaptr->userid, GRANT->keys[0]);
      if (GRANT->keys[1][0] != '\0') rmvkey(usaptr->userid, GRANT->keys[1]);
      if (GRANT->keys[2][0] != '\0') rmvkey(usaptr->userid, GRANT->keys[2]);
      ctlusr[usrnum].flags &= ~(USRGRANT | USRGRCLS);
    }
  }
#ifdef GCWINNT
  else if (dfaAcqEQ(NULL, spr("G_%s", usaptr->curcls), 0) && GRANT->flags & RECACTIV
#else
  else if (acqbtv(NULL, spr("G_%s", usaptr->curcls), 0) && GRANT->flags & RECACTIV
#endif
           && GRANT->hours[daytoday()][dthour(now())] == 'x') {
    ctlusr[usrnum].flags |= USRGRANT;
    if (!(usrptr->flags & MASTER)) {
      if (GRANT->keys[0][0] != '\0') givkey(usaptr->userid, GRANT->keys[0]);
      if (GRANT->keys[1][0] != '\0') givkey(usaptr->userid, GRANT->keys[1]);
      if (GRANT->keys[2][0] != '\0') givkey(usaptr->userid, GRANT->keys[2]);
      if (fndcls(GRANT->class_name) != NULL) {
        swtcls(usaptr, 0, GRANT->class_name, 0, 0);
        ctlusr[usrnum].flags |= USRGRCLS;
      }
    }
    audit("Granted special access.", 0);
  }
}

/* Apply the access rules associated with the caller's keys. */
int check_keys(void)
{
  int i;
  int access;  /* Result of the access checks */
  int minutes;
  int weight;

  ctlusr[usrnum].priority = 0;
  if (LINE->accept_keys[0] != '\0') {
    access = 0;
    stzcpy(input, LINE->accept_keys, 77);
    strcat(input, LINE->reject_keys);
    parsin();
    for (i = 0; i < margc; i++) {
      if (haskey(margv[i])) {
#ifdef GCWINNT
        if (dfaAcqEQ(vdatmp, spr("K_%s", margv[i]), 0) && TMPKEY->flags & RECACTIV) {
#else
        if (acqbtv(vdatmp, spr("K_%s", margv[i]), 0) && TMPKEY->flags & RECACTIV) {
#endif
          if (TMPKEY->priority > ctlusr[usrnum].priority)
            ctlusr[usrnum].priority = TMPKEY->priority;
          if (TMPKEY->hours[daytoday()][dthour(now())] == 'x') access = 1;
        }
        else access = 1;
      }
    }
  }
  else access = 1;
#ifdef GCWINNT
  if (config.bump_type) minutes = (SHORT)((usaptr->timtdy + 30L) / 60L);
#else
  if (config.bump_type) minutes = (usaptr->timtdy + 30L) / 60L;
#endif
  else minutes = usrptr->minut4 / 4;
  if (ctlusr[usrnum].state & LINECTL && usrptr->minut4 / 4 > LINE->min_time) {
    weight = 4 - ctlusr[usrnum].priority;
    for (i = 1; i < config.max_logons; i++) weight = weight * weight;
    ctlusr[usrnum].bump_score = weight * minutes;
  }
  else ctlusr[usrnum].bump_score = 0;
  return (access);
}

/* Check the proposed account against the new user rules. */
int check_newuser(char *result)
{
  int i;
  int month;
  int day;
  int year;
  int len;

  ctl.rejected++;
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
    sscanf(usaptr->birthd, "%d/%d/%d", &month, &day, &year);
    i = (today() >> 9 & 0x7F) + 80 - year
#ifdef GCWINNT
        - (ddmon(today()) < month || (ddmon(today()) == month && ddday(today()) < day) ? 1 : 0);
#else
        - (ddmon(today()) < month || (ddmon(today()) == month && ddday(today()) < day));
#endif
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
  ctl.rejected--;
  if (config.newuser & NEWRULES) ctlusr[usrnum].flags |= USRRULES;
  stzcpy(result, "User passed new user control.", 80);
  audit(result, 1);
  return (1);
}

/* Apply CONTROL's new account policy. */
void new_user(void)
{
  static struct message newmsg;
  int i;
  int save_clingo;
  int passed;
  int offset;
#ifndef GCWINNT
  int size;
#endif
  char result[80];

#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  get_times(usaptr->userid, 1);
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
  setmbk(ctlmb);
  save_clingo = clingo;
  clingo = 0;
  passed = check_newuser(result);
  if (passed || config.newuser & NEWMAILA) {
    ctl.signups++;
    for (offset = 0; offset < 150; offset += 30) {
      if (config.forward_to[0][offset] != '\0') {
#ifdef GCWINNT
        memset(&newmsg, 0, sizeof(struct message));
#else
        setmem(&newmsg, sizeof(struct message), 0);
#endif
        if (config.forward_to[0][offset] == '/') {
          newmsg.forum = getfid(&config.forward_to[0][offset + 1]);
          if (newmsg.forum == 0) continue;
        }
        else newmsg.forum = 0;
        strcpy(newmsg.to, &config.forward_to[0][offset]);
        stzcpy(newmsg.from, usaptr->userid, UIDSIZ);
        stzcpy(newmsg.topic,
               passed ? "* New User Notification *" : "* New User Notification * Bad user!", 51);
        newmsg.flags = NODEL | NOMOD;
        clrprf();
        prfmsg(NEW100);
        shwusr(usaptr);
        prfmsg(NEW110, usrptr->baud);
        if (ctlusr[usrnum].flags & USRTCPIP) {
          prfmsg(NEW121);
          if (ctlusr[usrnum].flags & USRKNOWN) prfmsg(NEW131);
        }
        prf("%s\r", result);
        *vdatmp = '\r';
#ifdef GCWINNT
        stzcpy(&vdatmp[1], xlttxv(stpans(prfbuf), vdasiz - 1), vdasiz - 1);
#else
        stzcpy(&vdatmp[1], xlttxv(stpans(prfbuf), size), size = vdasiz - 1);
#endif
        simpsnd(&newmsg, vdatmp, NULL);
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
      && (ctlusr[usrnum].log = fopen("DIALCTRL\\NEWUSERS.TXT", "at")) != NULL) {
    for (i = 0; i < strlen(config.email_fields); i++) {
      if (i != 0) fprintf(ctlusr[usrnum].log, "\t");
      switch (toupper(config.email_fields[i])) {
      case 'A':
        fprintf(ctlusr[usrnum].log, usaptr->userid);
        break;
      case 'B':
        fprintf(ctlusr[usrnum].log, usaptr->usrnam);
        break;
      case 'C':
        fprintf(ctlusr[usrnum].log, usaptr->usrad1);
        break;
      case 'D':
        fprintf(ctlusr[usrnum].log, usaptr->usrad2);
        break;
      case 'E':
        fprintf(ctlusr[usrnum].log, usaptr->usrad3);
        break;
      case 'F':
        fprintf(ctlusr[usrnum].log, usaptr->usrad4);
        break;
      case 'G':
        fprintf(ctlusr[usrnum].log, usaptr->usrpho);
        break;
      case 'H':
        fprintf(ctlusr[usrnum].log, usaptr->birthd);
        break;
      case 'I':
        fprintf(ctlusr[usrnum].log, usaptr->sex == 'M' ? "Male" : "Female");
        break;
      case 'J':
        fprintf(ctlusr[usrnum].log, usaptr->psword);
        break;
      case 'K':
        fprintf(ctlusr[usrnum].log, ncdate(usaptr->credat));
      }
    }
    fprintf(ctlusr[usrnum].log, "\n");
    fclose(ctlusr[usrnum].log);
    ctlusr[usrnum].log = NULL;
  }
  if (!passed) {
    switch (config.newuser_punish) {
    case 1:
#ifdef GCWINNT
      dfaSetBlk(accbb);
      if (dfaAcqEQ(NULL, usaptr, 0)) {
#else
      setbtv(accbb);
      if (acqbtv(NULL, usaptr, 0)) {
#endif
        ACCREC->flags |= SUSPEN;
#ifdef GCWINNT
        dfaUpdate(NULL);
#else
        updbtv(NULL);
#endif
      }
#ifdef GCWINNT
      dfaRstBlk();
#else
      rstbtv();
#endif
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

/* Validate the proposed user ID during signup. */
int check_userid(char *userid)
{
  int result;
  int unlocked;

  if (!(ctl_flags & CTLOPEN)) return ((*old_chkuid)(userid));
  if (sameto("I:", userid)) {
    ctlusr[usrnum].flags |= USRINVIS;
    strcpy(userid, &userid[2]);
  }
  if (is_online(userid) && config.options & OPTGHOST) {
    strcpy(input, userid);
    parsin();
    if (load_account()) {
      ctlusr[usrnum].flags |= USRGHOST;
      audit("User might be ghosted.", 0);
      shochl("User Logging on (might be ghosted)...", 15, baudat(usrptr->baud, 0));
      usrptr->usetmr = 0;
      return (0);
    }
  }
  result = (*old_chkuid)(userid);
#ifdef GCWINNT
  if (config.rodent & LOGSUSP && result == 3 && usaptr->flags & SUSPEN) {
#else
  if (config.rodent & LOGSUSP && result == 3 && usaptr->flags & SUSPEN)
#endif
    audit("Suspended user attempted to logon.", 0);
#ifdef GCWINNT
    return (result);
  }
  if (result == 0) {
    dfaSetBlk(ctlbt);
#else
  else if (result == 0) {
    setbtv(ctlbt);
#endif
    unlocked = check_lock();
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
    if (unlocked == 0) {
      byenow(PAMSG);
      result = 5;
      audit("Locked user attempted to logon.", 0);
    }
  }
  return (result);
}

/* Check the password submitted during signup. */
int check_password(char *password)
{
#ifndef GCWINNT
  int save_usrnum;  /* Channel to restore after switching users */
#endif
  int ok;

  ok = (*old_chkpsw)(password);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  get_times(usaptr->userid, 0);
  if (ok) TIMREC->bad_passwords = 0;
  else TIMREC->bad_passwords++;
#ifdef GCWINNT
  dfaUpdateDup(NULL);
  dfaRstBlk();
#else
  dupdbtv(NULL);
  rstbtv();
#endif
  if (!ok) {
    if (config.rodent & LOGBADPW) {
      audit(spr("Invalid Password Attempt: %s", password), 2);
    }
    if (config.bad_pswd_max != 0 && TIMREC->bad_passwords > config.bad_pswd_max) {
      setmbk(ctlmb);
      lock_user(config.pswd_lock_len, getmsg(PSWRSN), 0);
      byenow(PSWRSN);
      rstmbk();
#ifdef GCWINNT
      dfaSetBlk(ctlbt);
#else
      setbtv(ctlbt);
#endif
      get_times(usaptr->userid, 0);
      TIMREC->bad_passwords = 0;
#ifdef GCWINNT
      dfaUpdateDup(NULL);
      dfaRstBlk();
#else
      dupdbtv(NULL);
      rstbtv();
#endif
      usrptr->countr = 3;
      audit(spr("Account locked, %d invalid password attempts.", config.bad_pswd_max), 2);
    }
  }
  else if (ok && ctlusr[usrnum].flags & USRGHOST) {
    othusn = ctlusr[usrnum].target;
    othuap = uacoff(othusn);
    setmbk(ctlmb);
#ifdef GCWINNT
    btuinj(othusn, 1);
#else
    if (user[othusn].class == 6) {
      save_usrnum = usrnum;
      curusr(othusn);
      byenow(GHOST1);
      curusr(save_usrnum);
    }
    else btuinj(othusn, 1);
#endif
    prfmsg(GHOST2);
    outprf(usrnum);
    rstmbk();
    audit("User was ghosted.", 0);
  }
  return (ok);
}

/* Install CONTROL's Teleconference status hook. */
void hook_teleconf(void)
{
  int i;

  if (config.rodent & TELEPROT && config.tele_module[0] != '\0')
    for (i = 1; i < nmods; i++) {
      if (sameas(module[i]->descrp, config.tele_module)) {
        if (old_stsrou == NULL) old_stsrou = module[i]->stsrou;
        module[i]->stsrou = teleconf_status;
#ifdef GCWINNT
        return;
#else
        break;
#endif
      }
    }
}

/* Process Teleconference status changes for the current line. */
void teleconf_status(void)
{
  if (config.rodent & TELEPROT && usrptr->substt == 2 && usrptr->flags & NOGLOB
      && (status == 254 || status == 251 || btuibw(usrnum) > 127)) {
    btulok(usrnum, 1);
    btucli(usrnum);
    btuclo(usrnum);
    btuinj(usrnum, 3);
    btulok(usrnum, 0);
  }
  else if (old_stsrou != NULL) (*old_stsrou)();
}

/* Handle the host notification for a newly posted message. */
void new_message(char *work, struct message *msg, char *text)
{
  int found;

#ifdef GCWINNT
  dfaSetBlk(accbb);
  found = dfaAcqEQ(NULL, msg->to, 0);
  dfaRstBlk();
#else
  setbtv(accbb);
  found = acqbtv(NULL, msg->to, 0);
  rstbtv();
#endif
  if (found != 0) {
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
    memset(ctlbt->data, 0, sizeof(struct time_rec));
    found = dfaAcqEQ(NULL, spr("T_%s", accbb->data), 0);
#else
    setbtv(ctlbt);
    setmem(ctlbt->data, TIMSIZ, 0);
    found = acqbtv(NULL, spr("T_%s", accbb->data), 0);
#endif
    TIMREC->new_mail += 1L;
    TIMREC->total_mail += 1L;
#ifdef GCWINNT
    if (found != 0) dfaUpdateDup(NULL);
#else
    if (found != 0) dupdbtv(NULL);
#endif
    else {
      stzcpy(TIMREC->key, spr("T_%s", usaptr->userid), 32);
#ifdef GCWINNT
      dfaInsertDup(NULL);
#else
      dinsbtv(NULL);
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
  }
  if (old_newmsghook != NULL) (*old_newmsghook)(work, msg, text);
}

/* Apply the caller's current credit rate. */
void charge_user(void)
{
#ifdef GCWINNT
  if (usroff(decusn)->usrcls != 0) {
#else
  if (user[decusn].class != 0) {
#endif
    deccst +=
#ifdef GCWINNT
        (ctlusr[decusn].key_rate >> 2) + ((ctlusr[decusn].key_rate & 3) > (decusp->minut4 & 3));
#else
        ((decusp->minut4 & 3) < (ctlusr[decusn].key_rate & 3)) + (ctlusr[decusn].key_rate >> 2);
#endif
    deccst +=
#ifdef GCWINNT
        (ctlusr[decusn].line_rate >> 2) + ((ctlusr[decusn].line_rate & 3) > (decusp->minut4 & 3));
#else
        ((decusp->minut4 & 3) < (ctlusr[decusn].line_rate & 3)) + (ctlusr[decusn].line_rate >> 2);
#endif
  }
  (*old_decusr)();
}

/* Run the per-second connection checks. */
void every_second(void)
{
#ifdef GCWINNT
  static int seconds = 0;
#else
  static int seconds;
#endif

  seconds ^= 1;
  for (usrnum = 0; usrnum < nterms; usrnum++) {
    curusr(usrnum);
#ifdef GCWINNT
    if (usrptr->usrcls >= BBSPRV) {
#else
    if (usrptr->class >= BBSPRV) {
#endif
      if (seconds != 0) ctlusr[usrnum].page_count = ctlusr[usrnum].input_count = 0;
      if (!btuibw(usrnum)) ctlusr[usrnum].idle_secs++;
      else ctlusr[usrnum].idle_secs = 0;
    }
  }
  rtkick(1, every_second);
}

/* Run the minute timer for active sessions. */
void every_minute(void)
{
  ctl.yearday = ddday(today()) - 1;
  ctl.yearday += month_days[ddmon(today()) - 1];
  setmbk(ctlmb);
  for (usrnum = 0; usrnum < nterms; usrnum++) {
    curusr(usrnum);
#ifdef GCWINNT
    if (usrptr->usrcls > VACANT) {
#else
    if (usrptr->class > VACANT) {
#endif
      if (usrptr->baud > 14400) ctlusr[usrnum].minutes_high++;
      else ctlusr[usrnum].minutes_low++;
      if (ctlusr[usrnum].flags & USRIDLE) {
        prfmsg(IDLEWARN, "1 minute");
        othusn = usrnum;
        injoth();
        clrprf();
      }
    }
  }
  rstmbk();
  rtkick(60, every_minute);
  if (!(ctl_flags & CTLRATES)) {
    initask(check_rates);
    ctl_flags |= CTLRATES;
  }
}

/* Run the two-minute maintenance cycle. */
void every_2minutes(void)
{
  struct message msg;

  initask(check_users);
  if ((config.actcod == NULL && config.demo_days > 14 && ctl_flags & CTLOPEN
       || today() == config.demo_start)
      && !(ctl_flags & CTLNOTIFY)) {
    ctl_flags |= CTLNOTIFY;
#ifdef GCWINNT
    memset(&msg, 0, sizeof(struct message));
#else
    setmem(&msg, sizeof(struct message), 0);
#endif
    msg.forum = 0;
    strcpy(msg.to, "INT:dialsoft@jungle.net");
    stlcpy(msg.from, "Sysop", 30);
    stlcpy(msg.topic, spr("%s: %s", verinfo, bturno), 51);
    msg.flags = NODEL | NOMOD;
    clrprf();
    setmbk(ctlmb);
#ifdef GCWINNT
    prfmsg(SYSINFO, config.demo_days, verinfo, ncdate(today()), prntim(12, now()), bbsttl, bturno,
#else
    prfmsg(SYSINFO, config.demo_days, verinfo, ncdate(today()), fmt_time(12, now()), bbsttl, bturno,
#endif
           company, addres1, addres2, dataph, liveph);
    rstmbk();
    stlcpy(vdatmp, xlttxv(stpans(prfbuf), vdasiz - 1), _txtlen);
    simpsnd(&msg, vdatmp, NULL);
    clrprf();
  }
}

/* Review connected users for line and time limits. */
void check_users(int taskid)
{
#ifdef GCWINNT
  static int channo = 0;  /* Host channel number */
#else
  static int channo;  /* Host channel number */
#endif
  int target;  /* Target of the current action */
  int best;
  int unum;  /* User channel number */
  char *p;
  char *q;

  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (channo < nterms) {
    curusr(channo);
    channo++;
#ifdef GCWINNT
    if (usrptr->usrcls >= BBSPRV && usrptr->usrcls != SUPIPG) {
#else
    if (usrptr->class >= BBSPRV && usrptr->class != SUPIPG) {
#endif
      if (usaptr->userid[0] == '(' && (p = strchr(usaptr->userid, ':')) != NULL) {
        strcpy(vdatmp, p + 1);
        for (q = vdatmp; *q != '\0' && *q != ')'; q++);
        *q = '\0';
        get_times(vdatmp, 0);
        TIMREC->minutes[ctl.yearday] = (int)((usaptr->timtdy + 30L) / 60L);
        for (best = ctl.yearday + 1; best < month_days[ddmon(today())]; best++)
          TIMREC->minutes[best] = 0;
#ifdef GCWINNT
        dfaUpdateDup(NULL);
#else
        dupdbtv(NULL);
#endif
      }
      else if (dthour(now()) == 23 && dtmin(now()) >= 55) {
        get_times(usaptr->userid, 0);
        TIMREC->minutes[ctl.yearday] = (int)((usaptr->timtdy + 30L) / 60L);
        for (best = ctl.yearday + 1; best < month_days[ddmon(today())]; best++)
          TIMREC->minutes[best] = 0;
#ifdef GCWINNT
        dfaUpdateDup(NULL);
#else
        dupdbtv(NULL);
#endif
      }
      if (!(usrptr->flags & MASTER)) {
        if (ctlusr[usrnum].flags & USRBUMP) {
#ifndef GCWINNT
          audit("User disconnected, system full.", 2);
#endif
          byenow(BUMPED);
          ctlusr[usrnum].flags = 0L;
#ifdef GCWINNT
          audit("User disconnected, system full.", 2);
#endif
          return;
        }
        if (ctlusr[usrnum].line_key[0] != '\0' && !haskey(config.line_free_key)
#ifdef GCWINNT
            && dfaAcqEQ(NULL, ctlusr[usrnum].line_key, 0)) {
#else
            && acqbtv(NULL, ctlusr[usrnum].line_key, 0)) {
#endif
          if (!check_keys()) {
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
            if (ctlusr[usrnum].flags & USRIDLE) {
              byenow(IDLE2LNG, LINE->idle_limit);
              audit(spr("Idle disconnect: %d minutes.", LINE->idle_limit), 2);
              return;
            }
            if (ctlusr[usrnum].idle_secs / 60 > LINE->idle_limit - 2) {
              ctlusr[usrnum].flags |= USRIDLE;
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
        if (!check_class()) byenow(PAMSG);
        check_grant(0);
      }
    }
  }
  else {
    *vdatmp = '\0';
    for (unum = 0; unum < nterms; unum++) {
      p = spr("%s,", ctlusr[unum].line_key);
#ifdef GCWINNT
      if (ctlusr[unum].line_key[0] != '\0' && ctlusr[unum].flags & USRINVIS && !samein(p, vdatmp)
          && dfaAcqEQ(NULL, ctlusr[unum].line_key, 0) && LINE->full_percent != 0
          && line_usage(ctlusr[unum].line_key) > LINE->full_percent) {
#else
      if (ctlusr[unum].line_key[0] != '\0' && ctlusr[unum].state & LINECTL && !samein(p, vdatmp)
          && acqbtv(NULL, ctlusr[unum].line_key, 0) && LINE->full_percent != 0
          && line_usage(ctlusr[unum].line_key) >= LINE->full_percent) {
#endif
        strcat(vdatmp, p);
        target = 0;
        for (channo = 0; channo < config.bump_minutes && target != -1; channo++) {
          target = -1;
          best = 0;
          for (usrnum = 0; usrnum < nterms; usrnum++) {
            curusr(usrnum);
            if (sameas(ctlbt->data, ctlusr[usrnum].line_key) && !(ctlusr[usrnum].flags & USRBUMP)
                && ctlusr[usrnum].bump_score > best) {
              best = ctlusr[usrnum].bump_score;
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
            ctlusr[target].flags |= USRBUMP;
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
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
}

/* Recalculate the credit rates for active callers. */
void check_rates(int taskid)
{
#ifdef GCWINNT
  static long keypos = 0;  /* Position in the access key list */
#else
  static long keypos;  /* Position in the access key list */
#endif
  int found;

#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (keypos == 0L) {
    for (usrnum = 0; usrnum < nterms; usrnum++) ctlusr[usrnum].key_rate = 0;
#ifdef GCWINNT
    dfaQueryGE("K_", 0);
    dfaAbsRec(NULL, 0);
#else
    qgebtv("K_", 0);
    gcrbtv(NULL, 0);
#endif
  }
#ifdef GCWINNT
  else dfaGetAbs(NULL, keypos, 0);
#else
  else gabbtv(NULL, keypos, 0);
#endif
  if ((found = sameto("K_", KEYREC->key)) > 0 && KEYREC->credit_rate != 0)
    for (usrnum = 0; usrnum < nterms; usrnum++) {
      curusr(usrnum);
#ifdef GCWINNT
      if (usrptr->usrcls != VACANT && !(usaptr->flags & HASMST)
#else
      if (usrptr->class != VACANT && !(usaptr->flags & HASMST)
#endif
          && KEYREC->hours[daytoday()][dthour(now())] != 'x' && haskey(KEYREC->name))
        ctlusr[usrnum].key_rate += KEYREC->credit_rate;
    }
#ifdef GCWINNT
  if (found != 0 && dfaQueryNX()) keypos = dfaAbs();
#else
  if (found != 0 && qnxbtv()) keypos = absbtv();
#endif
  else {
    keypos = 0L;
    mfytask(taskid, NULL);
    ctl_flags &= ~CTLRATES;
  }
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
}

#ifdef GCWINNT
/* Set up CONTROL's per-line state at login. */
GBOOL user_logon(void)
#else
/* Set up CONTROL's per-line state at login. */
int user_logon(void)
#endif
{
#ifdef GCWINNT
  int host;  /* Host selected for the connection */
#else
  char host[2];  /* Host selected for the connection */
#endif
  int stay;
  char *field;
  struct clstab *class;
  int substt;  /* Input state within the module */

  stay = 0;
  class = usrptr->cltptr;
  if (!(ctl_flags & CTLOPEN)) return (0);
  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  substt = usrptr->substt;
  switch (substt) {
  case -1:
#ifndef GCWINNT
  case 75:
#endif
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
#ifdef GCWINNT
      dfaUpdateDup(NULL);
#else
      dupdbtv(NULL);
#endif
      ctlusr[usrnum].flags &= ~USRRULES;
      usrptr->substt = 0;
    }
    else {
      prfmsg(THERULES);
      stay = 1;
    }
  case 0:
    if (usrptr->substt == 0) {
#ifdef GCWINNT
      if (usrptr->usrcls == SUPLON) {
#else
      if (usrptr->class == SUPLON) {
#endif
        if (!(usaptr->flags & UNDAXS)
            && (haskey(config.protect_key)
                || !(class->flags & DAYEXP) && config.options & OPTPROT)) {
          usaptr->flags |= UNDAXS;
#ifdef GCWINNT
          dfaSetBlk(accbb);
          if (dfaAcqEQ(NULL, usaptr, 0)) dfaUpdate(usaptr);
          dfaRstBlk();
#else
          setbtv(accbb);
          if (acqbtv(NULL, usaptr, 0)) updbtv(usaptr);
          rstbtv();
#endif
          audit("User automatically protected from deletion.", 0);
        }
        if (!(usrptr->flags & MASTER)) {
          if (ctlusr[usrnum].flags & USRRULES) {
            usrptr->substt = THERULES;
            prfmsg(THERULES);
            outprf(usrnum);
            return (1);
          }
          if (ctlusr[usrnum].flags & USRTCPIP && config.ip_field != 0) {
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
            stzcpy(field, tvar_ipaddress(), 30);
          }
#ifdef GCWINNT
          if (ctlusr[usrnum].flags & USRKNOWN && find_ip(&host)) {
#else
          if (ctlusr[usrnum].flags & USRKNOWN && find_ip(host)) {
#endif
            if (IPREC->keys[0][0] != '\0') givkey(usaptr->userid, IPREC->keys[0]);
            if (IPREC->keys[1][0] != '\0') givkey(usaptr->userid, IPREC->keys[1]);
            if (IPREC->keys[2][0] != '\0') givkey(usaptr->userid, IPREC->keys[2]);
            if (!haskey(IPREC->ignore_key)
                && (IPREC->start_class[0] == '\0' || sameas(IPREC->start_class, usaptr->curcls))
                && fndcls(IPREC->give_class) != NULL) {
              swtcls(usaptr, IPREC->flags & IPPERM, IPREC->give_class, 0, 0);
              ctlusr[usrnum].flags |= USRIPCLS;
              if (fndcls(IPREC->perm_class) != NULL)
                stzcpy(usaptr->prmcls, IPREC->perm_class, KEYSIZ);
            }
            if (IPREC->flags & IPINVIS) usrptr->flags |= INVISB;
            audit("IP Control active on this channel.", 0);
          }
#ifdef GCWINNT
          dfaSetBlk(ctlbt);
#else
          setbtv(ctlbt);
#endif
          check_grant(0);
#ifdef GCWINNT
          dfaRstBlk();
#else
          rstbtv();
#endif
        }
      }
#ifdef GCWINNT
      if ((usrptr->usrcls == SUPLON && config.options & OPTADON
           || usrptr->usrcls == SUPLOF && config.options & OPTADOFF)
#else
      if ((usrptr->class == SUPLON && config.options & OPTADON
           || usrptr->class == SUPLOF && config.options & OPTADOFF)
#endif
          && show_ad())
        stay = 1;
    }
#ifdef GCWINNT
    break;
  case 75:
    stay = 1;
#endif
    break;
  case 76:
    prfmsg(DONEAD);
  }
  outprf(usrnum);
  return (stay);
}

#ifdef GCWINNT
/* Dispatch the caller's reply according to the current menu state. */
GBOOL user_input(void)
#else
/* Dispatch the caller's reply according to the current menu state. */
int user_input(void)
#endif
{
  char *p;
  char *start;
  char *next;
  int first, last;
#ifndef GCWINNT
  int substt;  /* Input state within the module */
  int state;  /* Current processing state */
#endif

  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (margc > 0 && (sameas("x", margv[0]) || sameas("exit", margv[0]))) {
    clrxrf();
#ifdef GCWINNT
    switch (usrptr->substt) {
#else
    substt = usrptr->substt;
    switch (substt) {
#endif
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
      main_prompt();
    }
#ifndef GCWINNT
    outprf(usrnum);
    return (1);
#endif
  }
#ifdef GCWINNT
  else {
    do {
      bgncnc();
      switch (usrptr->substt) {
      case 0:
        cncchr();
        if (!(ctl_flags & CTLOPEN)) prfmsg(REGNOW);
        else if (ctl_flags & CTLDEMO) prfmsg(ISDEMO, config.demo_days);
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
#else
  do {
    bgncnc();
    state = usrptr->substt;
    switch (state) {
    case 0:
      cncchr();
      if (!(ctl_flags & CTLOPEN)) prfmsg(REGNOW);
      else if (ctl_flags & CTLDEMO) prfmsg(ISDEMO, config.demo_days);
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
#endif
        cncall();
#ifdef GCWINNT
        end_cycle();
        break;
      case MAINPRM1:
        if (sameas(margv[0], "config")) {
          cncall();
          edit_main();
        }
        else if (ctl_flags & CTLOPEN) main_menu();
        else {
          cncall();
          prfmsg(REGNOW);
          main_prompt();
        }
        break;
      case CLSNAME:
        if (margc == 0) prfmsg(CLSNAME);
        else if (sameas(nxtcmd, "?")) list_records();
        else edit_class(0);
        break;
      case LINNAME:
        if (margc == 0) prfmsg(LINNAME);
        else if (sameas(nxtcmd, "?")) list_records();
        else edit_line(0);
        break;
      case TCPNAME:
        if (margc == 0) prfmsg(TCPNAME);
        else if (sameas(nxtcmd, "?")) list_records();
        else edit_ip(0);
        break;
      case KEYNAME:
        if (margc == 0) prfmsg(KEYNAME);
        else if (sameas(nxtcmd, "?")) list_records();
        else edit_key(0);
        break;
      case GNTNAME:
        if (margc == 0) prfmsg(GNTNAME);
        else if (sameas(nxtcmd, "?")) list_records();
        else edit_grant(0);
        break;
      case LCKNAME:
        if (margc == 0) prfmsg(LCKNAME);
        else if (sameas(nxtcmd, "?")) list_records();
        else edit_lock(0);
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
              if (verify_line(3, vda->text) == VFYREJ) {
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
          main_prompt();
        }
#else
        edit_main();
      }
      else if (ctl_flags & CTLOPEN) main_menu();
      else {
#endif
        cncall();
#ifdef GCWINNT
        break;
      case DCLSNAME:
      case DLINNAME:
      case DTCPNAME:
      case DKEYNAME:
      case DGNTNAME:
      case DLCKNAME:
        if (margc == 0) prfmsg(usrptr->substt);
        else if (sameas(nxtcmd, "?")) list_records();
#else
        prfmsg(REGNOW);
        main_prompt();
      }
      break;
    case CLSNAME:
      if (margc == 0) prfmsg(CLSNAME);
      else if (sameas(nxtcmd, "?")) list_records();
      else edit_class(0);
      break;
    case LINNAME:
      if (margc == 0) prfmsg(LINNAME);
      else if (sameas(nxtcmd, "?")) list_records();
      else edit_line(0);
      break;
    case TCPNAME:
      if (margc == 0) prfmsg(TCPNAME);
      else if (sameas(nxtcmd, "?")) list_records();
      else edit_ip(0);
      break;
    case KEYNAME:
      if (margc == 0) prfmsg(KEYNAME);
      else if (sameas(nxtcmd, "?")) list_records();
      else edit_key(0);
      break;
    case GNTNAME:
      if (margc == 0) prfmsg(GNTNAME);
      else if (sameas(nxtcmd, "?")) list_records();
      else edit_grant(0);
      break;
    case LCKNAME:
      if (margc == 0) prfmsg(LCKNAME);
      else if (sameas(nxtcmd, "?")) list_records();
      else edit_lock(0);
      break;
    case BUSYWCH:
    case NORMWCH:
    case NANSWCH:
      if (margc == 0) prfmsg(usrptr->substt);
      else if (sameas(nxtcmd, "?")) list_records();
      else {
        if (sameas(nxtcmd, "!")) sprintf(LINE->channels, "0-%02X", nterms - 1);
#endif
        else {
#ifdef GCWINNT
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
            main_prompt();
          }
          else {
            prfmsg(REMABTD);
            main_prompt();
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
#else
          stzcpy(vda->text, cncall(), 77);
          if (!acqbtv(vdatmp, spr("L_%s", vda->text), 0)) {
            if (verify_line(3, vda->text) == VFYREJ) {
              prfmsg(BUSYBAD);
              prfmsg(usrptr->substt);
#endif
              break;
            }
#ifdef GCWINNT
            strcpy(vda->key, strupr(vda->answers));
          }
          if (strchr(vda->key, '\\') == NULL) strcpy(vda->key, spr(".\\DIALCTRL\\%s", vda->key));
          switch (usrptr->substt) {
          case SCHFNAME:
            dfaSetBlk(accbb);
            dfaQueryGE("", 0);
            dfaAbsRec(&vda->acct, 0);
            vda->position = 0L;
            if ((vda->fp = fopen(vda->key, "wt")) == NULL) main_prompt();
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
            prfmsg(EXPHDR);
            if ((vda->fp = fopen(vda->key, "wt")) == NULL) main_prompt();
            else start_cycle(EXPHDR);
            break;
          case DUPFNAME:
            usrptr->substt = DUPHDR;
            dfaSetBlk(accbb);
            dfaQueryGE("", 0);
            dfaAbsRec(&vda->acct, 0);
            vda->position = 0L;
            if ((vda->fp = fopen(vda->key, "wt")) == NULL) main_prompt();
            else {
              prfmsg(DUP101, verinfo, ncdate(today()), prntim(12, now()));
              file_output(vda->fp);
              start_cycle(DUPHDR);
            }
            prfmsg(DUPHDR);
#else
            stzcpy(LINE->channels, vda->text, 77);
#endif
          }
        }
#ifdef GCWINNT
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
#else
        othusn = usrnum;
        next = LINE->channels;
        while (*next != '\0') {
          for (start = next; *next != '\0' && *next != ','; next++);
          if (*next != '\0') {
            *next = '\0';
            next++;
#endif
          }
#ifdef GCWINNT
          if (*p == '\0') {
            stzcpy(vda->key, "ACCOUNTS.TXT", 256);
            usrptr->substt = EXPFNAME;
            prfmsg(EXPFNAME, vda->key);
          }
#else
          if (strchr(start, '-') != NULL) sscanf(start, "%X-%X", &first, &last);
#endif
          else {
#ifdef GCWINNT
            prfmsg(EXPBAD);
            prfmsg(EXPWHAT, config.dup_fields);
#else
            sscanf(start, "%X", &first);
            last = first;
          }
          for (; first <= last; first++) {
            if ((usrnum = usridx(first)) != -1) {
              curusr(usrnum);
              if (usrnum == nterms - 1) prfmsg(BUSYCON);
              else if (user[othusn].substt == BUSYWCH) {
                rsmodes[usrnum] = 'B';
                if (usrptr->class >= BBSPRV) {
                  if (usrnum == othusn) prfmsg(BUSYIGN);
                  else byenow(NOMSG);
                  prfmlt(BUSYLIN);
                }
                else {
                  prfmsg(BUSYNUS);
                  rstchn();
                }
              }
              else if (user[othusn].substt == NANSWCH) {
                rsmodes[usrnum] = 'N';
                if (usrptr->class >= BBSPRV) {
                  if (usrnum == othusn) prfmsg(NANSIGN);
                  else byenow(NOMSG);
                  prfmlt(NANSLIN);
                }
                else {
                  prfmsg(NANSNUS);
                  rstchn();
                }
              }
              else if (user[othusn].substt == NORMWCH) {
                prfmlt(SETNORM);
                rsmodes[usrnum] = 0;
                if (usrptr->class == VACANT) rstchn();
              }
            }
            else prfmlt(BUSYINV);
            outmlt(othusn);
            clrmlt();
#endif
          }
        }
#ifdef GCWINNT
        break;
#else
        curusr(othusn);
        main_prompt();
#endif
      }
#ifdef GCWINNT
    } while (!endcnc());
  }
#else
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
        if (agebtv(vdatmp, vda->text, 0) && sameto(vda->key, vdatmp)) {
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
          if (acqbtv(NULL, vda->text, 0)) {
            delbtv();
            if (usrptr->substt == DLCKSURE && acqbtv(NULL, spr("T_%s", &vdatmp[2]), 0)) {
              TIMREC->bad_passwords = 0;
              dupdbtv(NULL);
            }
          }
          prfmsg(usrptr->substt + 1);
        }
        else prfmsg(REMABTD);
        main_prompt();
      }
      cncall();
      break;
    case DUPFNAME:
    case SCHFNAME:
    case EXPFNAME:
      if (sameas(nxtcmd, "?")) prfmsg(usrptr->substt, vda->key);
      else {
        stzcpy(vda->answers, cncall(), 66);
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
          setbtv(accbb);
          qgebtv("", 0);
          gcrbtv(&vda->acct, 0);
          vda->position = 0L;
          if ((vda->fp = fopen(vda->key, "wt")) == NULL) main_prompt();
          else {
            prfmsg(SCH100, verinfo, ncdate(today()), fmt_time(12, now()), vda->text);
            file_output(vda->fp);
            start_cycle(SCHHDR);
          }
          prfmsg(SCHHDR);
          break;
        case EXPFNAME:
          setbtv(accbb);
          qgebtv("", 0);
          gcrbtv(&vda->acct, 0);
          vda->position = 0L;
          if ((vda->fp = fopen(vda->key, "wt")) == NULL) main_prompt();
          else {
            start_cycle(EXPHDR);
            prfmsg(EXPHDR);
          }
          break;
        case DUPFNAME:
          usrptr->substt = DUPHDR;
          setbtv(accbb);
          qgebtv("", 0);
          gcrbtv(&vda->acct, 0);
          vda->position = 0L;
          if ((vda->fp = fopen(vda->key, "wt")) == NULL) main_prompt();
          else {
            prfmsg(DUP101, verinfo, ncdate(today()), fmt_time(12, now()));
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
        stzcpy(vda->key, "DIALCTRL.SEA", 66);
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
          stzcpy(vda->key, "ACCOUNTS.TXT", 66);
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
#endif
  outprf(usrnum);
  return (1);
}

/* Release the line state when the caller disconnects. */
void user_hangup(void)
{
  int i;

#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  get_times(usaptr->userid, 0);
  TIMREC->minutes[ctl.yearday] = (int)((usaptr->timtdy + 30L) / 60L);
  for (i = ctl.yearday + 1; month_days[ddmon(today())] > i; i++) TIMREC->minutes[i] = 0;
  TIMREC->total_mail = 0L;
#ifdef GCWINNT
  dfaUpdateDup(NULL);
#else
  dupdbtv(NULL);
#endif
  if (ctlusr[usrnum].flags & USRLOG) {
    fprintf(ctlusr[usrnum].log, "\n\n%s - %s: *** USER LOGGED OFF ***\n\n", ncdate(today()),
#ifdef GCWINNT
            prntim(12, now()));
#else
            fmt_time(12, now()));
#endif
    fclose(ctlusr[usrnum].log);
  }
#ifdef GCWINNT
  if (dfaAcqEQ(NULL, ctlusr[usrnum].line_key, 0)) {
#else
  if (acqbtv(NULL, ctlusr[usrnum].line_key, 0)) {
#endif
    if (LINE->give_keys[0][0] != '\0') rmvkey(usaptr->userid, LINE->give_keys);
    if (LINE->give_keys[1][0] != '\0') rmvkey(usaptr->userid, LINE->give_keys[1]);
    if (LINE->give_keys[2][0] != '\0') rmvkey(usaptr->userid, LINE->give_keys[2]);
  }
  if (ctlusr[usrnum].flags & USRKNOWN && find_ip(&i)) {
    if (ctlusr[usrnum].flags & USRIPCLS) swtcls(usaptr, 0, usaptr->prmcls, 3, usaptr->daystt);
    if (IPREC->keys[0][0] != '\0') rmvkey(usaptr->userid, IPREC->keys);
    if (IPREC->keys[1][0] != '\0') rmvkey(usaptr->userid, IPREC->keys[1]);
    if (IPREC->keys[2][0] != '\0') rmvkey(usaptr->userid, IPREC->keys[2]);
  }
  check_grant(1);
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
  ctlusr[usrnum].flags = 0L;
  ctlusr[usrnum].bump_score = 0;
}

/* Run the daily maintenance callback. */
void midnight(void)
{
  long minutes;
  int i;
  FILE *fp;  /* Open file stream */

  setmbk(ctlmb);
  if ((fp = fopen("DIALCTRL\\CLSSTATS.TXT", "at")) != NULL) {
    clrprf();
#ifdef GCWINNT
    prfmsg(CLS100, ncdate(today()), prntim(12, now()));
#else
    prfmsg(CLS100, ncdate(today()), fmt_time(12, now()));
#endif
    for (clsptr = clshead; clsptr != NULL; clsptr = clsptr->next) {
      if (!(clsptr->flags & HASCRD) || !(clsptr->flags & NOCRED)) {
#ifdef GCWINNT
        minutes = (24L * clsptr->seconds + dtrack / 2) / dtrack;
#else
        minutes = (24L * clsptr->seconds + ((unsigned)dtrack >> 1)) / dtrack;
#endif
        minutes = (minutes / (clsptr->users > 0 ? clsptr->users : 1) + 30L) / 60L;
        prfmsg(CLS200, clsptr, l2as((clsptr->seconds + 1800L) / 3600L),
#ifdef GCWINNT
               l2as((24L * ((clsptr->seconds + 1800L) / 3600L) + dtrack / 2) / dtrack),
#else
               l2as((24L * ((clsptr->seconds + 1800L) / 3600L) + ((unsigned)dtrack >> 1)) / dtrack),
#endif
               clsptr->users, l2as(minutes));
      }
    }
    prfmsg(CLS300, ctl.signups);
    file_output(fp);
    fclose(fp);
  }
  if ((fp = fopen("DIALCTRL\\MODSTATS.TXT", "at")) != NULL) {
    clrprf();
#ifdef GCWINNT
    prfmsg(MOD100, ncdate(today()), prntim(12, now()));
#else
    prfmsg(MOD100, ncdate(today()), fmt_time(12, now()));
#endif
    for (i = 0; i < nmods; i++) {
      prfmsg(MOD200, module[i], l2as((mdstats[i].seconds + 1800L) / 3600L), l2as(mdstats[i].creds));
    }
    prfmsg(MOD300);
    file_output(fp);
    fclose(fp);
  }
  rstmbk();
}

/* Remove CONTROL data for a deleted account. */
void delete_user(char *userid)
{
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
  if (dfaAcqEQ(NULL, spr("U_%s", userid), 0)) dfaDelete();
  if (dfaAcqEQ(NULL, spr("T_%s", userid), 0)) dfaDelete();
  dfaRstBlk();
#else
  setbtv(ctlbt);
  if (acqbtv(NULL, spr("U_%s", userid), 0)) delbtv();
  if (acqbtv(NULL, spr("T_%s", userid), 0)) delbtv();
  rstbtv();
#endif
}

#ifdef GCWINNT
void shut_down(void)
#else
/* Close the module's files when the host shuts down. */
void shutdown(void)
#endif
{
  int msgnum;
  FILE *fp;  /* Open file stream */

  setmbk(ctlmb);
#ifdef GCWINNT
  if ((fp = fopen(spr("DIALCTRL\\%s.LOG", prndat(4, today(), '-')), "at")) != NULL) {
#else
  if ((fp = fopen(spr("DIALCTRL\\%s.LOG", fmt_date(4, today(), '-')), "at")) != NULL) {
#endif
    clrprf();
#ifdef GCWINNT
    prfmsg(SHTDWN10, ncdate(today()), prntim(12, now()));
#else
    prfmsg(SHTDWN10, ncdate(today()), fmt_time(12, now()));
#endif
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
#ifdef GCWINNT
  dfaClose(ctlbt);
#else
  clsbtv(ctlbt);
#endif
  clsmsg(ctlmb);
}

/* Recognize CONTROL commands typed outside the module. */
int global_command(void)
{
  int i;
  char *userid;  /* Account identifier */

  ctlusr[usrnum].idle_secs = 0;
  ctlusr[usrnum].flags &= ~USRIDLE;
  if (ctlusr[usrnum].flags & USRPOLL) {
    if (ctlusr[usrnum].flags & USRNOINJ) usrptr->flags &= ~NOINJO;
    ctlusr[usrnum].flags &= ~USRPOLL;
    stop_polling(usrnum);
  }
  if (margc == 0 || !(ctl_flags & CTLOPEN)) return (0);
  setmbk(ctlmb);
  if (ctlusr[usrnum].flags & USRLOG) {
    rstrin();
    if (inplen > 1 || config.options & OPTSINGLE) {
#ifdef GCWINNT
      fprintf(ctlusr[usrnum].log, "%s: %s\n", prntim(12, now()), input);
#else
      fprintf(ctlusr[usrnum].log, "%s: %s\n", fmt_time(12, now()), input);
#endif
    }
    parsin();
  }
#ifdef GCWINNT
  ctlusr[usrnum].input_count += inplen + config.enter_limit;
#else
  ctlusr[usrnum].input_count += config.enter_limit + inplen;
#endif
  if (config.input_limit != 0 && ctlusr[usrnum].input_count > config.input_limit
      && !haskey(config.master_key)) {
    if (!(ctlusr[usrnum].flags & USRBUMP)) {
      switch (config.input_punish) {
      case 1:
        usaptr->flags |= SUSPEN;
        sprintf(vdatmp, "User suspended for input bombing!\nInput flood count=%d\nInput=%s",
                ctlusr[usrnum].input_count, input);
        audit(vdatmp, 2);
        break;
      case 0:
        sprintf(vdatmp, "User disconnected for input bombing!\nInput flood count=%d\nInput=%s",
                ctlusr[usrnum].input_count, input);
        audit(vdatmp, 2);
        break;
      case 2:
        lock_user(config.lockout_len, getmsg(IBOMBRSN), 1);
        sprintf(vdatmp,
                "User locked out for input bombing until %s - %s!\nInput flood count=%d\nInput=%s",
                ncdate(LOCK->expire_date), nctime(LOCK->expire_time), ctlusr[usrnum].input_count,
                input);
        audit(vdatmp, 2);
      }
    }
    byenow(IMORON);
    ctlusr[usrnum].flags |= USRBUMP;
    return (-1);
  }
  if (sameas("/p", margv[0]) && margc > 1 && !sameas(margv[1], "ok") && !sameas(margv[1], "off")
      && !sameas(margv[1], "on")) {
    if (ctlusr[usrnum].flags & USRNOPAGE) {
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
    if (config.page_limit != 0 && ++ctlusr[usrnum].page_count > config.page_limit
        && !haskey(config.master_key)) {
      rstrin();
      if (strlen(input) > 100) input[99] = '\0';
      switch (config.page_punish) {
      case 3:
        ctlusr[usrnum].flags |= USRNOPAGE;
        sprintf(vdatmp, "User is /P bombing!\n/P's sent: %d\nInput=%s", ctlusr[usrnum].page_count,
                input);
        audit(vdatmp, 2);
        return (1);
      case 1:
        usaptr->flags |= SUSPEN;
        sprintf(vdatmp, "User suspended for /P bombing!\n/P's sent: %d\nInput=%s",
                ctlusr[usrnum].page_count, input);
        audit(vdatmp, 2);
        break;
      case 0:
        sprintf(vdatmp, "User disconnected for /P bombing!\n/P's sent: %d\nInput=%s",
                ctlusr[usrnum].page_count, input);
        audit(vdatmp, 2);
        break;
      case 2:
        lock_user(config.lockout_len, getmsg(PBOMBRSN), 1);
        sprintf(vdatmp, "User locked out for /P bombing until %s - %s!\n/P's sent: %d\nInput=%s",
                ncdate(LOCK->expire_date), nctime(LOCK->expire_time), ctlusr[usrnum].page_count,
                input);
        audit(vdatmp, 2);
      }
      byenow(MORON);
      return (-1);
    }
#ifdef GCWINNT
    return (0);
#endif
  }
  else {
    if (sameas(margv[0], config.class_cmd) && margc == 1 && haskey(config.class_key)) {
#ifdef GCWINNT
      dfaSetBlk(ctlbt);
      if (dfaAcqGE(NULL, "C_", 0) && sameto("C_", ctlbt->data)) {
#else
      setbtv(ctlbt);
      if (agebtv(NULL, "C_", 0) && sameto("C_", ctlbt->data)) {
#endif
        ctlusr[usrnum].position = 0L;
        begin_polling(usrnum, poll_classes);
      }
      else prfmsg(NOCLSS);
      outprf(usrnum);
      return (-1);
    }
    if (sameas(margv[0], config.line_cmd) && margc == 1 && haskey(config.line_key)) {
#ifdef GCWINNT
      dfaSetBlk(ctlbt);
      if (dfaAcqGE(NULL, "L_", 0) && sameto("L_", ctlbt->data)) {
#else
      setbtv(ctlbt);
      if (agebtv(NULL, "L_", 0) && sameto("L_", ctlbt->data)) {
#endif
        ctlusr[usrnum].position = 0L;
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
#ifdef GCWINNT
        if (usrptr->usrcls > SUPIPG && (!(usrptr->flags & INVISB) || i == 93)) {
#else
        if (usrptr->class > SUPIPG && (!(usrptr->flags & INVISB) || i == 93)) {
#endif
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
      ctlusr[usrnum].position = 0L;
      ctlusr[usrnum].message = BAUDHDR;
      if (margc > 1) sscanf(margv[1], "%x", &ctlusr[usrnum].target);
      else ctlusr[usrnum].target = -1;
      begin_polling(usrnum, poll_baud);
      return (-1);
    }
    if (sameas(margv[0], config.baud2_cmd) && haskey(config.baud2_key)) {
      ctlusr[usrnum].position = 0L;
      ctlusr[usrnum].message = BAUDHDR2;
      if (margc > 1) sscanf(margv[1], "%x", &ctlusr[usrnum].target);
      else ctlusr[usrnum].target = -1;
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
          if (sameto(margv[margc - 1], month_names[i])) {
            *margn[margc - 2] = '\0';
            break;
          }
        }
#ifdef GCWINNT
        if (margc == 2) userid = usaptr->userid;
        else userid = margv[1];
#else
        userid = margc == 2 ? usaptr->userid : margv[1];
#endif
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
    if (sameas(margv[0], config.mail_cmd) && haskey(config.mail_key)) {
      rstrin();
      input[100] = '\0';
#ifdef GCWINNT
      dfaSetBlk(ctlbt);
#else
      setbtv(ctlbt);
#endif
      userid = spr("T_%s", margc > 1 ? margv[1] : usaptr->userid);
#ifdef GCWINNT
      if (dfaAcqGE(NULL, userid, 0) && sameto(userid, ctlbt->data)) {
#else
      if (agebtv(NULL, userid, 0) && sameto(userid, ctlbt->data)) {
#endif
        if (sameas(usaptr->userid, TIMREC->userid)) {
          prfmsg(MAILST1, edit_number(TIMREC->total_mail), edit_number(TIMREC->new_mail),
                 TIMREC->start_date != 0 ? ncdate(TIMREC->start_date) : "???");
        }
        else if (haskey(config.master_key) && margc > 1) {
          prfmsg(MAILST3, TIMREC->userid, edit_number(TIMREC->total_mail),
                 edit_number(TIMREC->new_mail),
                 TIMREC->start_date != 0 ? ncdate(TIMREC->start_date) : "???");
        }
        else prfmsg(MAILST2, TIMREC->userid, edit_number(TIMREC->total_mail));
      }
      else prfmsg(NOSUCHUS);
#ifdef GCWINNT
      dfaRstBlk();
#else
      rstbtv();
#endif
      outprf(usrnum);
      return (1);
    }
    rstmbk();
  }
  return (0);
}

/* Collect connection speed statistics. */
void poll_baud(void)
{
  int count;

  if (btuoba(usrnum) < outbsz - 512) return;
  setmbk(ctlmb);
  count = 0;
  othusn = usrnum;
  if (ctlusr[othusn].position == 0L) {
    prfmsg(ctlusr[othusn].message);
    if (!(usrptr->flags & NOINJO)) {
      usrptr->flags |= NOINJO;
      ctlusr[usrnum].flags |= USRNOINJ;
    }
    ctlusr[usrnum].flags |= USRPOLL;
  }
  while (ctlusr[othusn].position < nterms && count < 5) {
    if (ctlusr[othusn].target == -1
        || ctlusr[othusn].target == channel[(int)ctlusr[othusn].position]) {
      usrnum = (int)ctlusr[othusn].position;
      prfmsg(ctlusr[othusn].message + 1);
      outprf(othusn);
      clrprf();
    }
    ctlusr[othusn].position++;
    count++;
  }
  curusr(othusn);
  if ((int)ctlusr[usrnum].position == nterms) end_poll(ctlusr[usrnum].message + 2);
  else outprf(usrnum);
}

/* Collect usage by account class. */
void poll_classes(void)
{
  int locked;
  int online;

  if (btuoba(usrnum) < outbsz - 512) return;
  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (ctlusr[usrnum].position == 0L) {
    prfmsg(LOCKHDR);
#ifdef GCWINNT
    dfaQueryGE("C_", 0);
    dfaAbsRec(NULL, 0);
#else
    qgebtv("C_", 0);
    gcrbtv(NULL, 0);
#endif
    if (!(usrptr->flags & NOINJO)) {
      usrptr->flags |= NOINJO;
      ctlusr[usrnum].flags |= USRNOINJ;
    }
    ctlusr[usrnum].flags |= USRPOLL;
  }
#ifdef GCWINNT
  else dfaGetAbs(NULL, ctlusr[usrnum].position, 0);
  if (sameto("C_", ctlbt->data)) {
    locked = CLASS->hours[daytoday()][dthour(now())] == 'x';
    online = 0;
    for (othusn = 0; othusn < nterms; othusn++) {
      othuap = uacoff(othusn);
      if (sameas(CLASS->name, othuap->curcls)) online++;
    }
    prfmsg(LOCKLIN, CLASS->name, CLASS->locked_limit, CLASS->unlocked_limit, CLASS->full_limit,
           online, locked ? "Locked" : "Un-Locked");
    if (dfaQueryNX()) {
      ctlusr[usrnum].position = dfaAbs();
      outprf(usrnum);
      return;
    }
#else
  else gabbtv(NULL, ctlusr[usrnum].position, 0);
  if (!sameto("C_", ctlbt->data)) {
    end_poll(LOCKFTR);
    return;
#endif
  }
#ifdef GCWINNT
  end_poll(LOCKFTR);
#else
  locked = CLASS->hours[daytoday()][dthour(now())] == 'x' ? 1 : 0;
  online = 0;
  for (othusn = 0; othusn < nterms; othusn++) {
    othuap = uacoff(othusn);
    if (sameas(CLASS->name, othuap->curcls)) online++;
  }
  prfmsg(LOCKLIN, CLASS->name, CLASS->locked_limit, CLASS->unlocked_limit, CLASS->full_limit,
         online, locked ? "Locked" : "Un-Locked");
  if (qnxbtv()) {
    ctlusr[usrnum].position = absbtv();
    outprf(usrnum);
  }
  else end_poll(LOCKFTR);
#endif
}

/* Collect usage by connection line. */
void poll_lines(void)
{
#ifndef GCWINNT
  int usage;

#endif
  if (btuoba(usrnum) < outbsz - 512) return;
  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (ctlusr[usrnum].position == 0L) {
    prfmsg(LINEHDR);
#ifdef GCWINNT
    dfaQueryGE("L_", 0);
    dfaAbsRec(NULL, 0);
#else
    qgebtv("L_", 0);
    gcrbtv(NULL, 0);
#endif
    if (!(usrptr->flags & NOINJO)) {
      usrptr->flags |= NOINJO;
      ctlusr[usrnum].flags |= USRNOINJ;
    }
    ctlusr[usrnum].flags |= USRPOLL;
  }
#ifdef GCWINNT
  else dfaGetAbs(NULL, ctlusr[usrnum].position, 0);
  if (sameto("L_", ctlbt->data)) {
    prfmsg(LINELIN, LINE->name, ctl.in_use, ctl.lines, line_usage(ctlbt->data));
    if (dfaQueryNX()) {
      ctlusr[usrnum].position = dfaAbs();
      outprf(usrnum);
      return;
    }
    prfmsg(LINEFTRA, ctl.in_use, ctl.lines, line_usage("*"));
#else
  else gabbtv(NULL, ctlusr[usrnum].position, 0);
  if (!sameto("L_", ctlbt->data)) {
    end_poll(LINEFTR);
    return;
#endif
  }
#ifdef GCWINNT
  end_poll(LINEFTR);
#else
  usage = line_usage(ctlbt->data);
  prfmsg(LINELIN, LINE->name, ctl.in_use, ctl.lines, usage);
  if (qnxbtv()) {
    ctlusr[usrnum].position = absbtv();
    outprf(usrnum);
  }
  else {
    usage = line_usage("*");
    prfmsg(LINEFTRA, ctl.in_use, ctl.lines, usage);
    end_poll(LINEFTR);
  }
#endif
}

/* Finish the current statistics poll. */
void end_poll(int msgnum)
{
  prfmsg(msgnum);
  stop_polling(usrnum);
  if (ctlusr[usrnum].flags & USRNOINJ) usrptr->flags &= ~NOINJO;
  ctlusr[usrnum].flags &= ~USRPOLL;
  if (usrptr->state == ctl.state) main_prompt();
  outprf(usrnum);
}

/* Display the menu for the current input state. */
void show_menu(void)
{
  prfmsg(MAIN14);
  if (ctl_flags & CTLUPD) {
    ctl_flags &= ~CTLUPD;
    prfmsg(UPDNOTE2);
  }
  prfmsg(MAINPRM1, verinfo);
}

/* Prompt the caller for a CONTROL menu selection. */
void main_prompt(void)
{
  condex();
  usrptr->state = ctl.state;
  usrptr->substt = MAINPRM1;
  prfmsg(MAINPRM1, verinfo);
}

/* Dispatch the caller's main menu selection. */
void main_menu(void)
{
  if (margc == 0) {
#ifdef GCWINNT
    if (usrptr->flags & INJOIP) {
      main_prompt();
      return;
    }
    show_menu();
#else
    if (usrptr->flags & INJOIP) main_prompt();
    else show_menu();
#endif
    return;
  }
  switch (cncchr()) {
  case 'A':
    switch (cncchr()) {
    case 'C':
      edit_class(1);
      break;
    case 'L':
      edit_line(1);
      break;
    case 'K':
      edit_key(1);
      break;
    case 'T':
      edit_ip(1);
      break;
    case 'G':
      edit_grant(1);
      break;
    case 'U':
      edit_lock(1);
      break;
    default:
      prfmsg(NOSUCH);
      main_prompt();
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
#ifdef GCWINNT
      stzcpy(vda->key, "DIALCTRL.DUP", 256);
#else
      stzcpy(vda->key, "DIALCTRL.DUP", 66);
#endif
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
    edit_commands();
    cncall();
    break;
  case 'I':
    prfmsg(INFORM);
    main_prompt();
    break;
  case 'K':
    edit_words();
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
      edit_spy();
      return;
    }
    vda->key[0] = '\0';
    vda->parent = 0;
    list_records();
    break;
  case 'N':
    edit_newuser();
    cncall();
    break;
  case 'P':
    edit_pseudo();
    cncall();
    break;
  case 'R':
    if (cncchr() == 'A') edit_guest();
    else edit_rodent();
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
#ifdef GCWINNT
    if (dfaQueryGE("L_", 0)) {
      dfaAbsRec(NULL, 0);
#else
    if (qgebtv("L_", 0)) {
      gcrbtv(NULL, 0);
#endif
      if (sameto("L_", ctlbt->data)) {
        start_cycle(LINHDR);
        return;
      }
    }
    prfmsg(NOLINS);
    cncall();
    main_prompt();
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
#ifdef GCWINNT
      if ((vda->fp = fopen(spr("DIALCTRL\\%s.LOG", prndat(4, today(), '-')), "rt")) != NULL) {
#else
      if ((vda->fp = fopen(spr("DIALCTRL\\%s.LOG", fmt_date(4, today(), '-')), "rt")) != NULL) {
#endif
        prfmsg(VIEWLOG);
        start_cycle(VIEWLOG);
      }
      else {
        prfmsg(LOGNFND);
        main_prompt();
      }
      cncall();
      return;
    }
#ifdef GCWINNT
    memset(ctlbt->data, 0, RECSIZ);
    if (dfaAcqEQ(NULL, vda->key, 0)) stzcpy(vda->answers, NOTE->text, 881);
#else
    setmem(ctlbt->data, DATSIZ, 0);
    if (acqbtv(NULL, vda->key, 0)) stzcpy(vda->answers, NOTE->text, 881);
#endif
    else vda->answers[0] = '\0';
    stzcpy(vda->text, spr("Editing Variable: DIA_%s", &vda->key[2]), 51);
    (*bgnedt)(801, vda->answers, 51, vda->text, save_note, 64);
    break;
  case '?':
    show_menu();
    cncall();
    break;
  default:
    prfmsg(NOSUCH);
    cncall();
    main_prompt();
  }
}

/* Test whether the selected entry falls within the current scope. */
int in_scope(int host)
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
void define_line(void)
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
          if (ctlusr[unum].line_key[0] != '\0') {
            prfmsg(LINEDEFD, channel, &ctlusr[unum].line_key[2]);
          }
          else {
            prfmsg(LINEINST, channel, &ctlusr[unum].line_key[2]);
            stzcpy(ctlusr[unum].line_key, ctlbt->data, 20);
            ctlusr[unum].line_rate = LINE->credit_rate;
            if (LINE->flags & LINFULL) {
              ctl.controlled++;
              ctlusr[unum].state |= LINECTL;
            }
            if (!(LINE->flags & LINCLASS)) ctlusr[unum].state &= ~LINECLS;
          }
        }
        else prfmsg(INVLLINE, channel);
      }
    }
  }
  else prfmsg(LININAC);
  prfmsg(ENDLIN);
}

/* Build the file name for the session log. */
char *spy_filename(char *userid)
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
int count_matches(char *text, char *words)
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
int load_account(void)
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
#ifdef GCWINNT
  dfaSetBlk(accbb);
  if (dfaAcqEQ(usaptr, input, 0) && !(usaptr->flags & DELTAG)) {
#else
  setbtv(accbb);
  if (acqbtv(usaptr, input, 0) && !(usaptr->flags & DELTAG)) {
#endif
    if ((usrptr->cltptr = fndcls(usaptr->curcls)) == NULL) {
      delacct(usaptr->userid);
#ifndef GCWINNT
      setmem(usaptr, sizeof(struct usracc), 0);
      usaptr->ansifl = ansi;
      rstbtv();
      return (0);
#endif
    }
#ifdef GCWINNT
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
#else
    loadkeys(usaptr->curcls);
    btutsw(usrnum, usaptr->scnwid);
    if (usaptr->scnbrk == 0) usaptr->scnbrk = 24;
    if (!(usaptr->ansifl & 2)) {
      accacct(usaptr, -1);
      usaptr->ansifl = ansi;
      accacct(usaptr, 1);
#endif
    }
#ifndef GCWINNT
    stansi();
    rstrxf();
    rstbtv();
    return (1);
#endif
  }
#ifdef GCWINNT
  memset(usaptr, 0, sizeof(struct usracc));
#else
  setmem(usaptr, sizeof(struct usracc), 0);
#endif
  usaptr->ansifl = ansi;
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
  return (0);
}

/* Display records matching the current selection. */
void list_records(void)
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
#ifdef GCWINNT
  if (dfaQueryGE(vda->key, 0)) {
    dfaAbsRec(NULL, 0);
#else
  if (qgebtv(vda->key, 0)) {
    gcrbtv(NULL, 0);
#endif
    if (sameto(vda->key, ctlbt->data)) {
      start_cycle(usrptr->substt);
      return;
    }
  }
  prfmsg(usrptr->substt - 1);
  if (vda->parent == 0) main_prompt();
  else {
    usrptr->substt = vda->parent;
    prfmsg(usrptr->substt);
  }
}

/* Register CONTROL's access key handlers. */
void register_keys(void)
{
  if (!(ctl_flags & KEYSEX)) register_pseudok(config.sex_key, sex_key);
  if (!(ctl_flags & KEYANSI)) register_pseudok(config.ansi_key, ansi_key);
  if (!(ctl_flags & KEYAGE)) register_pseudok(config.age_key, number_key);
  if (!(ctl_flags & KEYIP)) register_pseudok(config.ip_key, ip_key);
  if (!(ctl_flags & KEYNOT)) register_pseudok(config.not_key, not_key);
  if (!(ctl_flags & KEYTCREDS)) register_pseudok(config.tcreds_key, number_key);
  if (!(ctl_flags & KEYPCREDS)) register_pseudok(config.pcreds_key, number_key);
  if (!(ctl_flags & KEYFCREDS)) register_pseudok(config.fcreds_key, number_key);
  if (!(ctl_flags & KEYANTI)) register_pseudok(config.anti_key, anti_key);
  ctl_flags |= KEYALL;
}

/* Match the account's sex field against the requested value. */
int sex_key(int unum, char *lock)
{
#ifdef GCWINNT
  if (usroff(unum)->flags & MASTER) return (1);
#else
  if (user[unum].flags & MASTER) return (1);
#endif
  if (samend(lock, "=MALE")) return (uacoff(unum)->sex == 'M');
  if (samend(lock, "=FEMALE")) return (uacoff(unum)->sex == 'F');
  return (0);
}

/* Grant access when the account lacks the named key. */
int not_key(int unum, char *lock)
{
  char *key;  /* Access key being checked */

#ifdef GCWINNT
  if (usroff(unum)->flags & MASTER) return (1);
#else
  if (user[unum].flags & MASTER) return (1);
#endif
  key = &lock[strlen(config.not_key)];
  return (*key != '\0' && *key != '_' ? !uidkey(uacoff(unum)->userid, key) : 0);
}

/* Match the account's ANSI preference against the lock. */
int ansi_key(int unum, char *lock)
{
#ifdef GCWINNT
  return (usroff(unum)->flags & MASTER
#else
  return (user[unum].flags & MASTER
#endif
              ? 1
              : (samend(lock, "=ON") ? uacoff(unum)->ansifl & 1
                                     : (samend(lock, "=OFF") ? !(uacoff(unum)->ansifl & 1) : 0)));
}

/* Test the caller's IP address against the configured lock. */
int ip_key(int unum, char *lock)
{
  char *test;
  int match;  /* Text comparison result */
  int save_usrnum;  /* Channel to restore after switching users */

  match = 0;
  save_usrnum = usrnum;
#ifdef GCWINNT
  if (usroff(unum)->flags & MASTER) return (1);
#else
  if (user[unum].flags & MASTER) return (1);
#endif
  test = &lock[strlen(config.ip_key)];
  usrnum = unum;
  switch (*test) {
  case '=':
    match = sameas(&test[1], tvar_ipaddress());
    break;
  case '<':
    if (test[1] == '>') match = !sameas(&test[2], tvar_ipaddress());
  }
  usrnum = save_usrnum;
  return (match);
}

/* Compare age or credit totals with a numeric lock. */
int number_key(int unum, char *lock)
{
  char *test;
  long number;
  long low, high;

#ifdef GCWINNT
  if (usroff(unum)->flags & MASTER) return (1);
#else
  if (user[unum].flags & MASTER) return (1);
#endif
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
int anti_key(int unum, char *lock)
{
  char *key;  /* Access key being checked */

#ifdef GCWINNT
  if (usroff(unum)->flags & MASTER) return (1);
#else
  if (user[unum].flags & MASTER) return (1);
#endif
  key = &lock[strlen(config.anti_key)];
#ifdef GCWINNT
  return (uidkey(uacoff(unum)->userid, key) && !uidkey(uacoff(unum)->userid, spr("ANTI%s", key)));
#else
  return (uidkey(uacoff(unum)->userid, key) && !uidkey(uacoff(unum)->userid, spr("ANTI%s", key))
              ? 1
              : 0);
#endif
}

#ifdef GCWINNT
/* Write a CONTROL event to the audit log. */
void audit(char *text, int style)
#else
/* Write a CONTROL event to the audit log. */
void audit(char *text, char style)
#endif
{
  FILE *fp;  /* Open file stream */

#ifdef GCWINNT
  if ((fp = fopen(spr("DIALCTRL\\%s.LOG", prndat(4, today(), '-')), "at")) == NULL)
#else
  if ((fp = fopen(spr("DIALCTRL\\%s.LOG", fmt_date(4, today(), '-')), "at")) == NULL)
#endif
    shocst("Error opening log file!", "(ERROR: Can't open log file for updating!)");
#ifdef GCWINNT
  else {
#else
  else if (usrptr->class != VACANT) {
#endif
    fprintf(fp,
            "-------------------------------------------------------------------------------\n");
#ifdef GCWINNT
    fprintf(fp, "%s - %s\n", ncdate(today()), prntim(12, now()));
#else
    fprintf(fp, "%s - %s\n", ncdate(today()), fmt_time(12, now()));
#endif
    fprintf(fp, "  User-ID: %s\n", usaptr);
    fprintf(fp, "    Class: %s\n", usaptr->curcls);
    if (style & 2) fprintf(fp, "   Module: %s\n", module[usrptr->state]);
    if (ctl_flags & CTLRADIUS) fprintf(fp, "  Channel: RADIUS Authentication\n");
    else fprintf(fp, "  Channel: %02X (%u bps)\n", channel[usrnum], usrptr->baud);
    if (!(ctl_flags & CTLRADIUS) && ctlusr[usrnum].flags & USRTCPIP) {
      fprintf(fp, "       IP: %s\n", tvar_ipaddress());
      if (ctlusr[usrnum].flags & USRKNOWN) fprintf(fp, "From host: %s\n", tvar_fromhost());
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

#ifdef GCWINNT
/* Apply a lock to the selected account. */
void lock_user(SHORT minutes, char *reason, char show)
#else
/* Apply a lock to the selected account. */
void lock_user(int minutes, char *reason, char show)
#endif
{
#ifdef GCWINNT
  USHORT hour;
  USHORT minute;
  USHORT day;  /* Time reference from cofdat */
#else
  int hour;
  int minute;
  int day;  /* Time reference from cofdat */
#endif

#ifdef GCWINNT
  dfaSetBlk(ctlbt);
  memset(ctlbt->data, 0, RECSIZ);
#else
  setbtv(ctlbt);
  setmem(ctlbt->data, DATSIZ, 0);
#endif
  stzcpy(ctlbt->data, spr("U_%s", usaptr->userid), 32);
  day = cofdat(today());
  hour = dthour(now());
  minute = dtmin(now()) + minutes;
#ifdef GCWINNT
  if (minute >= 60) {
#else
  if ((unsigned)minute >= 60) {
#endif
    minute -= 60;
#ifdef GCWINNT
    if (hour < 23) hour++;
#else
    if ((unsigned)hour < 23) hour++;
#endif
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
#ifdef GCWINNT
  if (dfaAcqEQ(vdatmp, ctlbt->data, 0)) dfaUpdateDup(NULL);
  else dfaInsertDup(NULL);
  dfaRstBlk();
#else
  if (acqbtv(vdatmp, ctlbt->data, 0)) dupdbtv(NULL);
  else dinsbtv(NULL);
  rstbtv();
#endif
}

/* Find the rule covering the caller's IP address. */
int find_ip(int *host)
{
  int octet1;
  int octet2;
  int octet3;
  int octet4;
  int found;
  char address[20];  /* Address used for matching */

  found = 0;
  stzcpy(address, tvar_ipaddress(), 20);
  if (sscanf(address, "%d.%d.%d.%d", &octet1, &octet2, &octet3, &octet4) == 4) {
    *host = atol(&strrchr(address, '.')[1]);
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, spr("I_%s", address), 0)) found = 1;
    else if (dfaAcqEQ(NULL, spr("I_%d.%d.%d.*", octet1, octet2, octet3), 0)) found = 1;
    else if (dfaAcqEQ(NULL, spr("I_%d.%d.*.*", octet1, octet2), 0)) found = 1;
    else if (dfaAcqEQ(NULL, spr("I_%d.*.*.*", octet1), 0)) found = 1;
    else if (dfaAcqEQ(NULL, "I_*.*.*.*", 0)) found = 1;
#else
    if (acqbtv(NULL, spr("I_%s", address), 0)
        || acqbtv(NULL, spr("I_%d.%d.%d.*", octet1, octet2, octet3), 0)
        || acqbtv(NULL, spr("I_%d.%d.*.*", octet1, octet2), 0)
        || acqbtv(NULL, spr("I_%d.*.*.*", octet1), 0) || acqbtv(NULL, "I_*.*.*.*", 0))
      found = 1;
#endif
  }
  return (found);
}

/* Display the configured advertisement to the caller. */
int show_ad(void)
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
void file_output(FILE *fp)
{
  char *p;

  for (p = prfbuf; *p != '\0'; p++)
    if (*p == '\r') *p = '\n';
  fprintf(fp, stpans(prfbuf));
  clrprf();
}

/* Display the selected account's connection time totals. */
void show_time(char *userid)
{
  int i;
  int month;
  char *key;  /* Account time record key */
  long minutes;
  long total;

  minutes = 0L;
  total = 0L;
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
  if (dfaAcqGE(NULL, key = spr("T_%s", userid), 0) && sameto(key, ctlbt->data)) {
#else
  setbtv(ctlbt);
  if (agebtv(NULL, key = spr("T_%s", userid), 0) && sameto(key, ctlbt->data)) {
#endif
    prfmsg(TIMEHDR, TIMREC->userid);
    if (!onsys(TIMREC->userid)) othusn = -1;
    month = 1;
    for (i = 0; i <= 365; i++) {
#ifdef GCWINNT
      if (ctl.yearday == i && othusn != -1) minutes += (othuap->timtdy + 30L) / 60L;
      else minutes += TIMREC->minutes[i];
      if (month_days[month] == i) {
#else
      minutes += ctl.yearday == i && othusn != -1 ? (othuap->timtdy + 30L) / 60L
                                                  : (long)TIMREC->minutes[i];
      if (month_days[month] - 1 == i) {
#endif
        prfmsg(TIMELIN, month_names[month - 1], edit_number(minutes));
        month++;
        total += minutes;
        minutes = 0L;
      }
    }
    prfmsg(TIMEFTR, edit_number(total));
  }
  else prfmsg(NOSUCHUS);
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
}

/* Display one month of daily connection time for the account. */
void show_month(char *userid, int month)
{
  int i;
  int weekday;
  char *key;  /* Access key being checked */
  long total;
  int first;

  total = 0L;
  if (month < 0) prfmsg(NOSCHMON);
  else {
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
    if (dfaAcqGE(NULL, key = spr("T_%s", userid), 0) && sameto(key, ctlbt->data)) {
#else
    setbtv(ctlbt);
    if (agebtv(NULL, key = spr("T_%s", userid), 0) && sameto(key, ctlbt->data)) {
#endif
      first = (daytoday()
               - (cofdat(today()) - cofdat(dcdate(spr("%d/01/%d", month, ddyear(today()))))) % 7)
              % 7;
      if (first < 0) first += 7;
      prfmsg(MONHDR, TIMREC->userid, month_names[month - 1],
             spr("%d", ddmon(today()) >= month ? ddyear(today()) : ddyear(today()) - 1));
      prfmsg(MONLIN10);
      for (weekday = 0; weekday < first; weekday++) prfmsg(MONLIN20, "", "");
      if (!onsys(TIMREC->userid)) othusn = -1;
      for (i = month_days[month - 1]; i < month_days[month]; i++) {
        if (weekday == 7) {
          weekday = 0;
          prfmsg(MONLIN30);
          prfmsg(MONLIN50);
          prfmsg(MONLIN10);
        }
        weekday++;
        if (ctl.yearday == i && othusn != -1) {
          total += (othuap->timtdy + 30L) / 60L;
          prfmsg(MONLIN20, spr("%d", i - month_days[month - 1] + 1),
                 edit_number((othuap->timtdy + 30UL) / 60));
        }
        else {
          prfmsg(MONLIN20, spr("%d", i - month_days[month - 1] + 1),
                 edit_number((long)TIMREC->minutes[i]));
          total += TIMREC->minutes[i];
        }
      }
      for (; weekday < 7; weekday++) prfmsg(MONLIN20, "", "");
      prfmsg(MONFTR, edit_number(total));
    }
    else prfmsg(NOSUCHUS);
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
  }
}

/* Format a number for the editor. */
char *edit_number(long number)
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
void get_times(char *userid, int newuser)
{
  char *key;  /* Account time record key */

  key = spr("T_%s", userid);
#ifdef GCWINNT
  if (!dfaQueryEQ(key, 0)) {
    memset(ctlbt->data, 0, sizeof(struct time_rec));
#else
  if (!qeqbtv(key, 0)) {
    setmem(ctlbt->data, TIMSIZ, 0);
#endif
    stzcpy(ctlbt->data, key, 32);
    TIMREC->start_date = today();
    if (newuser != 0 && config.newuser & NEWRULES) TIMREC->flags |= TIMRULES;
#ifdef GCWINNT
    dfaInsertDup(NULL);
#else
    dinsbtv(NULL);
#endif
  }
#ifdef GCWINNT
  if (dfaAcqEQ(NULL, key, 0)) {
#else
  if (acqbtv(NULL, key, 0)) {
#endif
    if (TIMREC->start_date == 0) TIMREC->start_date = today();
    if (TIMREC->flags & TIMRULES) ctlusr[usrnum].flags |= USRRULES;
  }
}

/* Test whether all letters in the text have the same case. */
int one_case(char *text)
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
int is_online(char *userid)
{
#ifdef GCWINNT
  SHORT i;
#else
  int i;
#endif

  if (*userid != '\0' && strlen(userid) < 40)
    for (i = 0; i < nterms; i++)
#ifdef GCWINNT
      if (i != usrnum
#else
      if (usrnum != i
#endif
          && (sameas(userid, uacoff(i)->userid)
              || grtype[grpnum[usrnum]] < 4 && uacoff(i)->userid[1] == 'P'
                     && samend(uacoff(i)->userid, spr(":%s)", userid)))) {
        ctlusr[usrnum].target = i;
        return (1);
      }
  return (0);
}

#ifdef GCWINNT
/* Count matching lines and return the percentage occupied. */
SHORT line_usage(char *line_key)
#else
/* Count matching lines and return the percentage occupied. */
int line_usage(char *line_key)
#endif
{
  int i;

  ctl.lines = 0;
  ctl.in_use = 0;
  for (i = 0; i < nterms; i++)
    if (sameas(ctlusr[i].line_key, line_key) || sameas(line_key, "*")) {
      ctl.lines++;
#ifdef GCWINNT
      if (usroff(i)->usrcls >= 2) ctl.in_use++;
#else
      if (user[i].class >= 2) ctl.in_use++;
#endif
    }
  return (ctl.lines != 0 ? ctl.in_use * 100 / ctl.lines : 0);
}

/* Check the user's access to the requested key. */
int user_has_key(char *userid, char *lock)
{
  int found;
  char keyring[18];

  if (*lock == '\0') return (1);
#ifdef GCWINNT
  found = getlst(userid, NULL) && findkey(lock, &kysbuf[30], 0);
#else
  found = getlst(userid, NULL) && fndkey(lock, &kysbuf[30], 0) ? 1 : 0;
#endif
  if (found == 0) {
#ifdef GCWINNT
    dfaSetBlk(accbb);
    if (dfaAcqEQ(&acctmp, userid, 0)) {
      memset(keyring, 0, 17);
#else
    setbtv(accbb);
    if (acqbtv(&acctmp, userid, 0)) {
      setmem(keyring, 17, 0);
#endif
      keyring[0] = '&';
      strncat(keyring, acctmp.curcls, 15);
#ifdef GCWINNT
      found = getlst(keyring, NULL) && findkey(lock, &kysbuf[30], 0);
#else
      found = getlst(keyring, NULL) && fndkey(lock, &kysbuf[30], 0) ? 1 : 0;
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
  }
  return (found);
}
