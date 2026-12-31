/****************************************************************************/
/*     File: CTRLEDIT.C                                                     */
/*  Purpose: DialSoft CONTROL - text variables and full screen editors      */
/****************************************************************************/

#include "CONTROL.H"

char no_hours[54] =
    ". . . . . . . . . . .. .. .. . . . . . . . . . .. .."; // a day with every hour off

/****************************************************************************/
/* Text variables                                                           */
/****************************************************************************/

#ifdef GCWINNT
/* Return the percentage of controlled lines currently occupied. */
SHORT percent_full(void) // percentage of controlled lines in use
#else
/* Return the percentage of controlled lines currently occupied. */
int percent_full(void) // percentage of controlled lines in use
#endif
{
#ifdef GCWINNT
  SHORT busy;  /* Number of occupied controlled lines */
#else
  int busy;  /* Number of occupied controlled lines */
#endif

  busy = 0;
  for (othusn = 0; othusn < nterms; othusn++)
#ifdef GCWINNT
    if (usroff(othusn)->usrcls >= BBSPRV && ctlusr[othusn].state & LINECTL) busy++;
#else
    if (user[othusn].class >= BBSPRV && ctlusr[othusn].state & LINECTL) busy++;
#endif
  return (ctl.controlled != 0 ? busy * 100 / ctl.controlled : 0);
}

/* Return the elapsed idle time for text substitution. */
char *tvar_idle(void)
{
  int hours, minutes, seconds;

  seconds = ctlusr[usrnum].idle_secs;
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
  if (ctlusr[usrnum].priority < 0 || ctlusr[usrnum].priority > 4) ctlusr[usrnum].priority = 0;
  return (priority_names[ctlusr[usrnum].priority]);
}

/* Return the connecting host name for text substitution. */
char *tvar_fromhost(void)
{
  int host;  /* Host selected for the connection */

  IPREC->name[0] = '\0';
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (ctlusr[usrnum].flags & USRKNOWN && find_ip(&host))
    ;
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
  return (IPREC->name);
}

/* Return the percentage of busy lines for text substitution. */
char *tvar_full(void)
{
  return (spr("%d", percent_full()));
}

/* Return the bump score for text substitution. */
char *tvar_kill(void)
{
  return (l2as((long)ctlusr[usrnum].bump_score));
}

/* Return the combined line and key credit rate for text substitution. */
char *tvar_creditrate(void)
{
  return (l2as((long)ctlusr[usrnum].line_rate + (long)ctlusr[usrnum].key_rate));
}

/* Return the caller IP address for text substitution. */
char *tvar_ipaddress(void)
{
  char *ip;  /* IP address under consideration */

#ifdef GCWINNT
  stzcpy(vdatmp, tcpip_var, 200);
  ip = spr("%s", xlttxv(vdatmp, 200));
  if (sameas("0.0.0.0", ip)) return ("");
  return (ip);
#else
  stzcpy(&vdatmp[vdasiz - 300], tcpip_var, 200);
  ip = spr("%s", xlttxv(&vdatmp[vdasiz - 300], 200));
  return (sameas("0.0.0.0", ip) ? "" : ip);
#endif
}

/* Return the call count for this line in the low speed group for text
 * substitution. */
char *tvar_calls(void)
{
  return (spr("%d", ctlusr[usrnum].calls_low));
}

/* Return the average speed for this line in the low speed group for text
 * substitution. */
char *tvar_avgbaud(void)
{
#ifdef GCWINNT
  if (ctlusr[usrnum].calls_low != 0)
    return (round_baud(ctlusr[usrnum].baud_low / ctlusr[usrnum].calls_low));
  return ("0");
#else
  return (ctlusr[usrnum].calls_low != 0
              ? round_baud(ctlusr[usrnum].baud_low / ctlusr[usrnum].calls_low)
              : "0");
#endif
}

/* Return the usage time for this line in the low speed group for text
 * substitution. */
char *tvar_use(void)
{
  return (spr("%u", ctlusr[usrnum].minutes_low));
}

/* Return the average call duration for this line in the low speed group for
 * text substitution. */
char *tvar_avgtime(void)
{
#ifdef GCWINNT
  if (ctlusr[usrnum].calls_low != 0)
    return (spr("%u", ctlusr[usrnum].minutes_low / ctlusr[usrnum].calls_low));
  return ("0");
#else
  return (ctlusr[usrnum].calls_low != 0
              ? spr("%u", ctlusr[usrnum].minutes_low / ctlusr[usrnum].calls_low)
              : "0");
#endif
}

/* Return the call count for this line in the high speed group for text
 * substitution. */
char *tvar_calls14(void)
{
  return (spr("%u", ctlusr[usrnum].calls_high));
}

/* Return the average speed for this line in the high speed group for text
 * substitution. */
char *tvar_avgbaud14(void)
{
#ifdef GCWINNT
  if (ctlusr[usrnum].calls_high != 0)
    return (round_baud(ctlusr[usrnum].baud_high / ctlusr[usrnum].calls_high));
  return ("0");
#else
  return (ctlusr[usrnum].calls_high != 0
              ? round_baud(ctlusr[usrnum].baud_high / ctlusr[usrnum].calls_high)
              : "0");
#endif
}

/* Return the usage time for this line in the high speed group for text
 * substitution. */
char *tvar_use14(void)
{
  return (spr("%u", ctlusr[usrnum].minutes_high));
}

/* Return the average call duration for this line in the high speed group for
 * text substitution. */
char *tvar_avgtime14(void)
{
#ifdef GCWINNT
  if (ctlusr[usrnum].calls_high != 0)
    return (spr("%u", ctlusr[usrnum].minutes_high / ctlusr[usrnum].calls_high));
  return ("0");
#else
  return (ctlusr[usrnum].calls_high != 0
              ? spr("%u", ctlusr[usrnum].minutes_high / ctlusr[usrnum].calls_high)
              : "0");
#endif
}

/* Return the call count for this line for text substitution. */
char *tvar_callsline(void)
{
  return (spr("%u", ctlusr[usrnum].calls_high + ctlusr[usrnum].calls_low));
}

/* Return the average speed for this line for text substitution. */
char *tvar_avgbaudline(void)
{
#ifdef GCWINNT
  if (ctlusr[usrnum].calls_low + ctlusr[usrnum].calls_high != 0)
    return (round_baud((ctlusr[usrnum].baud_low + ctlusr[usrnum].baud_high)
                       / (ctlusr[usrnum].calls_low + ctlusr[usrnum].calls_high)));
  return ("0");
#else
  return (ctlusr[usrnum].calls_low + ctlusr[usrnum].calls_high != 0
              ? round_baud((ctlusr[usrnum].baud_low + ctlusr[usrnum].baud_high)
                           / (ctlusr[usrnum].calls_low + ctlusr[usrnum].calls_high))
              : "0");
#endif
}

/* Return the usage time for this line for text substitution. */
char *tvar_useline(void)
{
  return (spr("%u", ctlusr[usrnum].minutes_high + ctlusr[usrnum].minutes_low));
}

