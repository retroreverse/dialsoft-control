/****************************************************************************/
/*     File: RADIUS.C                                                       */
/*  Purpose: DialSoft CONTROL - hooks into the Vircom RADIUS server         */
/****************************************************************************/

#include "CTRL.H"

void (*init2_radius)(void);
HINSTANCE radiusdll;
int (**hdlses2_limit)(char *userid);
int (**hdlauth2)(int chan, char *address, char *userid, char *password, int port, char *caller);
void (**hdllogoff2)(int chan, char *userid);
int (*old_hdlslim)(char *userid);  /* Previous host handler for hdlslim */
int (*old_hdlauth)(int chan, char *address, char *userid, char *password, int port, char *caller);  /* Previous host handler for hdlauth */
void (*old_hdllogoff)(int chan, char *userid);  /* Previous host handler for hdllogoff */

#define CALLERSIZ 200 // one entry of the list: the User-ID, then the caller ID
#define IDSIZ     100

char *callers; // users logged on through RADIUS
int ncallers;

/* Handle the RADIUS session limit check. */
int newhdl_seslim(char *userid) // minutes allowed for a session; this build returns no value
{
}

/* Process a RADIUS authentication event. */
int new_hdlauth(int chan, char *address, char *userid, char *password, int port, char *caller)
{
  (void)userid;
  (void)caller;
  add_callerid(userid, caller);
  return (1);
}

/* Handle the end of a RADIUS session. */
void new_hdllogoff(int chan, char *userid)
{
  if (userid != NULL) remove_callerid(userid);
}

/* Set up the RADIUS integration hooks. */
void init_radiuscrap(void)
{
  radiusdll = LoadLibrary("tcpradus.dll");
  init2_radius = NULL;
  hdlses2_limit = NULL;
  hdlauth2 = NULL;
  hdllogoff2 = NULL;
  if (radiusdll != NULL) {
    init2_radius = (void (*)(void))GetProcAddress(radiusdll, "_init__tcpradus");
    hdlses2_limit = (int (**)(char *))GetProcAddress(radiusdll, "_hdlses_limit");
    hdlauth2 = (int (**)(int, char *, char *, char *, int, char *))GetProcAddress(radiusdll, "_hdlauth");
    hdllogoff2 = (void (**)(int, char *))GetProcAddress(radiusdll, "_hdl_logoff");
  }
  if (init2_radius != NULL && hdlses2_limit != NULL) {
    (*init2_radius)();
    old_hdlslim = *hdlses2_limit;
    *hdlses2_limit = newhdl_seslim;
  }
  if (hdlauth2 != NULL) {
    old_hdlauth = *hdlauth2;
    *hdlauth2 = new_hdlauth;
  }
  if (hdllogoff2 != NULL) {
    old_hdllogoff = *hdllogoff2;
    *hdllogoff2 = new_hdllogoff;
  }
  callers = NULL;
}

/* Add the caller ID to the tracked connections. */
void add_callerid(char *userid, char *callerid)
{
  logit("Add callerid 1", 0);
  if (callers == NULL) {
    logit("Add callerid 2", 0);
    callers = galmalloc(CALLERSIZ);
    ncallers = 1;
    strcpy(callers, userid);
    strcpy(callers + IDSIZ, callerid);
    logit("Add callerid 3", 0);
  }
  else {
    logit("Add callerid 4", 0);
    ncallers++;
    callers = realloc(callers, ncallers * CALLERSIZ);
    strcpy(callers + ncallers * CALLERSIZ - CALLERSIZ, userid);
    strcpy(callers + ncallers * CALLERSIZ - (CALLERSIZ - IDSIZ), callerid);
    logit("Add callerid 5", 0);
  }
}

/* Remove a caller ID when its session ends. */
void remove_callerid(char *userid)
{
  char *left;
  int i, found;

  logit("remove callerid 1", 0);
  if (ncallers == 1) {
    logit("remove callerid 2", 0);
    galfree(callers);
    callers = NULL;
    ncallers = 0;
  }
  else {
    logit("remove callerid 3", 0);
    for (i = 0; i < ncallers; i++) {
      logit("remove callerid 4", 0);
      if (sameas(callers + i * CALLERSIZ, userid)) {
        found = i;
        break;
      }
    }
    logit("remove callerid 4", 0);
    if (i != ncallers) {
      left = galmalloc((ncallers - 1) * CALLERSIZ);
      logit("remove callerid 5", 0);
      if (found > 0) memcpy(left, callers, found * CALLERSIZ);
      logit("remove callerid 6", 0);
      if (found < ncallers - 1)
        memcpy(left + found * CALLERSIZ, callers + found * CALLERSIZ + CALLERSIZ,
               (ncallers - found - 1) * CALLERSIZ);
      logit("remove callerid 7", 0);
      ncallers--;
    }
  }
}

/* Display the tracked caller IDs. */
void list_callerids(void)
{
  int i;

  for (i = 0; i < ncallers; i++)
    prf("Userid: %30s  CallerID: %30s\n", callers + i * CALLERSIZ,
        callers + i * CALLERSIZ + IDSIZ);
  outprf(usrnum);
}
