/****************************************************************************/
/*     File: CTRL2.C                                                        */
/*  Purpose: DialSoft CONTROL - text variables and full screen editors      */
/****************************************************************************/

#include "CTRL.H"

static char *cycle_text(int number, int *position);
static char *round_baud(unsigned long baud);
static void pack_hours(char *hours, char *text);
static SHORT save_lock_reason(SHORT quit);
static void fix_hours(char *text);

char dots[54] =
    ". . . . . . . . . . .. .. .. . . . . . . . . . .. .."; // a day with every hour off

/****************************************************************************/
/* Text variables                                                           */
/****************************************************************************/

/* Calculate occupancy as a percentage of controlled lines. */
SHORT fullperc(void) // percentage of controlled lines in use
{
  SHORT busy;  /* Number of occupied controlled lines */

  busy = 0;
  for (othusn = 0; othusn < nterms; othusn++)
    if (usroff(othusn)->usrcls >= BBSPRV && ctrllst[othusn].state & LINECTL) busy++;
  return (ctrlints.controlled != 0 ? busy * 100 / ctrlints.controlled : 0);
}

/* Format the caller's idle time for text substitution. */
char *tvar_idletime(void)
{
  int hours, minutes, seconds;

  seconds = ctrllst[usrnum].idle_secs;
  hours = seconds / 3600;
  seconds = seconds % 3600;
  minutes = seconds / 60;
  seconds = seconds % 60;
  if (hours != 0) return (spr("%d:%02d:%02d", hours, minutes, seconds));
  if (minutes != 0) return (spr("%d:%02d", minutes, seconds));
  return (spr("%d", seconds));
}

/* Return the line priority for text substitution. */
char *tvar_priority(void)
{
  if (ctrllst[usrnum].priority < 0 || ctrllst[usrnum].priority > 4) ctrllst[usrnum].priority = 0;
  return (priorities[ctrllst[usrnum].priority]);
}

/* Return the connecting host name for text substitution. */
char *tvar_fromhost(void)
{
  int host;  /* Host selected for the connection */

  IPREC->name[0] = '\0';
  dfaSetBlk(ctrlbt);
  if (ctrllst[usrnum].flags & USRKNOWN && get_ipcontrol(&host))
    ;
  dfaRstBlk();
  return (IPREC->name);
}

/* Format the percentage of controlled lines in use. */
char *tvar_fullperc(void)
{
  return (spr("%d", fullperc()));
}

/* Return the bump score for text substitution. */
char *tvar_kill(void)
{
  return (l2as((long)ctrllst[usrnum].bump_score));
}

/* Return the combined line and key credit rate for text substitution. */
char *tvar_creditrate(void)
{
  return (l2as((long)ctrllst[usrnum].line_rate + (long)ctrllst[usrnum].key_rate));
}

/* Return the caller's IP address for text substitution. */
char *tvar_ipaddr(void)
{
  char *ip;  /* IP address under consideration */

  stzcpy(&vdatmp[vdasiz - 300], tcpipvar, 200); // the end of the buffer, which a caller may be filling
  ip = spr("%s", xlttxv(&vdatmp[vdasiz - 300], 200));
  if (sameas("0.0.0.0", ip)) return ("");
  return (ip);
}

/* Return the call count for this line in the low speed group for text
 * substitution. */
char *tvar_calls(void)
{
  return (spr("%d", ctrllst[usrnum].calls_low));
}

/* Return the average speed for this line in the low speed group for text
 * substitution. */
char *tvar_avgbaud(void)
{
  if (ctrllst[usrnum].calls_low != 0)
    return (round_baud(ctrllst[usrnum].baud_low / ctrllst[usrnum].calls_low));
  return ("0");
}

/* Return the usage time for this line in the low speed group for text
 * substitution. */
char *tvar_use(void)
{
  return (spr("%u", ctrllst[usrnum].minutes_low));
}

/* Return the average call duration for this line in the low speed group for
 * text substitution. */
char *tvar_avgtime(void)
{
  if (ctrllst[usrnum].calls_low != 0)
    return (spr("%u", ctrllst[usrnum].minutes_low / ctrllst[usrnum].calls_low));
  return ("0");
}

/* Return the call count for this line in the high speed group for text
 * substitution. */
char *tvar_calls14(void)
{
  return (spr("%u", ctrllst[usrnum].calls_high));
}

/* Return the average speed for this line in the high speed group for text
 * substitution. */
char *tvar_avgbaud14(void)
{
  if (ctrllst[usrnum].calls_high != 0)
    return (round_baud(ctrllst[usrnum].baud_high / ctrllst[usrnum].calls_high));
  return ("0");
}

/* Return the usage time for this line in the high speed group for text
 * substitution. */
char *tvar_use14(void)
{
  return (spr("%u", ctrllst[usrnum].minutes_high));
}

/* Return the average call duration for this line in the high speed group for
 * text substitution. */
char *tvar_avgtime14(void)
{
  if (ctrllst[usrnum].calls_high != 0)
    return (spr("%u", ctrllst[usrnum].minutes_high / ctrllst[usrnum].calls_high));
  return ("0");
}

/* Return the call count for this line for text substitution. */
char *tvar_callsline(void)
{
  return (spr("%u", ctrllst[usrnum].calls_high + ctrllst[usrnum].calls_low));
}

/* Return the average speed for this line for text substitution. */
char *tvar_avgbaudline(void)
{
  if (ctrllst[usrnum].calls_low + ctrllst[usrnum].calls_high != 0)
    return (round_baud((ctrllst[usrnum].baud_low + ctrllst[usrnum].baud_high)
                       / (ctrllst[usrnum].calls_low + ctrllst[usrnum].calls_high)));
  return ("0");
}

/* Return the usage time for this line for text substitution. */
char *tvar_useline(void)
{
  return (spr("%u", ctrllst[usrnum].minutes_high + ctrllst[usrnum].minutes_low));
}

/* Return the average call duration for this line for text substitution. */
char *tvar_avgtimeline(void)
{
  if (ctrllst[usrnum].calls_low + ctrllst[usrnum].calls_high > 0)
    return (spr("%u", (ctrllst[usrnum].minutes_low + ctrllst[usrnum].minutes_high)
                          / (ctrllst[usrnum].calls_low + ctrllst[usrnum].calls_high)));
  return ("0");
}

/* Return the call count across all lines in the low speed group for text
 * substitution. */
char *tvar_tcalls(void)
{
  unsigned total;
  int i;

  total = 0;
  for (i = 0; i < nterms; i++) total += ctrllst[i].calls_low;
  return (spr("%u", total));
}

/* Return the average speed across all lines in the low speed group for text
 * substitution. */
char *tvar_tavgbaud(void)
{
  unsigned long total, calls;
  int i;

  total = 0L;
  calls = 0L;
  for (i = 0; i < nterms; i++)
    if (grtype[grpnum[i]] == GTMODEM || grtype[grpnum[i]] == GTMLOCK) {
      calls += ctrllst[i].calls_low;
      total += ctrllst[i].baud_low;
    }
  if (calls != 0L) return (round_baud((unsigned)(total / calls)));
  return ("0");
}

/* Return the usage time across all lines in the low speed group for text
 * substitution. */
char *tvar_tuse(void)
{
  long total;
  int i;

  total = 0L;
  for (i = 0; i < nterms; i++) total += ctrllst[i].minutes_low;
  return (l2as(total));
}

/* Return the average call duration across all lines in the low speed group
 * for text substitution. */
char *tvar_tavgtime(void)
{
  unsigned long total, calls;
  int i;

  total = 0L;
  calls = 0L;
  for (i = 0; i < nterms; i++) {
    calls += ctrllst[i].calls_low;
    total += ctrllst[i].minutes_low;
  }
  if (calls != 0L) return (spr("%u", (unsigned)(total / calls)));
  return ("0");
}

/* Return the call count across all lines in the high speed group for text
 * substitution. */
char *tvar_tcalls14(void)
{
  unsigned total;
  int i;

  total = 0;
  for (i = 0; i < nterms; i++) total += ctrllst[i].calls_high;
  return (spr("%u", total));
}

/* Return the average speed across all lines in the high speed group for text
 * substitution. */
char *tvar_tavgbaud14(void)
{
  unsigned long total, calls;
  int i;

  total = 0L;
  calls = 0L;
  for (i = 0; i < nterms; i++)
    if (grtype[grpnum[i]] == GTMODEM || grtype[grpnum[i]] == GTMLOCK) {
      calls += ctrllst[i].calls_high;
      total += ctrllst[i].baud_high;
    }
  if (calls != 0L) return (round_baud((unsigned)(total / calls)));
  return ("0");
}

/* Return the usage time across all lines in the high speed group for text
 * substitution. */
char *tvar_tuse14(void)
{
  long total;
  int i;

  total = 0L;
  for (i = 0; i < nterms; i++) total += ctrllst[i].minutes_high;
  return (l2as(total));
}

/* Return the average call duration across all lines in the high speed group
 * for text substitution. */
char *tvar_tavgtime14(void)
{
  unsigned long total, calls;
  int i;

  total = 0L;
  calls = 0L;
  for (i = 0; i < nterms; i++) {
    calls += ctrllst[i].calls_high;
    total += ctrllst[i].minutes_high;
  }
  if (calls != 0L) return (spr("%u", (unsigned)(total / calls)));
  return ("0");
}

/* Return the call count across all lines for text substitution. */
char *tvar_totalcalls(void)
{
  unsigned long calls;
  int i;

  calls = 0L;
  for (i = 0; i < nterms; i++) calls += ctrllst[i].calls_low + ctrllst[i].calls_high;
  if (calls != 0L) return (ul2as(calls));
  return ("0");
}