/* Return the average call duration for this line for text substitution. */
char *tvar_avgtimeline(void)
{
#ifdef GCWINNT
  if (ctlusr[usrnum].calls_low + ctlusr[usrnum].calls_high > 0)
    return (spr("%u", (ctlusr[usrnum].minutes_low + ctlusr[usrnum].minutes_high)
                          / (ctlusr[usrnum].calls_low + ctlusr[usrnum].calls_high)));
  return ("0");
#else
  return (ctlusr[usrnum].calls_low + ctlusr[usrnum].calls_high > 0
              ? spr("%u", (ctlusr[usrnum].minutes_low + ctlusr[usrnum].minutes_high)
                              / (ctlusr[usrnum].calls_low + ctlusr[usrnum].calls_high))
              : "0");
#endif
}

/* Return the call count across all lines in the low speed group for text
 * substitution. */
char *tvar_tcalls(void)
{
  unsigned total;
  int i;

  total = 0;
  for (i = 0; i < nterms; i++) total += ctlusr[i].calls_low;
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
      calls += ctlusr[i].calls_low;
      total += ctlusr[i].baud_low;
    }
#ifdef GCWINNT
  if (calls != 0L) return (round_baud((unsigned)(total / calls)));
  return ("0");
#else
  return (calls != 0L ? round_baud((unsigned)(total / calls)) : "0");
#endif
}

/* Return the usage time across all lines in the low speed group for text
 * substitution. */
char *tvar_tuse(void)
{
  long total;
  int i;

  total = 0L;
  for (i = 0; i < nterms; i++) total += ctlusr[i].minutes_low;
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
    calls += ctlusr[i].calls_low;
    total += ctlusr[i].minutes_low;
  }
#ifdef GCWINNT
  if (calls != 0L) return (spr("%u", (unsigned)(total / calls)));
  return ("0");
#else
  return (calls != 0L ? spr("%u", (unsigned)(total / calls)) : "0");
#endif
}

/* Return the call count across all lines in the high speed group for text
 * substitution. */
char *tvar_tcalls14(void)
{
  unsigned total;
  int i;

  total = 0;
  for (i = 0; i < nterms; i++) total += ctlusr[i].calls_high;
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
      calls += ctlusr[i].calls_high;
      total += ctlusr[i].baud_high;
    }
#ifdef GCWINNT
  if (calls != 0L) return (round_baud((unsigned)(total / calls)));
  return ("0");
#else
  return (calls != 0L ? round_baud((unsigned)(total / calls)) : "0");
#endif
}

/* Return the usage time across all lines in the high speed group for text
 * substitution. */
char *tvar_tuse14(void)
{
  long total;
  int i;

  total = 0L;
  for (i = 0; i < nterms; i++) total += ctlusr[i].minutes_high;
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
    calls += ctlusr[i].calls_high;
    total += ctlusr[i].minutes_high;
  }
#ifdef GCWINNT
  if (calls != 0L) return (spr("%u", (unsigned)(total / calls)));
  return ("0");
#else
  return (calls != 0L ? spr("%u", (unsigned)(total / calls)) : "0");
#endif
}

/* Return the call count across all lines for text substitution. */
char *tvar_totalcalls(void)
{
  unsigned long calls;
  int i;

  calls = 0L;
  for (i = 0; i < nterms; i++) calls += ctlusr[i].calls_low + ctlusr[i].calls_high;
#ifdef GCWINNT
  if (calls != 0L) return (ul2as(calls));
  return ("0");
#else
  return (calls != 0L ? ul2as(calls) : "0");
#endif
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
      calls += ctlusr[i].calls_low + ctlusr[i].calls_high;
      total += ctlusr[i].baud_low + ctlusr[i].baud_high;
    }
#ifdef GCWINNT
  if (calls != 0L) return (round_baud(total / calls));
  return ("0");
#else
  return (calls != 0L ? round_baud(total / calls) : "0");
#endif
}

/* Return the usage time across all lines for text substitution. */
char *tvar_totaluse(void)
{
  unsigned long total;
  int i;

  total = 0L;
  for (i = 0; i < nterms; i++) total += ctlusr[i].minutes_high + ctlusr[i].minutes_low;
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
    calls += ctlusr[i].calls_low + ctlusr[i].calls_high;
    total += ctlusr[i].minutes_low + ctlusr[i].minutes_high;
  }
#ifdef GCWINNT
  if (calls != 0L) return (ul2as(total / calls));
  return ("0");
#else
  return (calls != 0L ? ul2as(total / calls) : "0");
#endif
}

/* Return the low connection speed for text substitution. */
char *tvar_lowbaud(void)
{
  return (spr("%u", ctlusr[usrnum].min_baud));
}

/* Return the high connection speed for text substitution. */
char *tvar_highbaud(void)
{
  return (spr("%u", ctlusr[usrnum].max_baud));
}

/* Return the lowest recorded speed for text substitution. */
char *tvar_lowestbaud(void)
{
  unsigned lowest;
  int i;

  lowest = 0;
  for (i = 0; i < nterms; i++)
    if ((ctlusr[i].min_baud < lowest || lowest == 0) && ctlusr[i].min_baud != 0)
      lowest = ctlusr[i].min_baud;
  return (spr("%u", lowest));
}

/* Return the highest recorded speed for text substitution. */
char *tvar_highestbaud(void)
{
  unsigned highest;
  int i;

  highest = 0;
  for (i = 0; i < nterms; i++)
    if (ctlusr[i].max_baud > highest) highest = ctlusr[i].max_baud;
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
  return (usrnum == nterms ? "System Console" : group_names[grtype[grpnum[usrnum]]]);
}

/* Return the channel status for text substitution. */
char *tvar_chanstatus(void)
{
  if (rsmodes[usrnum] == BUSYRS) return ("BUSY-OUT");
  if (rsmodes[usrnum] == NANSRS) return ("NO ANSWER");
#ifdef GCWINNT
  if (usroff(usrnum)->usrcls == VACANT) return ("VACANT");
#else
  if (user[usrnum].class == VACANT) return ("VACANT");
#endif
  if (othusn >= 0 && othusn < nterms) {
    othuap = uacoff(othusn);
#ifdef GCWINNT
    othusp = usroff(othusn);
#else
    othusp = &user[othusn];
#endif
    if (usrptr->flags & INVISB && !othkey(config.master_key)) return ("VACANT");
  }
#ifdef GCWINNT
  if (usroff(usrnum)->usrcls == BBSPRV) return ("PRIVATE CLASS");
  return ("IN USE");
#else
  return (user[usrnum].class == BBSPRV ? "PRIVATE CLASS" : "IN USE");
#endif
}

/* Return the channel occupancy for text substitution. */
char *tvar_chaninuse(void)
{
  int i, count;

  count = 0;
  for (i = 0; i < nterms; i++)
#ifdef GCWINNT
    if (usroff(i)->usrcls > VACANT && (haskey(config.master_key) || !(usroff(i)->flags & INVISB)))
      count++;
#else
    if (user[i].class > VACANT && (haskey(config.master_key) || !(user[i].flags & INVISB))) count++;
#endif
  return (spr("%d", count));
}

