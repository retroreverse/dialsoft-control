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
int (*old_hdlslim)(char *userid);
int (*old_hdlauth)(int chan, char *address, char *userid, char *password, int port, char *caller);
void (*old_hdllogoff)(int chan, char *userid);

int newhdl_seslim(char *userid) // minutes allowed for a session
{
  return (360);
}

int new_hdlauth(int chan, char *address, char *userid, char *password, int port, char *caller)
{
  sprintf(g_buffer1, "Userid: %s, CallerID: %s", userid, caller);
  (void)userid;
  (void)caller;
  return (1);
}

void new_hdllogoff(int chan, char *userid)
{
  if (userid != NULL) sprintf(g_buffer1, "User logging off : %s", userid);
}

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
}
