/****************************************************************************/
/*     File: CTRLTIME.C                                                     */
/*  Purpose: DialSoft CONTROL - date and time formatting                    */
/****************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"

/* Format a packed time using the requested display style. */
char *fmt_time(int style, int time)
{
  int hour, hour24;
  char ampm[6];
  static char buf[20];

  hour = hour24 = (time >> 11) & 0x1F;
  ampm[0] = '\0';
  if (style % 5 != 0) {
    if (hour != 0) hour %= 12;
    if (hour == 0) hour = 12;
    if (style % 5 >= 3) strcpy(ampm, " ");
    strcat(ampm, hour24 < 12 ? "a" : "p");
    if (style % 5 == 2 || style % 5 == 4) strcat(ampm, "m");
  }
  if (style >= 10)
    sprintf(buf, "%d:%02d:%02d%s", hour, (time >> 5) & 0x3F, (time << 1) & 0x3E, ampm);
  else sprintf(buf, "%d:%02d%s", hour, (time >> 5) & 0x3F, ampm);
  if (style % 10 >= 6) strupr(buf);
  return (buf);
}

/* Format a packed date using the requested separator and style. */
char *fmt_date(int style, int date, char sep)
{
  int year;
  static char buf[26];
  static char *months[13] = {NULL,      "January",  "February", "March",  "April",
                             "May",     "June",     "July",     "August", "September",
                             "October", "November", "December"};

  year = ((date >> 9) & 0x7F) + 1980;
  if (style <= 9) year %= 100;
  switch (style % 12) {
  case 0:
  case 1:
    sprintf(buf, "%02d%c%02d", (date >> 5) & 0xF, sep, date & 0x1F);
    break;
  case 2:
  case 3:
    sprintf(buf, "%02d%c%d", (date >> 5) & 0xF, sep, year);
    break;
  case 4:
  case 5:
    sprintf(buf, "%02d%c%02d%c%d", (date >> 5) & 0xF, sep, date & 0x1F, sep, year);
    break;
  case 6:
  case 7:
    sprintf(buf, "%02d%c%3.3s%c%d", date & 0x1F, sep, months[(date >> 5) & 0xF], sep, year);
    break;
  case 8:
  case 9:
    sprintf(buf, "%3.3s %d, %d", months[(date >> 5) & 0xF], date & 0x1F, year);
    break;
  case 10:
  case 11:
    sprintf(buf, "%s %d, %d", months[(date >> 5) & 0xF], date & 0x1F, year);
    break;
  }
  if (style % 2 != 0) strupr(buf);
  return (buf);
}

/* Return the weekday name at the requested length. */
char *fmt_day(int date, int len)
{
  static char buf[10];
  static char *days[7] = {"Tuesday",  "Wednesday", "Thursday", "Friday",
                          "Saturday", "Sunday",    "Monday"};

  strncpy(buf, days[(unsigned)cofdat(date) % 7], len % 10);
  return (buf);
}