/* Advance rotating text list 1 and return its next entry. */
char *tvar_cycle1(void)
{
#ifdef GCWINNT
  static int position = 0;  /* Cursor in the current entry */
#else
  static int position;  /* Cursor in the current entry */
#endif

  return (cycle_text(1, &position));
}

/* Advance rotating text list 2 and return its next entry. */
char *tvar_cycle2(void)
{
#ifdef GCWINNT
  static int position = 0;  /* Cursor in the current entry */
#else
  static int position;  /* Cursor in the current entry */
#endif

  return (cycle_text(2, &position));
}

/* Advance rotating text list 3 and return its next entry. */
char *tvar_cycle3(void)
{
#ifdef GCWINNT
  static int position = 0;  /* Cursor in the current entry */
#else
  static int position;  /* Cursor in the current entry */
#endif

  return (cycle_text(3, &position));
}

/* Advance rotating text list 4 and return its next entry. */
char *tvar_cycle4(void)
{
#ifdef GCWINNT
  static int position = 0;  /* Cursor in the current entry */
#else
  static int position;  /* Cursor in the current entry */
#endif

  return (cycle_text(4, &position));
}

/* Advance rotating text list 5 and return its next entry. */
char *tvar_cycle5(void)
{
#ifdef GCWINNT
  static int position = 0;  /* Cursor in the current entry */
#else
  static int position;  /* Cursor in the current entry */
#endif

  return (cycle_text(5, &position));
}

/* Return the unread mail count for text substitution. */
char *tvar_newmails(void)
{
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
  memset(ctlbt->data, 0, sizeof(struct time_rec));
  dfaAcqEQ(NULL, spr("T_%s", usaptr->userid), 0);
  dfaRstBlk();
#else
  setbtv(ctlbt);
  setmem(ctlbt->data, TIMSIZ, 0);
  acqbtv(NULL, spr("T_%s", usaptr->userid), 0);
  rstbtv();
#endif
  return (edit_number(TIMREC->total_mail));
}

/* Return the mail count for text substitution. */
char *tvar_totalmails(void)
{
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
  memset(ctlbt->data, 0, sizeof(struct time_rec));
  dfaAcqEQ(NULL, spr("T_%s", usaptr->userid), 0);
  dfaRstBlk();
#else
  setbtv(ctlbt);
  setmem(ctlbt->data, TIMSIZ, 0);
  acqbtv(NULL, spr("T_%s", usaptr->userid), 0);
  rstbtv();
#endif
  return (edit_number(TIMREC->new_mail));
}