/* Return the average speed across all lines for text substitution. */
char *tvar_totalbaud(void)
{
  unsigned long total, calls;
  int i;

  total = 0L;
  calls = 0L;
  for (i = 0; i < nterms; i++)
    if (grtype[grpnum[i]] == GTMODEM || grtype[grpnum[i]] == GTMLOCK) {
      calls += ctrllst[i].calls_low + ctrllst[i].calls_high;
      total += ctrllst[i].baud_low + ctrllst[i].baud_high;
    }
  if (calls != 0L) return (round_baud(total / calls));
  return ("0");
}

/* Return the usage time across all lines for text substitution. */
char *tvar_totaluse(void)
{
  unsigned long total;
  int i;

  total = 0L;
  for (i = 0; i < nterms; i++) total += ctrllst[i].minutes_high + ctrllst[i].minutes_low;
  return (ul2as(total));
}

/* Return the average call duration across all lines for text substitution. */
char *tvar_totaltime(void)
{
  unsigned long total, calls;
  int i;

  total = 0L;
  calls = 0L;
  for (i = 0; i < nterms; i++) {
    calls += ctrllst[i].calls_low + ctrllst[i].calls_high;
    total += ctrllst[i].minutes_low + ctrllst[i].minutes_high;
  }
  if (calls != 0L) return (ul2as(total / calls));
  return ("0");
}

/* Return the low connection speed for text substitution. */
char *tvar_lowbaud(void)
{
  return (spr("%u", ctrllst[usrnum].min_baud));
}

/* Return the high connection speed for text substitution. */
char *tvar_highbaud(void)
{
  return (spr("%u", ctrllst[usrnum].max_baud));
}

/* Return the lowest recorded speed for text substitution. */
char *tvar_lowestbaud(void)
{
  unsigned lowest;
  int i;

  lowest = 0;
  for (i = 0; i < nterms; i++)
    if ((ctrllst[i].min_baud < lowest || lowest == 0) && ctrllst[i].min_baud != 0)
      lowest = ctrllst[i].min_baud;
  return (spr("%u", lowest));
}

/* Return the highest recorded speed for text substitution. */
char *tvar_highestbaud(void)
{
  unsigned highest;
  int i;

  highest = 0;
  for (i = 0; i < nterms; i++)
    if (ctrllst[i].max_baud > highest) highest = ctrllst[i].max_baud;
  return (spr("%u", highest));
}

/* Return the channel number for text substitution. */
char *tvar_channel(void)
{
  return (spr("%02X", channel[usrnum]));
}

/* Return the line group type for text substitution. */
char *tvar_grouptype(void)
{
  return (usrnum == nterms ? "System Console" : grouptypes[grtype[grpnum[usrnum]]]);
}

/* Return the channel status for text substitution. */
char *tvar_chanstatus(void)
{
  if (rsmodes[usrnum] == BUSYRS) return ("BUSY-OUT");
  if (rsmodes[usrnum] == NANSRS) return ("NO ANSWER");
  if (usroff(usrnum)->usrcls == VACANT) return ("VACANT");
  if (othusn >= 0 && othusn < nterms) {
    othuap = uacoff(othusn);
    othusp = usroff(othusn);
    if (usrptr->flags & INVISB && !othkey(config.master_key)) return ("VACANT");
  }
  if (usroff(usrnum)->usrcls == BBSPRV) return ("PRIVATE CLASS");
  return ("IN USE");
}

/* Return the channel occupancy for text substitution. */
char *tvar_chaninuse(void)
{
  int i, count;

  count = 0;
  for (i = 0; i < nterms; i++)
    if (usroff(i)->usrcls > VACANT && (haskey(config.master_key) || !(usroff(i)->flags & INVISB)))
      count++;
  return (spr("%d", count));
}

/* Advance rotating text list 1 and return its next entry. */
char *tvar_1(void)
{
  static int position = 0;  /* Cursor in the current entry */

  return (cycle_text(1, &position));
}

/* Advance rotating text list 2 and return its next entry. */
char *tvar_2(void)
{
  static int position = 0;  /* Cursor in the current entry */

  return (cycle_text(2, &position));
}

/* Advance rotating text list 3 and return its next entry. */
char *tvar_3(void)
{
  static int position = 0;  /* Cursor in the current entry */

  return (cycle_text(3, &position));
}

/* Advance rotating text list 4 and return its next entry. */
char *tvar_4(void)
{
  static int position = 0;  /* Cursor in the current entry */

  return (cycle_text(4, &position));
}

/* Advance rotating text list 5 and return its next entry. */
char *tvar_5(void)
{
  static int position = 0;  /* Cursor in the current entry */

  return (cycle_text(5, &position));
}

/* Return the unread mail count for text substitution. */
char *tvar_newmails(void)
{
  dfaSetBlk(ctrlbt);
  memset(ctrlbt->data, 0, sizeof(struct time_rec));
  dfaAcqEQ(NULL, spr("T_%s", usaptr->userid), 0);
  dfaRstBlk();
  return (insrt_comma(TIMREC->total_mail));
}

/* Return the mail count for text substitution. */
char *tvar_totalmails(void)
{
  dfaSetBlk(ctrlbt);
  memset(ctrlbt->data, 0, sizeof(struct time_rec));
  dfaAcqEQ(NULL, spr("T_%s", usaptr->userid), 0);
  dfaRstBlk();
  return (insrt_comma(TIMREC->new_mail));
}

/* Return the next pipe-delimited entry and advance the cursor. */
static char *cycle_text(int number, int *position) // next part of a "|" separated text
{
  char *start, *end;
  int n;

  n = 0;
  dfaSetBlk(ctrlbt);
  sprintf(ctrlbt->data, "V_CYCLE%d", number);
  if (dfaAcqEQ(NULL, ctrlbt->data, 0)) {
    for (start = NOTE->text; *start != '\0'; start++)
      if (*start == '|') n++;
      else if (*start == '\r') *start = ' ';
    if (*position > n) *position = 0;
    start = NOTE->text;
    n = 0;
    while (*start != '\0' && n < *position) {
      if (*start == '|') n++;
      start++;
    }
    if (*start == '|') start++;
    end = start;
    while (*end != '\0')
      if (*end == '|' || end - start > 78) *end = '\0';
      else end++;
    depad(start);
    dfaRstBlk();
    (*position)++;
    return (start);
  }
  dfaRstBlk();
  return ("");
}

/* Format the connection speed using the nearest standard rate. */
static char *round_baud(unsigned long baud) // nearest standard speed
{
  if (baud > 38400L) return ("57600");
  if (baud > 37200L) return ("38400");
  if (baud > 32400L) return ("33600");
  if (baud > 30000L) return ("31200");
  if (baud > 27600L) return ("28800");
  if (baud > 25200L) return ("26400");
  if (baud > 22800L) return ("24000");
  if (baud > 20400L) return ("21600");
  if (baud > 18000L) return ("19200");
  if (baud > 15600L) return ("16800");
  if (baud > 13200L) return ("14400");
  if (baud > 10800L) return ("12000");
  if (baud > 8400L) return ("9600");
  if (baud > 6000L) return ("7200");
  if (baud > 4000L) return ("4800");
  if (baud > 1800L) return ("2400");
  if (baud >= 1200L) return ("1200");
  if (baud >= 300L) return ("300");
  if (baud >= 150L) return ("150");
  if (baud >= 75L) return ("75");
  return ("0");
}

/* Encode the editor's time ranges in the access schedule. */
static void pack_hours(char *hours, char *text)
{
  *hours = text[1];
  hours[1] = text[3];
  hours[2] = text[5];
  hours[3] = text[7];
  hours[4] = text[9];
  hours[5] = text[11];
  hours[6] = text[13];
  hours[7] = text[15];
  hours[8] = text[17];
  hours[9] = text[19];
  hours[10] = text[22];
  hours[11] = text[25];
  hours[12] = text[28];
  hours[13] = text[30];
  hours[14] = text[32];
  hours[15] = text[34];
  hours[16] = text[36];
  hours[17] = text[38];
  hours[18] = text[40];
  hours[19] = text[42];
  hours[20] = text[44];
  hours[21] = text[46];
  hours[22] = text[49];
  hours[23] = text[52];
}

/* Expand one day's schedule for display. */
void setday(char *hours, char *text)
{
  memset(text, '.', 52);
  text[53] = 0;
  text[1] = *hours;
  text[3] = hours[1];
  text[5] = hours[2];
  text[7] = hours[3];
  text[9] = hours[4];
  text[11] = hours[5];
  text[13] = hours[6];
  text[15] = hours[7];
  text[17] = hours[8];
  text[19] = hours[9];
  text[22] = hours[10];
  text[25] = hours[11];
  text[28] = hours[12];
  text[30] = hours[13];
  text[32] = hours[14];
  text[34] = hours[15];
  text[36] = hours[16];
  text[38] = hours[17];
  text[40] = hours[18];
  text[42] = hours[19];
  text[44] = hours[20];
  text[46] = hours[21];
  text[49] = hours[22];
  text[52] = hours[23];
}