/* Return the next pipe-delimited entry and advance the cursor. */
char *cycle_text(int number, int *position) // next part of a "|" separated text
{
  char *start, *end;
  int n;

  n = 0;
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  sprintf(ctlbt->data, "V_CYCLE%d", number);
#ifdef GCWINNT
  if (dfaAcqEQ(NULL, ctlbt->data, 0)) {
#else
  if (acqbtv(NULL, ctlbt->data, 0)) {
#endif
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
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
    (*position)++;
    return (start);
  }
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
  return ("");
}

/* Format the connection speed using the nearest standard rate. */
char *round_baud(unsigned long baud) // nearest standard speed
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
void pack_hours(char *hours, char *text)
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

/* Expand an access schedule into editable time ranges. */
void unpack_hours(char *hours, char *text)
{
#ifdef GCWINNT
  memset(text, '.', 52);
#else
  setmem(text, 52, '.');
#endif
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

/* Open the main editor. */
void edit_main(void)
{
  fsdroom(CNF17, main_spec, 1);
  sprintf(vdatmp, main_fmt, config.actcod, 0, config.master_key, 0, yesno(config.options & OPTLOG),
          0, config.line_free_key, 0, config.class_free_key, 0, config.idle_free_key, 0,
          config.invisible_key, 0, config.protect_key, 0, yesno(config.options & OPTPROT), 0,
          config.dup_fields, 0, config.max_logons, 0, bump_type_names[config.bump_type], 0,
          config.bump_minutes, 0, config.lock_minutes, 0, yesno(config.options & OPTGHOST), 0,
          config.ad_file, 0, yesno(config.options & OPTADON), 0, yesno(config.options & OPTADOFF),
          0, ip_field_names[config.ip_field], 0, yesno(config.options & OPTWARN), 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  if (check_code(config.actcod)) fsdscb->flddat->flags |= FFFAVD;
  fsdego(verify_main, save_main);
}

/* Validate a field in the main editor. */
int verify_main(int fldno, char *answer)
{
  char *p;

  strupr(answer);
  switch (fldno) {
  case 0:
    if (*answer == '\0') break;
    if (ctl.tries < 3 && check_code(answer)) {
      ctl_flags |= CTLOPEN;
      ctl_flags &= ~CTLDEMO;
      strcpy(fsdemg, "Thank you for registering!");
      fsdscb->flddat->flags |= FFFAVD;
      break;
    }
    ctl.tries++;
    switch (ctl.tries) {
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
      ctl.tries = 3;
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

#ifdef GCWINNT
/* Finish the main editor and apply changes if requested. */
void save_main(SHORT save)
#else
/* Finish the main editor and apply changes if requested. */
void save_main(int save)
#endif
{
  setmbk(ctlmb);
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
#ifdef GCWINNT
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
#else
    setbtv(genbb);
    if (acqbtv(vdatmp, &config, 0)) upvbtv(&config, sizeof(config));
#endif
    prfmsg(SETSAVD);
  }
  main_prompt();
}

/* Open the commands editor. */
void edit_commands(void)
{
  fsdroom(CNFD4, commands_spec, 1);
  sprintf(vdatmp, commands_fmt, config.class_cmd, 0, config.class_key, 0, config.idle_cmd, 0,
          config.idle_key, 0, config.baud_cmd, 0, config.baud_key, 0, config.baud2_cmd, 0,
          config.baud2_key, 0, config.time_cmd, 0, config.time_key, 0, config.month_cmd, 0,
          config.month_key, 0, config.mail_cmd, 0, config.mail_key, 0, config.line_cmd, 0,
          config.line_key, 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(verify_command, save_commands);
}

/* Validate a field in the command editor. */
int verify_command(int fldno, char *answer)
{
  strupr(answer);
  return (vfyadn(fldno, answer));
}

#ifdef GCWINNT
/* Finish the commands editor and apply changes if requested. */
void save_commands(SHORT save)
#else
/* Finish the commands editor and apply changes if requested. */
void save_commands(int save)
#endif
{
  setmbk(ctlmb);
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
#ifdef GCWINNT
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
#else
    setbtv(genbb);
    if (acqbtv(vdatmp, &config, 0)) upvbtv(&config, sizeof(config));
#endif
    prfmsg(SETSAVD);
  }
  main_prompt();
}

/* Open the newuser editor. */
void edit_newuser(void)
{
  fsdroom(CNF21, newuser_spec, 1);
  sprintf(vdatmp, newuser_fmt, yesno(config.newuser & NEWRULES), 0,
          newuser_punish_names[config.newuser_punish], 0, yesno(config.newuser & NEWFIRST), 0,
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
  fsdego(verify_newuser, save_newuser);
}

/* Validate a field in the newuser editor. */
int verify_newuser(int fldno, char *answer)
{
  char *p;
  struct usracc *account;  /* Account being checked */

  account = (struct usracc *)vdatmp;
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
#ifdef GCWINNT
    dfaSetBlk(accbb);
    if (dfaAcqGE(vdatmp, answer, 0)) {
#else
    setbtv(accbb);
    if (agebtv(vdatmp, answer, 0)) {
#endif
      stzcpy(answer, account->userid, UIDSIZ);
      break;
    }
    strcpy(fsdemg, "UserID not found!");
    return (VFYREJ);
  }
  return (vfyadn(fldno, answer));
}

#ifdef GCWINNT
/* Finish the newuser editor and apply changes if requested. */
void save_newuser(SHORT save)
#else
/* Finish the newuser editor and apply changes if requested. */
void save_newuser(int save)
#endif
{
  setmbk(ctlmb);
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
#ifdef GCWINNT
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
#else
    setbtv(genbb);
    if (acqbtv(vdatmp, &config, 0)) upvbtv(&config, sizeof(config));
#endif
    prfmsg(SETSAVD);
  }
  main_prompt();
}

/* Open the line editor. */
void edit_line(int add)
{
#ifdef GCWINNT
  memset(ctlbt->data, 0, sizeof(struct line_rec));
#else
  setmem(ctlbt->data, DATSIZ, 0);
#endif
  if (add != 0) {
    fsdroom(CNF32, line_spec, 1);
    sprintf(vdatmp, line_fmt, "NEW", 0, "YES", 0, "", 0, "", 0, "", 0, "", 0, "YES", 0, "YES", 0,
            "YES", 0, "", 0, "", 0, "", 0, 300, 0, 0, 0, 30, 0, 0, 0, 0, 0, 0, 0);
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(verify_line, save_line);
  }
  else {
    stzcpy(LINE->key, strupr(spr("L_%s", cncall())), 30);
#ifdef GCWINNT
    if (dfaAcqGE(NULL, ctlbt->data, 0) && sameto("L_", LINE->key)) {
#else
    if (agebtv(NULL, ctlbt->data, 0) && sameto("L_", LINE->key)) {
#endif
      fsdroom(CNF32, line_spec, 1);
      sprintf(vdatmp, line_fmt, LINE->name, 0, yesno(LINE->flags & RECACTIV), 0, LINE->desc, 0,
              LINE->channels, 0, LINE->accept_keys, 0, LINE->reject_keys, 0,
              yesno(LINE->flags & LINFULL), 0, yesno(LINE->flags & LINCLASS), 0,
              yesno(LINE->flags & LINCS), 0, LINE->give_keys, 0, LINE->give_keys[1], 0,
              LINE->give_keys[2], 0, LINE->min_baud, 0, LINE->max_time, 0, LINE->min_time, 0,
              LINE->idle_limit, 0, LINE->credit_rate, 0, LINE->full_percent, 0);
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdscb->flddat->flags |= FFFAVD;
      fsdego(verify_line, save_line);
    }
    else {
      prfmsg(LINNXST);
      prfmsg(LINNAME);
    }
  }
  cncall();
}

/* Validate a field in the line editor. */
int verify_line(int fldno, char *answer)
{
  char *start, *p;
  int first, last;
  int count;
  char list[62];

  switch (fldno) {
  case 0:
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
#else
    setbtv(ctlbt);
#endif
    strupr(answer);
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, spr("L_%s", answer), 0)) {
#else
    if (acqbtv(NULL, spr("L_%s", answer), 0)) {
#endif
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

#ifdef GCWINNT
/* Finish the line editor and apply changes if requested. */
void save_line(SHORT save)
#else
/* Finish the line editor and apply changes if requested. */
void save_line(int save)
#endif
{
  setmbk(ctlmb);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
#ifdef GCWINNT
    memset(ctlbt->data, 0, sizeof(struct line_rec));
#else
    setmem(ctlbt->data, DATSIZ, 0);
#endif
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
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
    if (dfaAcqEQ(vdatmp, ctlbt->data, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
#else
    setbtv(ctlbt);
    if (acqbtv(vdatmp, ctlbt->data, 0)) dupdbtv(NULL);
    else dinsbtv(NULL);
#endif
    prfmsg(UPDNOTE);
    ctl_flags |= CTLUPD;
    prfmsg(SETSAVD);
  }
  main_prompt();
}

/* Open the class editor. */
void edit_class(int add)
{
  char sun[54];  /* Access schedule for Sunday */
  char mon[54];  /* Access schedule for Monday */
  char tue[54];  /* Access schedule for Tuesday */
  char wed[54];  /* Access schedule for Wednesday */
  char thu[54];  /* Access schedule for Thursday */
  char fri[54];  /* Access schedule for Friday */
  char sat[54];  /* Access schedule for Saturday */

#ifdef GCWINNT
  memset(ctlbt->data, 0, sizeof(struct class_rec));
#else
  setmem(ctlbt->data, DATSIZ, 0);
#endif
  if (add != 0) {
    fsdroom(CNF50, class_spec, 1);
    sprintf(vdatmp, class_fmt, "NEW", 0, "YES", 0, "", 0, 255, 0, 5, 0, 5, 0, no_hours, 0, no_hours,
            0, no_hours, 0, no_hours, 0, no_hours, 0, no_hours, 0, no_hours, 0);
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(verify_class, save_class);
  }
  else {
    stzcpy(CLASS->key, strupr(spr("C_%s", cncall())), 30);
#ifdef GCWINNT
    if (dfaAcqGE(NULL, ctlbt->data, 0) && sameto("C_", CLASS->key)) {
#else
    if (agebtv(NULL, ctlbt->data, 0) && sameto("C_", CLASS->key)) {
#endif
      fsdroom(CNF50, class_spec, 1);
      unpack_hours(CLASS->hours, sun);
      unpack_hours(CLASS->hours[1], mon);
      unpack_hours(CLASS->hours[2], tue);
      unpack_hours(CLASS->hours[3], wed);
      unpack_hours(CLASS->hours[4], thu);
      unpack_hours(CLASS->hours[5], fri);
      unpack_hours(CLASS->hours[6], sat);
      sprintf(vdatmp, class_fmt, CLASS->name, 0, yesno(CLASS->flags & RECACTIV), 0, CLASS->desc, 0,
              CLASS->unlocked_limit, 0, CLASS->locked_limit, 0, CLASS->full_limit, 0, sun, 0, mon,
              0, tue, 0, wed, 0, thu, 0, fri, 0, sat, 0);
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdscb->flddat->flags |= FFFAVD;
      fsdego(verify_class, save_class);
    }
    else {
      prfmsg(CLSNXST);
      prfmsg(CLSNAME);
    }
  }
  cncall();
}

/* Validate a field in the class editor. */
int verify_class(int fldno, char *answer)
{
  if (fldno >= 6 && fldno <= 12) fix_hours(answer);
  else if (fldno == 0) {
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
#else
    setbtv(ctlbt);
#endif
    if (*answer != '\0' && fndcls(answer) == NULL) {
      strcpy(fsdemg, "Class not found!");
      return (VFYREJ);
    }
#ifdef GCWINNT
    if (dfaAcqEQ(vdatmp, spr("C_%s", answer), 0)) {
#else
    if (acqbtv(vdatmp, spr("C_%s", answer), 0)) {
#endif
      strcpy(fsdemg, "That class is already defined!  Please choose a new class.");
      return (VFYREJ);
    }
    return (vfyadn(fldno, strupr(answer)));
  }
  return (vfyadn(fldno, answer));
}

#ifdef GCWINNT
/* Finish the class editor and apply changes if requested. */
void save_class(SHORT save)
#else
/* Finish the class editor and apply changes if requested. */
void save_class(int save)
#endif
{
  char hours[54];  /* Schedule of permitted hours */

  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
#ifdef GCWINNT
    memset(ctlbt->data, 0, sizeof(struct class_rec));
#else
    setmem(ctlbt->data, DATSIZ, 0);
#endif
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
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
    if (dfaAcqEQ(vdatmp, ctlbt->data, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
#else
    setbtv(ctlbt);
    if (acqbtv(vdatmp, ctlbt->data, 0)) dupdbtv(NULL);
    else dinsbtv(NULL);
#endif
    prfmsg(SETSAVD);
  }
  main_prompt();
}

/* Open the rodent editor. */
void edit_rodent(void)
{
  fsdroom(CNF43, rodent_spec, 1);
  sprintf(vdatmp, rodent_fmt, yesno(config.rodent & TELEPROT), 0, config.tele_module, 0,
          config.input_limit, 0, config.enter_limit, 0, rodent_punish_names[config.input_punish], 0,
          config.page_limit, 0, rodent_punish_names[config.page_punish], 0, config.lockout_len, 0,
          yesno(config.rodent & PAGEBUSY), 0, yesno(config.rodent & PAGENONE), 0,
          yesno(config.rodent & LOGBADPW), 0, yesno(config.rodent & LOGSUSP), 0,
          config.bad_pswd_max, 0, config.pswd_lock_len, 0, yesno(config.rodent & DUPNAME), 0,
          yesno(config.rodent & DUPCOMP), 0, yesno(config.rodent & DUPSTRT), 0,
          yesno(config.rodent & DUPCITY), 0, yesno(config.rodent & DUPCTRY), 0,
          yesno(config.rodent & DUPPHONE), 0, yesno(config.rodent & DUPBIRTH), 0,
          yesno(config.rodent & DUPPSWD), 0, yesno(config.rodent & DUPEXACT), 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(verify_rodent, save_rodent);
}

/* Validate a field in the rodent editor. */
int verify_rodent(int fldno, char *answer)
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

#ifdef GCWINNT
/* Finish the rodent editor and apply changes if requested. */
void save_rodent(SHORT save)
#else
/* Finish the rodent editor and apply changes if requested. */
void save_rodent(int save)
#endif
{
  setmbk(ctlmb);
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
    hook_teleconf();
#ifdef GCWINNT
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
#else
    setbtv(genbb);
    if (acqbtv(vdatmp, &config, 0)) upvbtv(&config, sizeof(config));
#endif
    prfmsg(SETSAVD);
  }
  main_prompt();
}

/* Open the ip editor. */
void edit_ip(int add)
{
#ifdef GCWINNT
  memset(ctlbt->data, 0, sizeof(struct ip_rec));
#else
  setmem(ctlbt->data, DATSIZ, 0);
#endif
  if (add != 0) {
    fsdroom(CNF61, ip_spec, 1);
    sprintf(vdatmp, ip_fmt, "127.0.0.*", 0, "YES", 0, "YES", 0, "1-255", 0, "Name", 0, "Domain.com",
            0, "127.0.0.1", 0, "SYSOP", 0, "", 0, "", 0, "NO", 0, "", 0, "NO", 0, "", 0, "", 0, "",
#ifdef GCWINNT
            0, 0L, 0, 0L, 0);
#else
            0, 0, 0, 0, 0, 0, 0);
#endif
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(verify_ip, save_ip);
  }
  else {
    stzcpy(IPREC->key, strupr(spr("I_%s", cncall())), 30);
#ifdef GCWINNT
    if (dfaAcqGE(NULL, ctlbt->data, 0) && sameto("I_", IPREC->key)) {
#else
    if (agebtv(NULL, ctlbt->data, 0) && sameto("I_", IPREC->key)) {
#endif
      fsdroom(CNF61, ip_spec, 1);
      sprintf(vdatmp, ip_fmt, IPREC->ip_class, 0, yesno(IPREC->flags & RECACTIV), 0,
              yesno(IPREC->flags & IPSCOPE), 0, IPREC->scope, 0, IPREC->name, 0, IPREC->domain, 0,
              IPREC->ip, 0, IPREC->ignore_key, 0, IPREC->start_class, 0, IPREC->give_class, 0,
              yesno(IPREC->flags & IPPERM), 0, IPREC->perm_class, 0, yesno(IPREC->flags & IPINVIS),
              0, IPREC->keys, 0, IPREC->keys[1], 0, IPREC->keys[2], 0, IPREC->free_credits, 0,
              IPREC->paid_credits, 0);
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdscb->flddat->flags |= FFFAVD;
      fsdego(verify_ip, save_ip);
    }
    else {
      prfmsg(TCPNXST);
      prfmsg(TCPNAME);
    }
  }
  cncall();
}

/* Validate a field in the ip editor. */
int verify_ip(int fldno, char *answer)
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
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
    if (dfaAcqEQ(vdatmp, spr("I_%s", answer), 0)) {
#else
    setbtv(ctlbt);
    if (acqbtv(vdatmp, spr("I_%s", answer), 0)) {
#endif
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

#ifdef GCWINNT
/* Finish the ip editor and apply changes if requested. */
void save_ip(SHORT save)
#else
/* Finish the ip editor and apply changes if requested. */
void save_ip(int save)
#endif
{
  setmbk(ctlmb);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
#ifdef GCWINNT
    memset(ctlbt->data, 0, sizeof(struct ip_rec));
#else
    setmem(ctlbt->data, DATSIZ, 0);
#endif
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
    if (IPREC->create_date == 0) {
      IPREC->create_date = today();
      IPREC->create_time = now();
    }
    IPREC->change_date = today();
    IPREC->change_time = now();
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
    if (dfaAcqEQ(vdatmp, ctlbt->data, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
#else
    setbtv(ctlbt);
    if (acqbtv(vdatmp, ctlbt->data, 0)) dupdbtv(NULL);
    else dinsbtv(NULL);
#endif
    prfmsg(SETSAVD);
  }
  main_prompt();
}

/* Open the key editor. */
void edit_key(int add)
{
  char sun[54];  /* Access schedule for Sunday */
  char mon[54];  /* Access schedule for Monday */
  char tue[54];  /* Access schedule for Tuesday */
  char wed[54];  /* Access schedule for Wednesday */
  char thu[54];  /* Access schedule for Thursday */
  char fri[54];  /* Access schedule for Friday */
  char sat[54];  /* Access schedule for Saturday */

#ifdef GCWINNT
  memset(ctlbt->data, 0, sizeof(struct key_rec));
#else
  setmem(ctlbt->data, DATSIZ, 0);
#endif
  if (add != 0) {
    fsdroom(CNF72, key_spec, 1);
    sprintf(vdatmp, key_fmt, "NEW", 0, "YES", 0, "", 0, "Medium", 0, 120, 0, 0, 0, no_hours, 0,
            no_hours, 0, no_hours, 0, no_hours, 0, no_hours, 0, no_hours, 0, no_hours, 0);
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(verify_key, save_key);
  }
  else {
    stzcpy(KEYREC->key, strupr(spr("K_%s", cncall())), 30);
#ifdef GCWINNT
    if (dfaAcqGE(NULL, ctlbt->data, 0) && sameto("K_", KEYREC->key)) {
#else
    if (agebtv(NULL, ctlbt->data, 0) && sameto("K_", KEYREC->key)) {
#endif
      fsdroom(CNF72, key_spec, 1);
      unpack_hours(KEYREC->hours, sun);
      unpack_hours(KEYREC->hours[1], mon);
      unpack_hours(KEYREC->hours[2], tue);
      unpack_hours(KEYREC->hours[3], wed);
      unpack_hours(KEYREC->hours[4], thu);
      unpack_hours(KEYREC->hours[5], fri);
      unpack_hours(KEYREC->hours[6], sat);
      sprintf(vdatmp, key_fmt, KEYREC->name, 0, yesno(KEYREC->flags & RECACTIV), 0, KEYREC->desc, 0,
              priority_names[KEYREC->priority], 0, KEYREC->radius_minutes, 0, KEYREC->credit_rate,
              0, sun, 0, mon, 0, tue, 0, wed, 0, thu, 0, fri, 0, sat, 0);
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdscb->flddat->flags |= FFFAVD;
      fsdego(verify_key, save_key);
    }
    else {
      prfmsg(KEYNXST);
      prfmsg(KEYNAME);
    }
  }
  cncall();
}

/* Validate a field in the key editor. */
int verify_key(int fldno, char *answer)
{
  if (fldno >= 6 && fldno <= 12) {
    fix_hours(answer);
#ifndef GCWINNT
    return (vfyadn(fldno, answer));
#endif
  }
#ifdef GCWINNT
  else if (fldno == 0) {
    dfaSetBlk(ctlbt);
    if (dfaAcqEQ(vdatmp, spr("K_%s", answer), 0)) {
#else
  if (fldno == 0) {
    setbtv(ctlbt);
    if (acqbtv(vdatmp, spr("K_%s", answer), 0)) {
#endif
      strcpy(fsdemg, "That class is already defined!  Please choose a new class.");
      return (VFYREJ);
    }
    return (vfyadn(fldno, strupr(answer)));
  }
  return (vfyadn(fldno, answer));
}

#ifdef GCWINNT
/* Finish the key editor and apply changes if requested. */
void save_key(SHORT save)
#else
/* Finish the key editor and apply changes if requested. */
void save_key(int save)
#endif
{
  char hours[54];  /* Schedule of permitted hours */

  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
#ifdef GCWINNT
    memset(ctlbt->data, 0, sizeof(struct key_rec));
#else
    setmem(ctlbt->data, DATSIZ, 0);
#endif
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
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
    if (dfaAcqEQ(vdatmp, ctlbt->data, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
#else
    setbtv(ctlbt);
    if (acqbtv(vdatmp, ctlbt->data, 0)) dupdbtv(NULL);
    else dinsbtv(NULL);
#endif
    prfmsg(SETSAVD);
  }
  main_prompt();
}

/* Open the grant editor. */
void edit_grant(int add)
{
  char sun[54];  /* Access schedule for Sunday */
  char mon[54];  /* Access schedule for Monday */
  char tue[54];  /* Access schedule for Tuesday */
  char wed[54];  /* Access schedule for Wednesday */
  char thu[54];  /* Access schedule for Thursday */
  char fri[54];  /* Access schedule for Friday */
  char sat[54];  /* Access schedule for Saturday */

#ifdef GCWINNT
  memset(ctlbt->data, 0, sizeof(struct grant_rec));
#else
  setmem(ctlbt->data, DATSIZ, 0);
#endif
  if (add != 0) {
    fsdroom(CNFA0, grant_spec, 1);
    sprintf(vdatmp, grant_fmt, "NEW", 0, "YES", 0, "", 0, "", 0, "", 0, "", 0, "", 0, no_hours, 0,
            no_hours, 0, no_hours, 0, no_hours, 0, no_hours, 0, no_hours, 0, no_hours, 0);
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(verify_grant, save_grant);
  }
  else {
    stzcpy(GRANT->key, strupr(spr("G_%s", cncall())), 30);
#ifdef GCWINNT
    if (dfaAcqGE(NULL, ctlbt->data, 0) && sameto("G_", GRANT->key)) {
#else
    if (agebtv(NULL, ctlbt->data, 0) && sameto("G_", GRANT->key)) {
#endif
      fsdroom(CNFA0, grant_spec, 1);
      unpack_hours(GRANT->hours, sun);
      unpack_hours(GRANT->hours[1], mon);
      unpack_hours(GRANT->hours[2], tue);
      unpack_hours(GRANT->hours[3], wed);
      unpack_hours(GRANT->hours[4], thu);
      unpack_hours(GRANT->hours[5], fri);
      unpack_hours(GRANT->hours[6], sat);
      sprintf(vdatmp, grant_fmt, GRANT->name, 0, yesno(GRANT->flags & RECACTIV), 0, GRANT->desc, 0,
              GRANT->class_name, 0, GRANT->keys, 0, GRANT->keys[1], 0, GRANT->keys[2], 0, sun, 0,
              mon, 0, tue, 0, wed, 0, thu, 0, fri, 0, sat, 0);
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdscb->flddat->flags |= FFFAVD;
      fsdego(verify_grant, save_grant);
    }
    else {
      prfmsg(GNTNXST);
      prfmsg(GNTNAME);
    }
  }
  cncall();
}

/* Validate a field in the grant editor. */
int verify_grant(int fldno, char *answer)
{
  if (fldno >= 7 && fldno <= 13) fix_hours(answer);
  else switch (fldno) {
    case 0:
    case 3:
#ifdef GCWINNT
      dfaSetBlk(ctlbt);
#else
      setbtv(ctlbt);
#endif
      if (*answer != '\0' && fndcls(answer) == NULL) {
        strcpy(fsdemg, "Class not found!");
        return (VFYREJ);
      }
#ifdef GCWINNT
      if (dfaAcqEQ(vdatmp, spr("G_%s", answer), 0)) {
#else
      if (acqbtv(vdatmp, spr("G_%s", answer), 0)) {
#endif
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

#ifdef GCWINNT
/* Finish the grant editor and apply changes if requested. */
void save_grant(SHORT save)
#else
/* Finish the grant editor and apply changes if requested. */
void save_grant(int save)
#endif
{
  char hours[54];  /* Schedule of permitted hours */

  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
#ifdef GCWINNT
    memset(ctlbt->data, 0, sizeof(struct grant_rec));
#else
    setmem(ctlbt->data, DATSIZ, 0);
#endif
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
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
    if (dfaAcqEQ(vdatmp, ctlbt->data, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
#else
    setbtv(ctlbt);
    if (acqbtv(vdatmp, ctlbt->data, 0)) dupdbtv(NULL);
    else dinsbtv(NULL);
#endif
    prfmsg(SETSAVD);
  }
  main_prompt();
}

/* Open the lock editor. */
void edit_lock(int add)
{
#ifdef GCWINNT
  memset(ctlbt->data, 0, sizeof(struct lock_rec));
#else
  setmem(ctlbt->data, DATSIZ, 0);
#endif
  if (add != 0) {
    fsdroom(CNFB2, lock_spec, 1);
    sprintf(vdatmp, lock_fmt, "UserID", 0, "YES", 0, "YES", 0, ncdate(today()), 0,
#ifdef GCWINNT
            prntim(5, now() + 60), 0);
#else
            fmt_time(5, now() + 60), 0);
#endif
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(verify_lock, save_lock);
  }
  else {
    stzcpy(LOCK->key, strupr(spr("U_%s", cncall())), 30);
#ifdef GCWINNT
    if (dfaAcqGE(NULL, ctlbt->data, 0) && sameto("U_", LOCK->key)) {
#else
    if (agebtv(NULL, ctlbt->data, 0) && sameto("U_", LOCK->key)) {
#endif
      fsdroom(CNFB2, lock_spec, 1);
      sprintf(vdatmp, lock_fmt, LOCK->userid, 0, yesno(LOCK->flags & LCKEXP), 0,
              yesno(LOCK->flags & LCKSHOW), 0, ncdate(LOCK->expire_date), 0,
              nctime(LOCK->expire_time), 0);
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdscb->flddat->flags |= FFFAVD;
      fsdego(verify_lock, save_lock);
    }
    else {
      prfmsg(LCKNXST);
      prfmsg(LCKNAME);
    }
  }
  cncall();
}

/* Validate a field in the lock editor. */
int verify_lock(int fldno, char *answer)
{
  char *userid;  /* Account identifier */

  userid = vdatmp;
  switch (fldno) {
  case 0:
    if (*answer != '\0') {
#ifdef GCWINNT
      dfaSetBlk(accbb);
      if (dfaAcqGE(vdatmp, answer, 0)) {
#else
      setbtv(accbb);
      if (agebtv(vdatmp, answer, 0)) {
#endif
        stzcpy(answer, userid, UIDSIZ);
#ifdef GCWINNT
        dfaSetBlk(ctlbt);
        if (dfaAcqEQ(vdatmp, spr("U_%s", answer), 0)) {
#else
        setbtv(ctlbt);
        if (acqbtv(vdatmp, spr("U_%s", answer), 0)) {
#endif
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
#ifdef GCWINNT
    if (*answer != '\0' && dctime(answer) == GCINVALIDDOT) {
#else
    if (*answer != '\0' && dctime(answer) == -1) {
#endif
      strcpy(fsdemg, "Please enter a time in the 24 hour format- HH:MM:SS");
      return (VFYREJ);
    }
    break;
  case 3:
#ifdef GCWINNT
    if (*answer != '\0' && dcdate(answer) == GCINVALIDDOT) {
#else
    if (*answer != '\0' && dcdate(answer) == -1) {
#endif
      strcpy(fsdemg, "Invalid date!");
      return (VFYREJ);
    }
    break;
  }
  return (vfyadn(fldno, answer));
}

#ifdef GCWINNT
/* Finish the lock editor and apply changes if requested. */
void save_lock(SHORT save)
#else
/* Finish the lock editor and apply changes if requested. */
void save_lock(int save)
#endif
{
  char text[30];

  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (save == 0) {
    prfmsg(NOCHANG);
    main_prompt();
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
#ifdef GCWINNT
    dfaSetBlk(ctlbt);
    if (dfaAcqEQ(vdatmp, ctlbt->data, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
#else
    setbtv(ctlbt);
    if (acqbtv(vdatmp, ctlbt->data, 0)) dupdbtv(NULL);
    else dinsbtv(NULL);
#endif
    stzcpy(vda->answers, LOCK->reason, 801);
    stzcpy(vda->key, LOCK->key, 32);
    stzcpy(vda->text, spr("Reason for locking %s", LOCK->userid), 51);
    (*bgnedt)(801, vda->answers, 51, vda->text, save_lock_reason, 64);
  }
}

#ifdef GCWINNT
/* Finish the lock reason editor and apply changes if requested. */
SHORT save_lock_reason(SHORT quit)
#else
/* Finish the lock reason editor and apply changes if requested. */
int save_lock_reason(int quit)
#endif
{
  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (quit == 0) {
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, vda->key, 0)) {
#else
    if (acqbtv(NULL, vda->key, 0)) {
#endif
      stzcpy(LOCK->reason, vda->answers, 801);
#ifdef GCWINNT
      dfaUpdate(NULL);
#else
      updbtv(NULL);
#endif
      prfmsg(SETSAVD);
    }
  }
  else prfmsg(NOCHANG);
  main_prompt();
  outprf(usrnum);
  return (1);
}

/* Open the words editor. */
void edit_words(void)
{
  fsdroom(CNF80, words_spec, 1);
  sprintf(vdatmp, words_fmt, yesno(config.newuser & KILUSER), 0, yesno(config.newuser & KILNAME), 0,
          yesno(config.newuser & KILCOMP), 0, yesno(config.newuser & KILSTRT), 0,
          yesno(config.newuser & KILCITY), 0, yesno(config.newuser & KILCTRY), 0,
          yesno(config.newuser & KILPSWD), 0, config.bad_words, 0, &config.bad_words[78], 0,
          &config.bad_words[156], 0, &config.bad_words[234], 0, &config.bad_words[312], 0,
          &config.bad_words[390], 0, yesno(config.newuser & KILPHONE), 0, config.bad_phones, 0,
          &config.bad_phones[78], 0, &config.bad_phones[156], 0, &config.bad_phones[234], 0,
          &config.bad_phones[312], 0, &config.bad_phones[390], 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(vfyadn, save_words);
}

#ifdef GCWINNT
/* Finish the words editor and apply changes if requested. */
void save_words(SHORT save)
#else
/* Finish the words editor and apply changes if requested. */
void save_words(int save)
#endif
{
  setmbk(ctlmb);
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
#ifdef GCWINNT
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
#else
    setbtv(genbb);
    if (acqbtv(vdatmp, &config, 0)) upvbtv(&config, sizeof(config));
#endif
    prfmsg(SETSAVD);
  }
  main_prompt();
}

/* Open the spy editor. */
void edit_spy(void)
{
  fsdroom(CNF90, spy_spec, 1);
  sprintf(vdatmp, spy_fmt, yesno(config.options & OPTSINGLE), 0, config.spy_users, 0,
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
  fsdego(verify_spy, save_spy);
}

/* Validate a field in the spy editor. */
int verify_spy(int fldno, char *answer)
{
  char *record;

  record = vdatmp;
  if (fldno >= 1 && fldno <= 30 && *answer != '\0') {
#ifdef GCWINNT
    dfaSetBlk(accbb);
    if (dfaAcqGE(vdatmp, answer, 0)) stzcpy(answer, record, 30);
    else {
      strcpy(fsdemg, "UserID not found!");
      return (VFYREJ);
#else
    setbtv(accbb);
    if (agebtv(vdatmp, answer, 0)) {
      stzcpy(answer, record, 30);
      return (vfyadn(fldno, answer));
#endif
    }
#ifndef GCWINNT
    strcpy(fsdemg, "UserID not found!");
    return (VFYREJ);
#endif
  }
  return (vfyadn(fldno, answer));
}

#ifdef GCWINNT
/* Finish the spy editor and apply changes if requested. */
void save_spy(SHORT save)
#else
/* Finish the spy editor and apply changes if requested. */
void save_spy(int save)
#endif
{
  int i;
  char *userid;  /* Account identifier */

  setmbk(ctlmb);
  if (fsdscb->chgcnt == 0 || save == 0) prfmsg(NOCHANG);
  else {
    if (fsdord(0)) config.options |= OPTSINGLE;
    else config.options &= ~OPTSINGLE;
    for (i = 1; i < 31; i++) {
      userid = config.spy_users[i - 1];
      fsdfxt(i, userid, 30);
      if (*userid != '\0' && onsys(userid) && ctlusr[othusn].log == NULL
          && (ctlusr[othusn].log = fopen(spy_filename(userid), "at")) != NULL) {
        fprintf(ctlusr[othusn].log, "%s:\n%s - %s: *** STARTED LOGGING ***\n\n", userid,
#ifdef GCWINNT
                ncdate(today()), prntim(12, now()));
#else
                ncdate(today()), fmt_time(12, now()));
#endif
        ctlusr[othusn].flags |= USRLOG;
        break;
      }
    }
#ifdef GCWINNT
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
#else
    setbtv(genbb);
    if (acqbtv(vdatmp, &config, 0)) upvbtv(&config, sizeof(config));
#endif
    prfmsg(SETSAVD);
  }
  main_prompt();
}

/* Prepare the access hours field for the editor. */
void fix_hours(char *text)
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
      if (i < len && (text[i] | 0x20) == 'x') text[i] = 'x';
      else text[i] = ' ';
      break;
    default:
      text[i] = '.';
      break;
    }
  }
  text[53] = 0;
}

/* Open the pseudo editor. */
void edit_pseudo(void)
{
  fsdroom(CNFC4, pseudo_spec, 1);
  sprintf(vdatmp, pseudo_fmt, config.sex_key, 0, config.ansi_key, 0, config.age_key, 0,
          config.ip_key, 0, config.not_key, 0, config.tcreds_key, 0, config.pcreds_key, 0,
          config.fcreds_key, 0, config.anti_key, 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(verify_pseudo, save_pseudo);
}

/* Validate a field in the pseudo editor. */
int verify_pseudo(int fldno, char *answer)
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
    if (!sameas(answer, config.sex_key)) ctl_flags &= ~KEYSEX;
    break;
  case 1:
    if (!sameas(answer, config.ansi_key)) ctl_flags &= ~KEYANSI;
    break;
  case 2:
    if (!sameas(answer, config.age_key)) ctl_flags &= ~KEYAGE;
    break;
  case 3:
    if (!sameas(answer, config.ip_key)) ctl_flags &= ~KEYIP;
    break;
  case 4:
    if (!sameas(answer, config.ip_key)) ctl_flags &= ~KEYNOT;
    break;
  case 5:
    if (!sameas(answer, config.tcreds_key)) ctl_flags &= ~KEYTCREDS;
    break;
  case 6:
    if (!sameas(answer, config.pcreds_key)) ctl_flags &= ~KEYPCREDS;
    break;
  case 7:
    if (!sameas(answer, config.fcreds_key)) ctl_flags &= ~KEYFCREDS;
    break;
  case 8:
    if (!sameas(answer, config.anti_key)) ctl_flags &= ~KEYANTI;
  }
  return (vfyadn(fldno, answer));
}

#ifdef GCWINNT
/* Finish the pseudo editor and apply changes if requested. */
void save_pseudo(SHORT save)
#else
/* Finish the pseudo editor and apply changes if requested. */
void save_pseudo(int save)
#endif
{
  setmbk(ctlmb);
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
#ifdef GCWINNT
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
#else
    setbtv(genbb);
    if (acqbtv(vdatmp, &config, 0)) upvbtv(&config, sizeof(config));
#endif
    prfmsg(SETSAVD);
    register_keys();
  }
  main_prompt();
}

/* Open the guest editor. */
void edit_guest(void)
{
  fsdroom(CNFE0, guest_spec, 1);
  sprintf(vdatmp, guest_fmt, config.guest_keys, 0, config.guest_keys2, 0);
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  fsdego(verify_guest, save_guest);
}

/* Validate a field in the guest editor. */
int verify_guest(int fldno, char *answer)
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

#ifdef GCWINNT
/* Finish the guest editor and apply changes if requested. */
void save_guest(SHORT save)
#else
/* Finish the guest editor and apply changes if requested. */
void save_guest(int save)
#endif
{
  setmbk(ctlmb);
  if (save == 0 || fsdscb->chgcnt == 0) prfmsg(NOCHANG);
  else {
    fsdfxt(0, config.guest_keys, 77);
    fsdfxt(1, config.guest_keys2, 77);
#ifdef GCWINNT
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
#else
    setbtv(genbb);
    if (acqbtv(vdatmp, &config, 0)) upvbtv(&config, sizeof(config));
#endif
    prfmsg(SETSAVD);
  }
  main_prompt();
}

#ifdef GCWINNT
/* Finish the note editor and apply changes if requested. */
SHORT save_note(SHORT quit)
#else
/* Finish the note editor and apply changes if requested. */
int save_note(int quit)
#endif
{
  setmbk(ctlmb);
#ifdef GCWINNT
  dfaSetBlk(ctlbt);
#else
  setbtv(ctlbt);
#endif
  if (!quit) {
#ifdef GCWINNT
    memset(ctlbt->data, 0, RECSIZ);
    dfaAcqEQ(NULL, vda->key, 0);
#else
    setmem(ctlbt->data, DATSIZ, 0);
    acqbtv(NULL, vda->key, 0);
#endif
    stzcpy(NOTE->key, vda->key, 32);
    stzcpy(NOTE->text, vda->answers, 881);
    if (NOTE->create_date == 0) {
      NOTE->create_date = today();
      NOTE->create_time = now();
    }
    NOTE->change_date = today();
    NOTE->change_time = now();
#ifdef GCWINNT
    if (dfaAcqEQ(vdatmp, vda->key, 0)) dfaUpdateDup(NULL);
    else dfaInsertDup(NULL);
#else
    if (acqbtv(vdatmp, vda->key, 0)) dupdbtv(NULL);
    else dinsbtv(NULL);
#endif
    prfmsg(SETSAVD);
  }
  else prfmsg(NOCHANG);
  main_prompt();
  outprf(usrnum);
  return (1);
}