/* Open the main settings form. */
void coptions(void)
{
  fsdroom(CNF17, cfsp, 1);
  sprintf(vdatmp, cfmt, config.actcod, 0, config.master_key, 0, yesno(config.options & OPTLOG),
          0, config.line_free_key, 0, config.class_free_key, 0, config.idle_free_key, 0,
          config.invisible_key, 0, config.protect_key, 0, yesno(config.options & OPTPROT), 0,
          config.dup_fields, 0, config.max_logons, 0, bumptypes[config.bump_type], 0,
          config.bump_minutes, 0, config.lock_minutes, 0, yesno(config.options & OPTGHOST), 0,
          config.ad_file, 0, yesno(config.options & OPTADON), 0, yesno(config.options & OPTADOFF),
          0, ipfields[config.ip_field], 0, yesno(config.options & OPTWARN), 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  if (dialact(config.actcod, bturno, PRODUCT) == ACTGOOD) fsdscb->flddat->flags |= FFFAVD;
  fsdego(cvfy, cfinish);
}

/* Validate a field on the main settings form. */
int cvfy(int fldno, char *answer)
{
  char *p;

  strupr(answer);
  switch (fldno) {
  case 0:
    if (*answer == '\0') break;
    if (ctrlints.tries < 3 && dialact(answer, bturno, PRODUCT) == ACTGOOD) {
      DialCTRL |= CTLOPEN;
      DialCTRL &= ~CTLDEMO;
      strcpy(fsdemg, "Thank you for registering!");
      fsdscb->flddat->flags |= FFFAVD;
      break;
    }
    ctrlints.tries++;
    switch (ctrlints.tries) {
    case 1:
      strcpy(fsdemg, "Invalid activation code #1!");
      break;
    case 2:
      strcpy(fsdemg, "Invalid activation code #2!");
      break;
    case 3:
      strcpy(fsdemg, "Invalid activation code #3!");
      break;
    case 4:
      strcpy(fsdemg,
             "Sorry, three strikes and your OUT!  Please don't try to hack activation codes!");
      break;
    case 5:
      strcpy(fsdemg, "I would give up if I were you.");
      break;
    case 6:
      strcpy(fsdemg, "How would you like it if I hacked your password?");
      break;
    case 7:
      strcpy(fsdemg, "I'll format your hard drive on the next invalid code.");
      break;
    case 8:
      strcpy(fsdemg, "Formatting...");
      break;
    case 9:
      strcpy(fsdemg, "Some kids will just never learn...");
      ctrlints.tries = 3;
      break;
    }
    return (VFYREJ);
  case 15:
    if ((p = strstr(answer, "%D")) == NULL) {
      strcpy(fsdemg, "%d must be included!");
      return (VFYREJ);
    }
    p++;
    *p = 'd';
    for (; *p != '\0'; p++)
      if (*p == '%') {
        strcpy(fsdemg, "You can only use one % symbol!");
        return (VFYREJ);
      }
    if (*answer == '.' || rsvnam(spr(answer, 1))) {
      strcpy(fsdemg, "Reserved file name!");
      return (VFYREJ);
    }
    break;
  case 9:
    for (p = answer; *p != '\0'; p++)
      if (*p < 'A' || *p > 'S') {
        strcpy(fsdemg, "Please use letters A - S only!");
        return (VFYREJ);
      }
    break;
  }
  return (vfyadn(fldno, answer));
}

/* Process the completed main settings form. */
void cfinish(SHORT save)
{
  setmbk(ctrlmb);
  if (fsdscb->chgcnt == 0 || save == 0) prfmsg(NOCHANG);
  else {
    fsdfxt(0, config.actcod, 8);
    fsdfxt(1, config.master_key, 16);
    setflag(fsdord(2), config.options, OPTLOG);
    fsdfxt(3, config.line_free_key, 16);
    fsdfxt(4, config.class_free_key, 16);
    fsdfxt(5, config.idle_free_key, 16);
    fsdfxt(6, config.invisible_key, 16);
    fsdfxt(7, config.protect_key, 16);
    setflag(fsdord(8), config.options, OPTPROT);
    fsdfxt(9, config.dup_fields, 30);
    config.max_logons = atol(fsdnan(10));
    config.bump_type = fsdord(11);
    config.bump_minutes = atol(fsdnan(12));
    config.lock_minutes = atol(fsdnan(13));
    setflag(fsdord(14), config.options, OPTGHOST);
    fsdfxt(15, config.ad_file, 13);
    setflag(fsdord(16), config.options, OPTADON);
    setflag(fsdord(17), config.options, OPTADOFF);
    config.ip_field = fsdord(18);
    setflag(fsdord(19), config.options, OPTWARN);
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
    prfmsg(SETSAVD);
  }
  goback();
}

/* Open the global settings form. */
void globaloptions(void)
{
  fsdroom(CNFD4, globalfsp, 1);
  sprintf(vdatmp, globalfmt, config.class_cmd, 0, config.class_key, 0, config.idle_cmd, 0,
          config.idle_key, 0, config.baud_cmd, 0, config.baud_key, 0, config.baud2_cmd, 0,
          config.baud2_key, 0, config.time_cmd, 0, config.time_key, 0, config.month_cmd, 0,
          config.month_key, 0, config.mail_cmd, 0, config.mail_key, 0, config.line_cmd, 0,
          config.line_key, 0, config.callerid_cmd, 0, config.callerid_key, 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(globalvfy, globalfinish);
}

/* Validate a field on the global settings form. */
int globalvfy(int fldno, char *answer)
{
  strupr(answer);
  return (vfyadn(fldno, answer));
}

/* Process the completed global settings form. */
void globalfinish(SHORT save)
{
  setmbk(ctrlmb);
  if (fsdscb->chgcnt == 0 || save == 0) prfmsg(NOCHANG);
  else {
    fsdfxt(0, config.class_cmd, 16);
    fsdfxt(1, config.class_key, 16);
    fsdfxt(2, config.idle_cmd, 16);
    fsdfxt(3, config.idle_key, 16);
    fsdfxt(4, config.baud_cmd, 16);
    fsdfxt(5, config.baud_key, 16);
    fsdfxt(6, config.baud2_cmd, 16);
    fsdfxt(7, config.baud2_key, 16);
    fsdfxt(8, config.time_cmd, 16);
    fsdfxt(9, config.time_key, 16);
    fsdfxt(10, config.month_cmd, 16);
    fsdfxt(11, config.month_key, 16);
    fsdfxt(12, config.mail_cmd, 16);
    fsdfxt(13, config.mail_key, 16);
    fsdfxt(14, config.line_cmd, 16);
    fsdfxt(15, config.line_key, 16);
    fsdfxt(16, config.callerid_cmd, 16);
    fsdfxt(17, config.callerid_key, 16);
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
    prfmsg(SETSAVD);
  }
  goback();
}

/* Open the new user settings form. */
void newoptions(void)
{
  fsdroom(CNF21, newfsp, 1);
  sprintf(vdatmp, newfmt, yesno(config.newuser & NEWRULES), 0,
          npuns[config.newuser_punish], 0, yesno(config.newuser & NEWFIRST), 0,
          yesno(config.newuser & NEWADDR), 0, yesno(config.newuser & NEWPHONE), 0,
          yesno(config.newuser & NEWAGE), 0, config.min_age, 0, config.max_age, 0,
          yesno(config.newuser & PRFUSER), 0, yesno(config.newuser & PRFNAME), 0,
          yesno(config.newuser & PRFCOMP), 0, yesno(config.newuser & PRFSTRT), 0,
          yesno(config.newuser & PRFCITY), 0, yesno(config.newuser & PRFCTRY), 0,
          yesno(config.newuser & PRFPSWD), 0, config.forward_to, 0, config.forward_to[1], 0,
          config.forward_to[2], 0, config.forward_to[3], 0, config.forward_to[4], 0,
          yesno(config.newuser & NEWMAILA), 0, config.email_fields, 0,
          yesno(config.newuser & NEWFILEA), 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(newvfy, newfinish);
}

/* Validate a field on the new user settings form. */
int newvfy(int fldno, char *answer)
{
  char *p;

  strupr(answer);
  switch (fldno) {
  case 21:
    for (p = answer; *p != '\0'; p++)
      if (*p < 'A' || *p > 'K') {
        strcpy(fsdemg, "Please use letters A - K only!");
        return (VFYREJ);
      }
    break;
  case 15:
  case 16:
  case 17:
  case 18:
  case 19:
    if (*answer == '\0') break;
    if (*answer == '/') {
      strupr(answer);
      if (getfid(&answer[1])) break;
      strcpy(fsdemg, "Forum not found!");
      return (VFYREJ);
    }
    break;
  }
  return (vfyadn(fldno, answer));
}

/* Process the completed new user settings form. */
void newfinish(SHORT save)
{
  setmbk(ctrlmb);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
    config.newuser &= ~NEWSCREEN;
    if (fsdord(0)) config.newuser |= NEWRULES;
    config.newuser_punish = fsdord(1);
    if (fsdord(2)) config.newuser |= NEWFIRST;
    if (fsdord(3)) config.newuser |= NEWADDR;
    if (fsdord(4)) config.newuser |= NEWPHONE;
    if (fsdord(5)) config.newuser |= NEWAGE;
    config.min_age = atol(fsdnan(6));
    config.max_age = atol(fsdnan(7));
    if (fsdord(8)) config.newuser |= PRFUSER;
    if (fsdord(9)) config.newuser |= PRFNAME;
    if (fsdord(10)) config.newuser |= PRFCOMP;
    if (fsdord(11)) config.newuser |= PRFSTRT;
    if (fsdord(12)) config.newuser |= PRFCITY;
    if (fsdord(13)) config.newuser |= PRFCTRY;
    if (fsdord(14)) config.newuser |= PRFPSWD;
    fsdfxt(15, config.forward_to, 30);
    fsdfxt(16, config.forward_to[1], 30);
    fsdfxt(17, config.forward_to[2], 30);
    fsdfxt(18, config.forward_to[3], 30);
    fsdfxt(19, config.forward_to[4], 30);
    if (fsdord(20)) config.newuser |= NEWMAILA;
    fsdfxt(21, config.email_fields, 20);
    if (fsdord(22)) config.newuser |= NEWFILEA;
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
    prfmsg(SETSAVD);
  }
  goback();
}

/* Open the line settings form. */
void lineoptions(int add)
{
  memset(ctrlbt->data, 0, sizeof(struct line_rec));
  if (add != 0) {
    fsdroom(CNF32, linefsp, 1);
    sprintf(vdatmp, linefmt, "NEW", 0, "YES", 0, "", 0, "", 0, "", 0, "", 0, "YES", 0, "YES", 0,
            "YES", 0, "", 0, "", 0, "", 0, 300, 0, 0, 0, 30, 0, 0, 0, 0, 0, 0, 0);
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(linevfy, linefinish);
  }
  else {
    stzcpy(LINE->key, strupr(spr("L_%s", cncall())), 30);
    if (dfaAcqGE(NULL, ctrlbt->data, 0) && sameto("L_", LINE->key)) {
      fsdroom(CNF32, linefsp, 1);
      sprintf(vdatmp, linefmt, LINE->name, 0, yesno(LINE->flags & RECACTIV), 0, LINE->desc, 0,
              LINE->channels, 0, LINE->accept_keys, 0, LINE->reject_keys, 0,
              yesno(LINE->flags & LINFULL), 0, yesno(LINE->flags & LINCLASS), 0,
              yesno(LINE->flags & LINCS), 0, LINE->give_keys, 0, LINE->give_keys[1], 0,
              LINE->give_keys[2], 0, LINE->min_baud, 0, LINE->max_time, 0, LINE->min_time, 0,
              LINE->idle_limit, 0, LINE->credit_rate, 0, LINE->full_percent, 0);
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdscb->flddat->flags |= FFFAVD;
      fsdego(linevfy, linefinish);
    }
    else {
      prfmsg(LINNXST);
      prfmsg(LINNAME);
    }
  }
  cncall();
}

/* Validate a field on the line settings form. */
int linevfy(int fldno, char *answer)
{
  char *start, *p;
  int first, last;
  int count;
  char list[62];

  switch (fldno) {
  case 0:
    dfaSetBlk(ctrlbt);
    strupr(answer);
    if (dfaAcqEQ(NULL, spr("L_%s", answer), 0)) {
      strcpy(fsdemg, "Line group already exists!");
      return (VFYREJ);
    }
    break;
  case 3:
    strupr(answer);
    for (p = answer, count = 0; *p != '\0'; p++) {
      switch (*p) {
      case ' ':
        strcpy(p, p + 1);
        p--;
        break;
      case '-':
        if (count <= 0) {
          strcpy(fsdemg, spr("You must enter a channel before or after a - symbol!", *p));
          return (VFYREJ);
        }
        count = -1;
        break;
      case ',':
        if (count == 0 || count == -1) {
          strcpy(fsdemg, spr("You must enter a channel after a , symbol!", *p));
          return (VFYREJ);
        }
        count = 0;
        break;
      default:
        if (isdigit(*p) || (*p >= 'A' && *p <= 'F')) {
          if (count >= 0) count = 1;
          else count--;
        }
        else {
          strcpy(fsdemg, spr("Illegal Character: %c", *p));
          return (VFYREJ);
        }
      }
    }
    strcpy(list, answer);
    p = list;
    while (*p != '\0') {
      for (start = p; *p != '\0' && *p != ','; p++);
      if (*p != '\0') {
        *p = '\0';
        p++;
      }
      if (strchr(start, '-') != NULL) {
        sscanf(start, "%X-%X", &first, &last);
        if (last < 0 || last > 255) {
          strcpy(fsdemg, spr("%d is not a valid number!", last));
          return (VFYREJ);
        }
        if (first > last) {
          strcpy(fsdemg, spr("Illegal format! %d is not <= %d!", first, last));
          return (VFYREJ);
        }
      }
      else {
        sscanf(start, "%X", &first);
        last = first;
      }
      if (first < 0 || first > 255) {
        strcpy(fsdemg, spr("%c is not a valid number!", first));
        return (VFYREJ);
      }
    }
    break;
  case 4:
  case 5:
    for (start = answer; *start != '\0'; start++) {
      if (!isdigit(*start) && !isalpha(*start) && *start != '_' && *start != ' ') {
        strcpy(fsdemg, spr("Please enter a valid list of keys seperated by spaces!"));
        return (VFYREJ);
      }
    }
  case 9:
  case 10:
  case 11:
    strupr(answer);
  }
  return (vfyadn(fldno, answer));
}

/* Process the completed line settings form. */
void linefinish(SHORT save)
{
  setmbk(ctrlmb);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
    memset(ctrlbt->data, 0, sizeof(struct line_rec));
    stzcpy(LINE->key, "L_", 3);
    fsdfxt(0, LINE->name, 16);
    if (fsdord(1)) LINE->flags |= RECACTIV;
    fsdfxt(2, LINE->desc, 61);
    fsdfxt(3, LINE->channels, 77);
    fsdfxt(4, LINE->accept_keys, 77);
    fsdfxt(5, LINE->reject_keys, 77);
    if (fsdord(6)) LINE->flags |= LINFULL;
    if (fsdord(7)) LINE->flags |= LINCLASS;
    if (fsdord(8)) LINE->flags |= LINCS;
    fsdfxt(9, LINE->give_keys, 16);
    fsdfxt(10, LINE->give_keys[1], 16);
    fsdfxt(11, LINE->give_keys[2], 16);
    LINE->min_baud = atol(fsdnan(12));
    LINE->max_time = atol(fsdnan(13));
    LINE->min_time = atol(fsdnan(14));
    LINE->idle_limit = atol(fsdnan(15));
    LINE->credit_rate = atol(fsdnan(16));
    LINE->full_percent = atol(fsdnan(17));
    if (LINE->create_date == 0) {
      LINE->create_date = today();
      LINE->create_time = now();
    }
    LINE->change_date = today();
    LINE->change_time = now();
    dfaSetBlk(ctrlbt);
    if (dfaAcqEQ(vdatmp, ctrlbt->data, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
    prfmsg(UPDNOTE);
    DialCTRL |= CTLUPD;
    prfmsg(SETSAVD);
  }
  goback();
}

/* Open the class settings form. */
void classoptions(int add)
{
  char sun[54];  /* Access schedule for Sunday */
  char mon[54];  /* Access schedule for Monday */
  char tue[54];  /* Access schedule for Tuesday */
  char wed[54];  /* Access schedule for Wednesday */
  char thu[54];  /* Access schedule for Thursday */
  char fri[54];  /* Access schedule for Friday */
  char sat[54];  /* Access schedule for Saturday */

  memset(ctrlbt->data, 0, sizeof(struct class_rec));
  if (add != 0) {
    fsdroom(CNF50, classfsp, 1);
    sprintf(vdatmp, classfmt, "NEW", 0, "YES", 0, "", 0, 255, 0, 5, 0, 5, 0, dots, 0, dots,
            0, dots, 0, dots, 0, dots, 0, dots, 0, dots, 0);
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(classvfy, classfinish);
  }
  else {
    stzcpy(CLASS->key, strupr(spr("C_%s", cncall())), 30);
    if (dfaAcqGE(NULL, ctrlbt->data, 0) && sameto("C_", CLASS->key)) {
      fsdroom(CNF50, classfsp, 1);
      setday(CLASS->hours, sun);
      setday(CLASS->hours[1], mon);
      setday(CLASS->hours[2], tue);
      setday(CLASS->hours[3], wed);
      setday(CLASS->hours[4], thu);
      setday(CLASS->hours[5], fri);
      setday(CLASS->hours[6], sat);
      sprintf(vdatmp, classfmt, CLASS->name, 0, yesno(CLASS->flags & RECACTIV), 0, CLASS->desc, 0,
              CLASS->unlocked_limit, 0, CLASS->locked_limit, 0, CLASS->full_limit, 0, sun, 0, mon,
              0, tue, 0, wed, 0, thu, 0, fri, 0, sat, 0);
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdscb->flddat->flags |= FFFAVD;
      fsdego(classvfy, classfinish);
    }
    else {
      prfmsg(CLSNXST);
      prfmsg(CLSNAME);
    }
  }
  cncall();
}

/* Validate a field on the class settings form. */
int classvfy(int fldno, char *answer)
{
  if (fldno >= 6 && fldno <= 12) fix_hours(answer);
  else if (fldno == 0) {
    dfaSetBlk(ctrlbt);
    if (*answer != '\0' && fndcls(answer) == NULL) {
      strcpy(fsdemg, "Class not found!");
      return (VFYREJ);
    }
    if (dfaAcqEQ(vdatmp, spr("C_%s", answer), 0)) {
      strcpy(fsdemg, "That class is already defined!  Please choose a new class.");
      return (VFYREJ);
    }
    return (vfyadn(fldno, strupr(answer)));
  }
  return (vfyadn(fldno, answer));
}

/* Process the completed class settings form. */
void classfinish(SHORT save)
{
  char hours[54];  /* Schedule of permitted hours */

  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
    memset(ctrlbt->data, 0, sizeof(struct class_rec));
    stzcpy(CLASS->key, "C_", 3);
    fsdfxt(0, CLASS->name, 16);
    if (fsdord(1)) CLASS->flags |= RECACTIV;
    fsdfxt(2, CLASS->desc, 61);
    CLASS->unlocked_limit = atol(fsdnan(3));
    CLASS->locked_limit = atol(fsdnan(4));
    CLASS->full_limit = atol(fsdnan(5));
    fsdfxt(6, hours, 54);
    pack_hours(CLASS->hours, hours);
    fsdfxt(7, hours, 54);
    pack_hours(CLASS->hours[1], hours);
    fsdfxt(8, hours, 54);
    pack_hours(CLASS->hours[2], hours);
    fsdfxt(9, hours, 54);
    pack_hours(CLASS->hours[3], hours);
    fsdfxt(10, hours, 54);
    pack_hours(CLASS->hours[4], hours);
    fsdfxt(11, hours, 54);
    pack_hours(CLASS->hours[5], hours);
    fsdfxt(12, hours, 54);
    pack_hours(CLASS->hours[6], hours);
    if (CLASS->create_date == 0) {
      CLASS->create_date = today();
      CLASS->create_time = now();
    }
    CLASS->change_date = today();
    CLASS->change_time = now();
    dfaSetBlk(ctrlbt);
    if (dfaAcqEQ(vdatmp, ctrlbt->data, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
    prfmsg(SETSAVD);
  }
  goback();
}

/* Open the rodent settings form. */
void rodentoptions(void)
{
  fsdroom(CNF43, rodentfsp, 1);
  sprintf(vdatmp, rodentfmt, yesno(config.rodent & TELEPROT), 0, config.tele_module, 0,
          config.input_limit, 0, config.enter_limit, 0, ppuns[config.input_punish], 0,
          config.page_limit, 0, ppuns[config.page_punish], 0, config.lockout_len, 0,
          yesno(config.rodent & PAGEBUSY), 0, yesno(config.rodent & PAGENONE), 0,
          yesno(config.rodent & LOGBADPW), 0, yesno(config.rodent & LOGSUSP), 0,
          config.bad_pswd_max, 0, config.pswd_lock_len, 0, yesno(config.rodent & DUPNAME), 0,
          yesno(config.rodent & DUPCOMP), 0, yesno(config.rodent & DUPSTRT), 0,
          yesno(config.rodent & DUPCITY), 0, yesno(config.rodent & DUPCTRY), 0,
          yesno(config.rodent & DUPPHONE), 0, yesno(config.rodent & DUPBIRTH), 0,
          yesno(config.rodent & DUPPSWD), 0, yesno(config.rodent & DUPEXACT), 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(rodentvfy, rodentfinish);
}

/* Validate a field on the rodent settings form. */
int rodentvfy(int fldno, char *answer)
{
  int i;

  if (fldno == 1) {
    for (i = 1; i < nmods; i++) {
      if (sameto(answer, module[i]->descrp)) break;
    }
    if (i == nmods) {
      strcpy(fsdemg, "Module not found online!");
      return (VFYREJ);
    }
    strcpy(answer, module[i]->descrp);
  }
  return (vfyadn(fldno, answer));
}

/* Process the completed rodent settings form. */
void rodentfinish(SHORT save)
{
  setmbk(ctrlmb);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
    config.rodent = 0L;
    if (fsdord(0)) config.rodent |= TELEPROT;
    fsdfxt(1, config.tele_module, 25);
    config.input_limit = atol(fsdnan(2));
    config.enter_limit = atol(fsdnan(3));
    if (config.input_limit < 256) config.input_limit = 0;
    config.input_punish = fsdord(4);
    config.page_limit = atol(fsdnan(5));
    if (config.page_limit < 2) config.page_limit = 0;
    config.page_punish = fsdord(6);
    config.lockout_len = atol(fsdnan(7));
    if (fsdord(8)) config.rodent |= PAGEBUSY;
    if (fsdord(9)) config.rodent |= PAGENONE;
    config.bad_pswd_max = atol(fsdnan(12));
    config.pswd_lock_len = atol(fsdnan(13));
    if (fsdord(10)) config.rodent |= LOGBADPW;
    if (fsdord(11)) config.rodent |= LOGSUSP;
    if (fsdord(14)) config.rodent |= DUPNAME;
    if (fsdord(15)) config.rodent |= DUPCOMP;
    if (fsdord(16)) config.rodent |= DUPSTRT;
    if (fsdord(17)) config.rodent |= DUPCITY;
    if (fsdord(18)) config.rodent |= DUPCTRY;
    if (fsdord(19)) config.rodent |= DUPPHONE;
    if (fsdord(20)) config.rodent |= DUPBIRTH;
    if (fsdord(21)) config.rodent |= DUPPSWD;
    if (fsdord(22)) config.rodent |= DUPEXACT;
    tlcbomb();
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
    prfmsg(SETSAVD);
  }
  goback();
}

/* Open the TCP/IP settings form. */
void tcpipoptions(int add)
{
  memset(ctrlbt->data, 0, sizeof(struct ip_rec));
  if (add != 0) {
    fsdroom(CNF61, tcpipfsp, 1);
    sprintf(vdatmp, tcpipfmt, "127.0.0.*", 0, "YES", 0, "YES", 0, "1-255", 0, "Name", 0, "Domain.com",
            0, "127.0.0.1", 0, "SYSOP", 0, "", 0, "", 0, "NO", 0, "", 0, "NO", 0, "", 0, "", 0, "",
            0, 0L, 0, 0L, 0, 0, 0);
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(tcpipvfy, tcpipfinish);
  }
  else {
    stzcpy(IPREC->key, strupr(spr("I_%s", cncall())), 30);
    if (dfaAcqGE(NULL, ctrlbt->data, 0) && sameto("I_", IPREC->key)) {
      fsdroom(CNF61, tcpipfsp, 1);
      sprintf(vdatmp, tcpipfmt, IPREC->ip_class, 0, yesno(IPREC->flags & RECACTIV), 0,
              yesno(IPREC->flags & IPSCOPE), 0, IPREC->scope, 0, IPREC->name, 0, IPREC->domain, 0,
              IPREC->ip, 0, IPREC->ignore_key, 0, IPREC->start_class, 0, IPREC->give_class, 0,
              yesno(IPREC->flags & IPPERM), 0, IPREC->perm_class, 0, yesno(IPREC->flags & IPINVIS),
              0, IPREC->keys, 0, IPREC->keys[1], 0, IPREC->keys[2], 0, IPREC->free_credits, 0,
              IPREC->paid_credits, 0, IPREC->max_callers, 0);
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdscb->flddat->flags |= FFFAVD;
      fsdego(tcpipvfy, tcpipfinish);
    }
    else {
      prfmsg(TCPNXST);
      prfmsg(TCPNAME);
    }
  }
  cncall();
}

/* Validate a field on the TCP/IP settings form. */
int tcpipvfy(int fldno, char *answer)
{
  char *start, *p;
  int first, last;
  int count;
  char list[62];

  switch (fldno) {
  case 0:
    if (sscanf(answer, "%[0-9*].%[0-9*].%[0-9*].%[0-9*]", list, &list[15], &list[30], &list[45])
        != 4) {
      strcpy(fsdemg, "Invalid format! Enter a string in the format: #.#.#.*");
      return (VFYREJ);
    }
    dfaSetBlk(ctrlbt);
    if (dfaAcqEQ(vdatmp, spr("I_%s", answer), 0)) {
      strcpy(fsdemg, "That IP Class already exists!");
      return (VFYREJ);
    }
    break;
  case 3:
    strupr(answer);
    for (p = answer, count = 0; *p != '\0'; p++) {
      switch (*p) {
      case ' ':
        strcpy(p, p + 1);
        p--;
        break;
      case '-':
        if (count <= 0) {
          strcpy(fsdemg, spr("You must enter a channel before or after a - symbol!", *p));
          return (VFYREJ);
        }
        count = -1;
        break;
      case ',':
        if (count == 0 || count == -1) {
          strcpy(fsdemg, spr("You must enter a channel after a , symbol!", *p));
          return (VFYREJ);
        }
        count = 0;
        break;
      default:
        if (isdigit(*p)) {
          if (count >= 0) count = 1;
          else count--;
        }
        else {
          strcpy(fsdemg, spr("Illegal Character: %c", *p));
          return (VFYREJ);
        }
      }
    }
    strcpy(list, answer);
    p = list;
    while (*p != '\0') {
      for (start = p; *p != '\0' && *p != ','; p++);
      if (*p != '\0') {
        *p = '\0';
        p++;
      }
      if (strchr(start, '-') != NULL) {
        sscanf(start, "%d-%d", &first, &last);
        if (first < 0 || first > 255) {
          strcpy(fsdemg, spr("%c is not a valid number!", first));
          return (VFYREJ);
        }
        if (last < 0 || last > 255) {
          strcpy(fsdemg, spr("%d is not a valid number!", last));
          return (VFYREJ);
        }
        if (first >= last) {
          strcpy(fsdemg, spr("Illegal format! %d is not <= %d!", first, last));
          return (VFYREJ);
        }
      }
      else {
        sscanf(start, "%d", &first);
        if (first < 0 || first > 255) {
          strcpy(fsdemg, spr("%d is not a valid number!", first));
          return (VFYREJ);
        }
      }
    }
    break;
  case 6:
    for (start = answer, last = 0, count = 0; *start != '\0'; start++) {
      if (isdigit(*start)) count = 1;
      else if (count && *start == '.') {
        last++;
        count = 0;
      }
      else break;
    }
    if (last != 3 || count == 0) {
      strcpy(fsdemg, "Invalid format! Enter a string in the format: #.#.#.#");
      return (VFYREJ);
    }
    break;
  case 7:
  case 13:
  case 14:
  case 15:
    strupr(answer);
    break;
  case 8:
  case 9:
  case 11:
    strupr(answer);
    if (*answer != '\0' && fndcls(answer) == NULL) {
      strcpy(fsdemg, "Class not found!");
      return (VFYREJ);
    }
    break;
  }
  return (vfyadn(fldno, answer));
}

/* Process the completed TCP/IP settings form. */
void tcpipfinish(SHORT save)
{
  setmbk(ctrlmb);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
    memset(ctrlbt->data, 0, sizeof(struct ip_rec));
    stzcpy(IPREC->key, "I_", 3);
    fsdfxt(0, IPREC->ip_class, 29);
    if (fsdord(1)) IPREC->flags |= RECACTIV;
    if (fsdord(2)) IPREC->flags |= IPSCOPE;
    fsdfxt(3, IPREC->scope, 61);
    fsdfxt(4, IPREC->name, 31);
    fsdfxt(5, IPREC->domain, 31);
    fsdfxt(6, IPREC->ip, 15);
    fsdfxt(7, IPREC->ignore_key, 16);
    fsdfxt(8, IPREC->start_class, 16);
    fsdfxt(9, IPREC->give_class, 16);
    if (fsdord(10)) IPREC->flags |= IPPERM;
    fsdfxt(11, IPREC->perm_class, 16);
    if (fsdord(2)) IPREC->flags |= IPSCOPE;
    fsdfxt(13, IPREC->keys, 16);
    fsdfxt(14, IPREC->keys[1], 16);
    fsdfxt(15, IPREC->keys[2], 16);
    IPREC->free_credits = atol(fsdnan(16));
    IPREC->paid_credits = atol(fsdnan(17));
    IPREC->max_callers = atol(fsdnan(18));
    if (IPREC->create_date == 0) {
      IPREC->create_date = today();
      IPREC->create_time = now();
    }
    IPREC->change_date = today();
    IPREC->change_time = now();
    dfaSetBlk(ctrlbt);
    if (dfaAcqEQ(vdatmp, ctrlbt->data, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
    prfmsg(SETSAVD);
  }
  goback();
}

/* Open the miscellaneous settings form. */
void miscoptions(void)
{
  fsdroom(CNFF0, miscfsp, 1);
  sprintf(vdatmp, miscfmt, config.global_max_ip, 0, config.exclude_ip[0], 0, config.exclude_ip[1],
          0, config.exclude_ip[2], 0, config.exclude_ip[3], 0, config.exclude_ip[4], 0,
          config.exclude_ip[5], 0, config.exclude_ip[6], 0, config.exclude_ip[7], 0,
          config.exclude_ip[8], 0, config.exclude_ip[9], 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(miscvfy, miscfinish);
}

/* Validate a field on the miscellaneous settings form. */
int miscvfy(int fldno, char *answer)
{
  char list[100];

  switch (fldno) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
    if (sscanf(answer, "%[0-9*].%[0-9*].%[0-9*].%[0-9*]", list, &list[15], &list[30], &list[45])
        != 4) {
      strcpy(fsdemg, "Invalid format! Enter a string in the format: #.#.#.*");
      return (VFYREJ);
    }
    break;
  }
  return (vfyadn(fldno, answer));
}

/* Process the completed miscellaneous settings form. */
void miscfinish(SHORT save)
{
  setmbk(ctrlmb);
  if (save == 0) prfmsg(NOCHANG);
  else {
    dfaSetBlk(genbb);
    config.global_max_ip = atol(fsdnan(0));
    fsdfxt(1, config.exclude_ip[0], 15);
    fsdfxt(2, config.exclude_ip[1], 15);
    fsdfxt(3, config.exclude_ip[2], 15);
    fsdfxt(4, config.exclude_ip[3], 15);
    fsdfxt(5, config.exclude_ip[4], 15);
    fsdfxt(6, config.exclude_ip[5], 15);
    fsdfxt(7, config.exclude_ip[6], 15);
    fsdfxt(8, config.exclude_ip[7], 15);
    fsdfxt(9, config.exclude_ip[8], 15);
    fsdfxt(10, config.exclude_ip[9], 15);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
    prfmsg(SETSAVD);
  }
  goback();
}

/* Open the key settings form. */
void keyoptions(int add)
{
  char sun[54];  /* Access schedule for Sunday */
  char mon[54];  /* Access schedule for Monday */
  char tue[54];  /* Access schedule for Tuesday */
  char wed[54];  /* Access schedule for Wednesday */
  char thu[54];  /* Access schedule for Thursday */
  char fri[54];  /* Access schedule for Friday */
  char sat[54];  /* Access schedule for Saturday */

  memset(ctrlbt->data, 0, sizeof(struct key_rec));
  if (add != 0) {
    fsdroom(CNF72, keyfsp, 1);
    sprintf(vdatmp, keyfmt, "NEW", 0, "YES", 0, "", 0, "Medium", 0, 120, 0, 0, 0, dots, 0,
            dots, 0, dots, 0, dots, 0, dots, 0, dots, 0, dots, 0);
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(keyvfy, keyfinish);
  }
  else {
    stzcpy(KEYREC->key, strupr(spr("K_%s", cncall())), 30);
    if (dfaAcqGE(NULL, ctrlbt->data, 0) && sameto("K_", KEYREC->key)) {
      fsdroom(CNF72, keyfsp, 1);
      setday(KEYREC->hours, sun);
      setday(KEYREC->hours[1], mon);
      setday(KEYREC->hours[2], tue);
      setday(KEYREC->hours[3], wed);
      setday(KEYREC->hours[4], thu);
      setday(KEYREC->hours[5], fri);
      setday(KEYREC->hours[6], sat);
      sprintf(vdatmp, keyfmt, KEYREC->name, 0, yesno(KEYREC->flags & RECACTIV), 0, KEYREC->desc, 0,
              priorities[KEYREC->priority], 0, KEYREC->radius_minutes, 0, KEYREC->credit_rate,
              0, sun, 0, mon, 0, tue, 0, wed, 0, thu, 0, fri, 0, sat, 0);
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdscb->flddat->flags |= FFFAVD;
      fsdego(keyvfy, keyfinish);
    }
    else {
      prfmsg(KEYNXST);
      prfmsg(KEYNAME);
    }
  }
  cncall();
}

/* Validate a field on the key settings form. */
int keyvfy(int fldno, char *answer)
{
  if (fldno >= 6 && fldno <= 12) {
    fix_hours(answer);
  }
  else if (fldno == 0) {
    dfaSetBlk(ctrlbt);
    if (dfaAcqEQ(vdatmp, spr("K_%s", answer), 0)) {
      strcpy(fsdemg, "That class is already defined!  Please choose a new class.");
      return (VFYREJ);
    }
    return (vfyadn(fldno, strupr(answer)));
  }
  return (vfyadn(fldno, answer));
}

/* Process the completed key settings form. */
void keyfinish(SHORT save)
{
  char hours[54];  /* Schedule of permitted hours */

  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
    memset(ctrlbt->data, 0, sizeof(struct key_rec));
    stzcpy(KEYREC->key, "K_", 3);
    fsdfxt(0, KEYREC->name, 16);
    if (fsdord(1)) KEYREC->flags |= RECACTIV;
    fsdfxt(2, KEYREC->desc, 61);
    KEYREC->priority = fsdord(3);
    fsdfxt(6, hours, 54);
    pack_hours(KEYREC->hours, hours);
    fsdfxt(7, hours, 54);
    pack_hours(KEYREC->hours[1], hours);
    fsdfxt(8, hours, 54);
    pack_hours(KEYREC->hours[2], hours);
    fsdfxt(9, hours, 54);
    pack_hours(KEYREC->hours[3], hours);
    fsdfxt(10, hours, 54);
    pack_hours(KEYREC->hours[4], hours);
    fsdfxt(11, hours, 54);
    pack_hours(KEYREC->hours[5], hours);
    fsdfxt(12, hours, 54);
    pack_hours(KEYREC->hours[6], hours);
    KEYREC->radius_minutes = atol(fsdnan(4));
    KEYREC->credit_rate = atol(fsdnan(5));
    if (KEYREC->create_date == 0) {
      KEYREC->create_date = today();
      KEYREC->create_time = now();
    }
    KEYREC->change_date = today();
    KEYREC->change_time = now();
    dfaSetBlk(ctrlbt);
    if (dfaAcqEQ(vdatmp, ctrlbt->data, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
    prfmsg(SETSAVD);
  }
  goback();
}

/* Open the grant settings form. */
void grantoptions(int add)
{
  char sun[54];  /* Access schedule for Sunday */
  char mon[54];  /* Access schedule for Monday */
  char tue[54];  /* Access schedule for Tuesday */
  char wed[54];  /* Access schedule for Wednesday */
  char thu[54];  /* Access schedule for Thursday */
  char fri[54];  /* Access schedule for Friday */
  char sat[54];  /* Access schedule for Saturday */

  memset(ctrlbt->data, 0, sizeof(struct grant_rec));
  if (add != 0) {
    fsdroom(CNFA0, grantfsp, 1);
    sprintf(vdatmp, grantfmt, "NEW", 0, "YES", 0, "", 0, "", 0, "", 0, "", 0, "", 0, dots, 0,
            dots, 0, dots, 0, dots, 0, dots, 0, dots, 0, dots, 0);
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(grantvfy, grantfinish);
  }
  else {
    stzcpy(GRANT->key, strupr(spr("G_%s", cncall())), 30);
    if (dfaAcqGE(NULL, ctrlbt->data, 0) && sameto("G_", GRANT->key)) {
      fsdroom(CNFA0, grantfsp, 1);
      setday(GRANT->hours, sun);
      setday(GRANT->hours[1], mon);
      setday(GRANT->hours[2], tue);
      setday(GRANT->hours[3], wed);
      setday(GRANT->hours[4], thu);
      setday(GRANT->hours[5], fri);
      setday(GRANT->hours[6], sat);
      sprintf(vdatmp, grantfmt, GRANT->name, 0, yesno(GRANT->flags & RECACTIV), 0, GRANT->desc, 0,
              GRANT->class_name, 0, GRANT->keys, 0, GRANT->keys[1], 0, GRANT->keys[2], 0, sun, 0,
              mon, 0, tue, 0, wed, 0, thu, 0, fri, 0, sat, 0);
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdscb->flddat->flags |= FFFAVD;
      fsdego(grantvfy, grantfinish);
    }
    else {
      prfmsg(GNTNXST);
      prfmsg(GNTNAME);
    }
  }
  cncall();
}

/* Validate a field on the grant settings form. */
int grantvfy(int fldno, char *answer)
{
  if (fldno >= 7 && fldno <= 13) fix_hours(answer);
  else switch (fldno) {
    case 0:
    case 3:
      dfaSetBlk(ctrlbt);
      if (*answer != '\0' && fndcls(answer) == NULL) {
        strcpy(fsdemg, "Class not found!");
        return (VFYREJ);
      }
      if (dfaAcqEQ(vdatmp, spr("G_%s", answer), 0)) {
        strcpy(fsdemg, "Grant Control is already defined!  Please choose a new class.");
        return (VFYREJ);
      }
      return (vfyadn(fldno, strupr(answer)));
    case 4:
    case 5:
    case 6:
      strupr(answer);
    }
  return (vfyadn(fldno, answer));
}

/* Process the completed grant settings form. */
void grantfinish(SHORT save)
{
  char hours[54];  /* Schedule of permitted hours */

  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
    memset(ctrlbt->data, 0, sizeof(struct grant_rec));
    stzcpy(GRANT->key, "G_", 3);
    fsdfxt(0, GRANT->name, 16);
    if (fsdord(1)) GRANT->flags |= RECACTIV;
    fsdfxt(2, GRANT->desc, 61);
    fsdfxt(3, GRANT->class_name, 16);
    fsdfxt(4, GRANT->keys, 16);
    fsdfxt(5, GRANT->keys[1], 16);
    fsdfxt(6, GRANT->keys[2], 16);
    fsdfxt(7, hours, 54);
    pack_hours(GRANT->hours, hours);
    fsdfxt(8, hours, 54);
    pack_hours(GRANT->hours[1], hours);
    fsdfxt(9, hours, 54);
    pack_hours(GRANT->hours[2], hours);
    fsdfxt(10, hours, 54);
    pack_hours(GRANT->hours[3], hours);
    fsdfxt(11, hours, 54);
    pack_hours(GRANT->hours[4], hours);
    fsdfxt(12, hours, 54);
    pack_hours(GRANT->hours[5], hours);
    fsdfxt(13, hours, 54);
    pack_hours(GRANT->hours[6], hours);
    if (GRANT->create_date == 0) {
      GRANT->create_date = today();
      GRANT->create_time = now();
    }
    GRANT->change_date = today();
    GRANT->change_time = now();
    dfaSetBlk(ctrlbt);
    if (dfaAcqEQ(vdatmp, ctrlbt->data, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
    prfmsg(SETSAVD);
  }
  goback();
}

/* Open the lock settings form. */
void lockoptions(int add)
{
  char *expires;

  memset(ctrlbt->data, 0, sizeof(struct lock_rec));
  if (add != 0) {
    fsdroom(CNFB2, lockfsp, 1);
    expires = long_date(ncdate(today()));
    sprintf(vdatmp, lockfmt, "UserID", 0, "YES", 0, "YES", 0, expires, 0, prntim(5, now() + 60), 0);
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(lockvfy, lockfinish);
    galfree(expires);
  }
  else {
    stzcpy(LOCK->key, strupr(spr("U_%s", cncall())), 30);
    if (dfaAcqGE(NULL, ctrlbt->data, 0) && sameto("U_", LOCK->key)) {
      fsdroom(CNFB2, lockfsp, 1);
      expires = long_date(ncdate(LOCK->expire_date));
      sprintf(vdatmp, lockfmt, LOCK->userid, 0, yesno(LOCK->flags & LCKEXP), 0,
              yesno(LOCK->flags & LCKSHOW), 0, expires, 0, nctime(LOCK->expire_time), 0);
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdscb->flddat->flags |= FFFAVD;
      fsdego(lockvfy, lockfinish);
      galfree(expires);
    }
    else {
      prfmsg(LCKNXST);
      prfmsg(LCKNAME);
    }
  }
  cncall();
}

/* Validate a field on the lock settings form. */
int lockvfy(int fldno, char *answer)
{
  char *userid;  /* Account identifier */

  userid = vdatmp;
  switch (fldno) {
  case 0:
    if (*answer != '\0') {
      dfaSetBlk(accbb);
      if (dfaAcqGE(vdatmp, answer, 0)) {
        stzcpy(answer, userid, UIDSIZ);
        dfaSetBlk(ctrlbt);
        if (dfaAcqEQ(vdatmp, spr("U_%s", answer), 0)) {
          strcpy(fsdemg, "That user has a current lock active already!");
          return (VFYREJ);
        }
      }
      else {
        strcpy(fsdemg, "UserID not found!");
        return (VFYREJ);
      }
    }
    break;
  case 4:
    if (*answer != '\0' && dctime(answer) == GCINVALIDDOT) {
      strcpy(fsdemg, "Please enter a time in the 24 hour format- HH:MM:SS");
      return (VFYREJ);
    }
    break;
  case 3:
    if (*answer != '\0' && dcdate(answer) == GCINVALIDDOT) {
      strcpy(fsdemg, "Invalid date!");
      return (VFYREJ);
    }
    break;
  }
  return (vfyadn(fldno, answer));
}

/* Process the completed lock settings form. */
void lockfinish(SHORT save)
{
  char text[30];

  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  if (save == 0) {
    prfmsg(NOCHANG);
    goback();
  }
  else {
    LOCK->flags = 0;
    stzcpy(LOCK->key, "U_", 3);
    fsdfxt(0, LOCK->userid, 30);
    if (fsdord(1)) LOCK->flags |= LCKEXP;
    if (fsdord(2)) LOCK->flags |= LCKSHOW;
    fsdfxt(3, text, 30);
    LOCK->expire_date = dcdate(text);
    fsdfxt(4, text, 30);
    LOCK->expire_time = dctime(text);
    if (LOCK->create_date == 0) {
      LOCK->create_date = today();
      LOCK->create_time = now();
    }
    LOCK->change_date = today();
    LOCK->change_time = now();
    dfaSetBlk(ctrlbt);
    if (dfaAcqEQ(vdatmp, ctrlbt->data, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
    stzcpy(vda->answers, LOCK->reason, 801);
    stzcpy(vda->key, LOCK->key, 32);
    stzcpy(vda->text, spr("Reason for locking %s", LOCK->userid), 51);
    (*bgnedt)(801, vda->answers, 51, vda->text, save_lock_reason, 64);
  }
}

/* Finish the lock reason editor and apply changes if requested. */
static SHORT save_lock_reason(SHORT quit)
{
  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  if (quit == 0) {
    if (dfaAcqEQ(NULL, vda->key, 0)) {
      stzcpy(LOCK->reason, vda->answers, 801);
      dfaUpdate(NULL);
      prfmsg(SETSAVD);
    }
  }
  else prfmsg(NOCHANG);
  goback();
  outprf(usrnum);
  return (1);
}

/* Open the kill settings form. */
void killoptions(void)
{
  fsdroom(CNF80, killfsp, 1);
  sprintf(vdatmp, killfmt, yesno(config.newuser & KILUSER), 0, yesno(config.newuser & KILNAME), 0,
          yesno(config.newuser & KILCOMP), 0, yesno(config.newuser & KILSTRT), 0,
          yesno(config.newuser & KILCITY), 0, yesno(config.newuser & KILCTRY), 0,
          yesno(config.newuser & KILPSWD), 0, config.bad_words, 0, &config.bad_words[78], 0,
          &config.bad_words[156], 0, &config.bad_words[234], 0, &config.bad_words[312], 0,
          &config.bad_words[390], 0, yesno(config.newuser & KILPHONE), 0, config.bad_phones, 0,
          &config.bad_phones[78], 0, &config.bad_phones[156], 0, &config.bad_phones[234], 0,
          &config.bad_phones[312], 0, &config.bad_phones[390], 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(vfyadn, killfinish);
}

/* Process the completed kill settings form. */
void killfinish(SHORT save)
{
  setmbk(ctrlmb);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
    config.newuser &= ~KILSCREEN;
    if (fsdord(0)) config.newuser |= KILUSER;
    if (fsdord(1)) config.newuser |= KILNAME;
    if (fsdord(2)) config.newuser |= KILCOMP;
    if (fsdord(3)) config.newuser |= KILSTRT;
    if (fsdord(4)) config.newuser |= KILCITY;
    if (fsdord(5)) config.newuser |= KILCTRY;
    if (fsdord(6)) config.newuser |= KILPSWD;
    fsdfxt(7, config.bad_words, 77);
    fsdfxt(8, &config.bad_words[78], 77);
    fsdfxt(9, &config.bad_words[156], 77);
    fsdfxt(10, &config.bad_words[234], 77);
    fsdfxt(11, &config.bad_words[312], 77);
    fsdfxt(12, &config.bad_words[390], 77);
    if (fsdord(13)) config.newuser |= KILPHONE;
    fsdfxt(14, config.bad_phones, 77);
    fsdfxt(15, &config.bad_phones[78], 77);
    fsdfxt(16, &config.bad_phones[156], 77);
    fsdfxt(17, &config.bad_phones[234], 77);
    fsdfxt(18, &config.bad_phones[312], 77);
    fsdfxt(19, &config.bad_phones[390], 77);
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
    prfmsg(SETSAVD);
  }
  goback();
}

/* Open the log settings form. */
void logoptions(void)
{
  fsdroom(CNF90, logfsp, 1);
  sprintf(vdatmp, logfmt, yesno(config.options & OPTSINGLE), 0, config.spy_users, 0,
          config.spy_users[1], 0, config.spy_users[2], 0, config.spy_users[3], 0,
          config.spy_users[4], 0, config.spy_users[5], 0, config.spy_users[6], 0,
          config.spy_users[7], 0, config.spy_users[8], 0, config.spy_users[9], 0,
          config.spy_users[10], 0, config.spy_users[11], 0, config.spy_users[12], 0,
          config.spy_users[13], 0, config.spy_users[14], 0, config.spy_users[15], 0,
          config.spy_users[16], 0, config.spy_users[17], 0, config.spy_users[18], 0,
          config.spy_users[19], 0, config.spy_users[20], 0, config.spy_users[21], 0,
          config.spy_users[22], 0, config.spy_users[23], 0, config.spy_users[24], 0,
          config.spy_users[25], 0, config.spy_users[26], 0, config.spy_users[27], 0,
          config.spy_users[28], 0, config.spy_users[29], 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(logvfy, logfinish);
}

/* Validate a field on the log settings form. */
int logvfy(int fldno, char *answer)
{
  char *record;

  record = vdatmp;
  if (fldno >= 1 && fldno <= 30 && *answer != '\0') {
    dfaSetBlk(accbb);
    if (dfaAcqGE(vdatmp, answer, 0)) stzcpy(answer, record, 30);
    else {
      strcpy(fsdemg, "UserID not found!");
      return (VFYREJ);
    }
  }
  return (vfyadn(fldno, answer));
}

/* Process the completed log settings form. */
void logfinish(SHORT save)
{
  int i;
  char *userid;  /* Account identifier */

  setmbk(ctrlmb);
  if (fsdscb->chgcnt == 0 || save == 0) prfmsg(NOCHANG);
  else {
    if (fsdord(0)) config.options |= OPTSINGLE;
    else config.options &= ~OPTSINGLE;
    for (i = 1; i < 31; i++) {
      userid = config.spy_users[i - 1];
      fsdfxt(i, userid, 30);
      if (*userid != '\0' && onsys(userid) && ctrllst[othusn].log == NULL
          && (ctrllst[othusn].log = fopen(create_filename(userid), "at")) != NULL) {
        fprintf(ctrllst[othusn].log, "%s:\n%s - %s: *** STARTED LOGGING ***\n\n", userid,
                ncdate(today()), prntim(12, now()));
        ctrllst[othusn].flags |= USRLOG;
        break;
      }
    }
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
    prfmsg(SETSAVD);
  }
  goback();
}

/* Prepare the access hours field for the editor. */
static void fix_hours(char *text)
{
  int len, i;

  len = strlen(text);
  for (i = 0; i < 53; i++) {
    switch (i) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
    case 11:
    case 13:
    case 15:
    case 17:
    case 19:
    case 22:
    case 25:
    case 28:
    case 30:
    case 32:
    case 34:
    case 36:
    case 38:
    case 40:
    case 42:
    case 44:
    case 46:
    case 49:
    case 52:
      if (i == 1 && (text[i] | 0x20) == 'a') text[i] = 'a';
      else if (i < len && (text[i] | 0x20) == 'x') text[i] = 'x';
      else text[i] = ' ';
      break;
    default:
      text[i] = '.';
      break;
    }
  }
  text[53] = 0;
}

/* Open the pseudo settings form. */
void pseudooptions(void)
{
  fsdroom(CNFC4, pseudofsp, 1);
  sprintf(vdatmp, pseudofmt, config.sex_key, 0, config.ansi_key, 0, config.age_key, 0,
          config.ip_key, 0, config.not_key, 0, config.tcreds_key, 0, config.pcreds_key, 0,
          config.fcreds_key, 0, config.anti_key, 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(pseudovfy, pseudofinish);
}

/* Validate a field on the pseudo settings form. */
int pseudovfy(int fldno, char *answer)
{
  char *p;

  strupr(answer);
  if (fldno <= 2) {
    if (*answer != '\0' && *answer != '_') {
      strcpy(fsdemg, "Pseudo keys MUST begin with the \"_\" character!");
      return (VFYREJ);
    }
    for (p = &answer[1]; *p != '\0'; p++)
      if (!(isalpha(*p))) {
        strcpy(fsdemg,
               "Pseudo keys should only contain alphabetic characters after the underscore!");
        return (VFYREJ);
      }
  }
  switch (fldno) {
  case 0:
    if (!sameas(answer, config.sex_key)) DialCTRL &= ~KEYSEX;
    break;
  case 1:
    if (!sameas(answer, config.ansi_key)) DialCTRL &= ~KEYANSI;
    break;
  case 2:
    if (!sameas(answer, config.age_key)) DialCTRL &= ~KEYAGE;
    break;
  case 3:
    if (!sameas(answer, config.ip_key)) DialCTRL &= ~KEYIP;
    break;
  case 4:
    if (!sameas(answer, config.ip_key)) DialCTRL &= ~KEYNOT;
    break;
  case 5:
    if (!sameas(answer, config.tcreds_key)) DialCTRL &= ~KEYTCREDS;
    break;
  case 6:
    if (!sameas(answer, config.pcreds_key)) DialCTRL &= ~KEYPCREDS;
    break;
  case 7:
    if (!sameas(answer, config.fcreds_key)) DialCTRL &= ~KEYFCREDS;
    break;
  case 8:
    if (!sameas(answer, config.anti_key)) DialCTRL &= ~KEYANTI;
  }
  return (vfyadn(fldno, answer));
}

/* Process the completed pseudo settings form. */
void pseudofinish(SHORT save)
{
  setmbk(ctrlmb);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
    fsdfxt(0, config.sex_key, 9);
    fsdfxt(1, config.ansi_key, 9);
    fsdfxt(2, config.age_key, 9);
    fsdfxt(3, config.ip_key, 9);
    fsdfxt(4, config.not_key, 9);
    fsdfxt(5, config.tcreds_key, 9);
    fsdfxt(6, config.pcreds_key, 9);
    fsdfxt(7, config.fcreds_key, 9);
    fsdfxt(8, config.anti_key, 9);
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
    prfmsg(SETSAVD);
    regpks();
  }
  goback();
}

/* Open the RADIUS settings form. */
void radiusoptions(void)
{
  fsdroom(CNFE0, radiusfsp, 1);
  sprintf(vdatmp, radiusfmt, config.guest_keys, 0, config.guest_keys2, 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(radiusvfy, radiusfinish);
}

/* Validate a field on the RADIUS settings form. */
int radiusvfy(int fldno, char *answer)
{
  char *p;

  strupr(answer);
  switch (fldno) {
  case 0:
  case 1:
    for (p = answer; *p != '\0'; p++) {
      if (!isdigit(*p) && !isalpha(*p) && *p != '_' && *p != ' ') {
        strcpy(fsdemg, spr("Please enter a valid list of keys seperated by spaces!"));
        return (VFYREJ);
      }
    }
  }
  return (vfyadn(fldno, answer));
}

/* Process the completed RADIUS settings form. */
void radiusfinish(SHORT save)
{
  setmbk(ctrlmb);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
    fsdfxt(0, config.guest_keys, 77);
    fsdfxt(1, config.guest_keys2, 77);
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
    prfmsg(SETSAVD);
  }
  goback();
}

/* Process the completed text variable settings form. */
SHORT tvarfinish(SHORT quit)
{
  setmbk(ctrlmb);
  dfaSetBlk(ctrlbt);
  if (!quit) {
    memset(ctrlbt->data, 0, RECSIZ);
    dfaAcqEQ(NULL, vda->key, 0);
    stzcpy(NOTE->key, vda->key, 32);
    stzcpy(NOTE->text, vda->answers, 881);
    if (NOTE->create_date == 0) {
      NOTE->create_date = today();
      NOTE->create_time = now();
    }
    NOTE->change_date = today();
    NOTE->change_time = now();
    if (dfaAcqEQ(vdatmp, vda->key, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
    prfmsg(SETSAVD);
  }
  else prfmsg(NOCHANG);
  goback();
  outprf(usrnum);
  return (1);
}

/* Record a diagnostic for the RADIUS handler. */
void DebugLog(char *format, ...) // a line for a debugger
{
  static char line[512];
  va_list args;

  va_start(args, format);
  vsprintf(line, format, args);
  strcat(line, "\n");
  OutputDebugString(line);
}

/* Check the connection limit for this IP address. */
GBOOL at_maxfromip(char *ip, int limit) // are there "limit" users from this address, which may have wildcards?
{
  GBOOL full;
  int unum, saved, count, stars, i;
  char address[20];  /* Address used for matching */

  full = FALSE;
  saved = usrnum;
  count = 0;
  stars = 0;
  for (i = 0; i < strlen(ip); i++)
    if (ip[i] == '*') stars++;
  for (unum = 0; unum < nterms; unum++) {
    switch (usroff(unum)->usrcls) {
    case VACANT:
      break;
    default:
      curusr(unum);
      strcpy(address, tvar_ipaddr());
      if (stars == 0 && sameas(address, ip)) {
        count++;
        if (count == limit) full = TRUE;
      }
      else if (stars != 0) {
        for (i = strlen(address); i > 0 && stars != 0; i--)
          if (address[i] == '.') stars--;
        if (stars == 1) strcpy(address + i, "*");
        else if (stars == 2) strcpy(address + i, "*.*");
        else if (stars == 3) strcpy(address + i, "*.*.*");
        if (sameas(address, ip)) {
          count++;
          if (count == limit) full = TRUE;
        }
      }
    }
  }
  curusr(saved);
  return (full);
}

/* Test whether the address is exempt from the connection limit. */
int excluded_ip(char *address) // is the address, or a pattern that fits it, excluded from the global limit?
{
  UCHAR k, len, part, start, i;
  int first, second, third, fourth;
  char octets[4][20];
  char excluded[4][20];

  len = strlen(address);
  start = 0;
  part = 0;
  for (i = 0; i < len; i++) {
    if (address[i] == '.') {
      address[i] = '\0';
      strcpy(octets[part], &address[start]);
      part++;
      start = i + 1;
      address[i] = '.';
    }
  }
  strcpy(octets[part], &address[start]);
  for (i = 0; i < 10; i++) {
    if (sameas(config.exclude_ip[i], address)) return (1);
    len = strlen(config.exclude_ip[i]);
    start = 0;
    part = 0;
    for (k = 0; k < len; k++) {
      if (config.exclude_ip[i][k] == '.') {
        config.exclude_ip[i][k] = '\0';
        strcpy(excluded[part], &config.exclude_ip[i][start]);
        part++;
        start = k + 1;
        config.exclude_ip[i][k] = '.';
      }
    }
    strcpy(excluded[part], &config.exclude_ip[i][start]);
    if (sameas(excluded[0], octets[0]) || sameas(excluded[0], "*") || sameas(octets[0], "*"))
      first = 1;
    else first = 0;
    if (sameas(excluded[1], octets[1]) || sameas(excluded[1], "*") || sameas(octets[1], "*"))
      second = 1;
    else second = 0;
    if (sameas(excluded[2], octets[2]) || sameas(excluded[2], "*") || sameas(octets[2], "*"))
      third = 1;
    else third = 0;
    if (sameas(excluded[3], octets[3]) || sameas(excluded[3], "*") || sameas(octets[3], "*"))
      fourth = 1;
    else fourth = 0;
    if (first == 1 && second == 1 && third == 1 && fourth == 1) return (1);
  }
  return (0);
}
