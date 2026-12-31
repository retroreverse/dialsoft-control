/* Activation check. Included by CTRL.C at the place the original has it. Keep private: do not publish. */

/* Trial record: when the product was first seen. */
struct trial_rec {
  char owner[30];
  char product[25];
  int first_day;
};

#define TRIALDAYS 15 // length of the trial

/* Returns ACTGOOD for the right code, otherwise the number of trial days left. */
/* Handle the module activation request. */
int dialact(char *code, char *serial, int product)
{
  char expected[8];  /* Comparison buffer for the supplied code */

  switch (product) {
  case 1:
    expected[0] = serial[2] + serial[2] - 32;
    expected[1] = serial[3] + serial[3] - 31;
    expected[2] = serial[1] + serial[2] - 33;
    expected[3] = serial[2] + serial[1] - 34;
    expected[4] = serial[4] + serial[5] - 32;
    expected[5] = expected[3] + serial[6] - 30;
    expected[6] = expected[2] + serial[2] - 30;
    expected[7] = '\0';
    break;
  case 2:
    expected[0] = serial[1] + serial[1] - 32;
    expected[1] = serial[3] + serial[5] - 32;
    expected[2] = serial[2] + serial[4] - 33;
    expected[3] = serial[3] + serial[2] - 31;
    expected[4] = serial[5] + serial[3] - 31;
    expected[5] = expected[3] + serial[2] - 30;
    expected[6] = expected[2] + serial[4] - 30;
    expected[7] = '\0';
    break;
  case 3:
    expected[0] = serial[2] + serial[1] - 31;
    expected[1] = serial[5] + serial[3] - 34;
    expected[2] = serial[3] + serial[1] - 33;
    expected[3] = serial[2] + serial[6] - 33;
    expected[4] = serial[1] + serial[7] - 31;
    expected[5] = expected[1] + serial[6] - 32;
    expected[6] = expected[5] + serial[1] - 30;
    expected[7] = '\0';
    break;
  case 4:
    expected[0] = serial[5] + serial[0] - 30;
    expected[1] = serial[5] + serial[1] - 32;
    expected[2] = serial[3] + serial[7] - 32;
    expected[3] = serial[1] + serial[2] - 31;
    expected[4] = serial[3] + serial[3] - 30;
    expected[5] = expected[4] + serial[1] - 31;
    expected[6] = expected[2] + serial[3] - 31;
    expected[7] = '\0';
    break;
  case 5:
    expected[0] = serial[2] + serial[1] - 31;
    expected[1] = serial[1] + serial[0] - 32;
    expected[2] = serial[3] + serial[1] - 32;
    expected[3] = serial[2] + serial[3] - 32;
    expected[4] = serial[1] + serial[1] - 32;
    expected[5] = expected[3] + serial[2] - 31;
    expected[6] = expected[1] + serial[3] - 32;
    expected[7] = '\0';
    break;
  case 6:
  case 8:
    expected[0] = serial[1] + serial[2] - 31;
    expected[1] = serial[1] + serial[3] - 32;
    expected[2] = serial[1] + serial[6] - 32;
    expected[3] = serial[2] + serial[7] - 33;
    expected[4] = serial[3] + serial[6] - 32;
    expected[5] = expected[1] + serial[1] - 31;
    expected[6] = expected[5] + serial[2] - 33;
    expected[7] = '\0';
    break;
  case 7:
    expected[0] = serial[2] + serial[3] - 30;
    expected[1] = serial[2] + serial[1] - 30;
    expected[2] = serial[2] + serial[2] - 30;
    expected[3] = serial[3] + serial[3] - 30;
    expected[4] = serial[1] + serial[2] - 31;
    expected[5] = expected[1] + serial[4] - 30;
    expected[6] = expected[2] + serial[3] - 31;
    expected[7] = '\0';
    break;
  case 9:
    expected[0] = serial[2] + serial[1] - 31;
    expected[1] = serial[4] + serial[3] - 30;
    expected[2] = serial[3] + serial[2] - 29;
    expected[3] = serial[1] + serial[2] - 31;
    expected[4] = serial[2] + serial[3] - 34;
    expected[5] = expected[1] + serial[1] - 33;
    expected[6] = expected[4] + serial[3] - 30;
    expected[7] = '\0';
    break;
  case 10:
    expected[0] = serial[3] + serial[4] - 32;
    expected[1] = serial[2] + serial[4] - 33;
    expected[2] = serial[4] + serial[1] - 33;
    expected[3] = serial[5] + serial[2] - 31;
    expected[4] = serial[3] + serial[3] - 31;
    expected[5] = expected[1] + serial[1] - 33;
    expected[6] = expected[1] + serial[1] - 31;
    expected[7] = '\0';
    break;
  case 11:
    expected[0] = serial[4] + serial[2] - 32;
    expected[1] = serial[4] + serial[1] - 33;
    expected[2] = serial[3] + serial[6] - 31;
    expected[3] = serial[1] + serial[5] - 31;
    expected[4] = serial[1] + serial[1] - 31;
    expected[5] = expected[3] + serial[2] - 33;
    expected[6] = expected[4] + serial[2] - 31;
    expected[7] = '\0';
    break;
  case 12:
    expected[0] = serial[1] + serial[2] - 34;
    expected[1] = serial[2] + serial[1] - 33;
    expected[2] = serial[5] + serial[3] - 31;
    expected[3] = serial[6] + serial[4] - 31;
    expected[4] = serial[1] + serial[1] - 30;
    expected[5] = expected[3] + serial[2] - 33;
    expected[6] = expected[4] + serial[2] - 30;
    expected[7] = '\0';
    break;
  case 13:
    expected[0] = serial[1] + serial[1] - 32;
    expected[1] = serial[2] + serial[1] - 33;
    expected[2] = serial[3] + serial[1] - 33;
    expected[3] = serial[1] + serial[5] - 31;
    expected[4] = serial[1] + serial[1] - 31;
    expected[5] = expected[4] + serial[2] - 33;
    expected[6] = expected[4] + serial[3] - 33;
    expected[7] = '\0';
    break;
  case 14:
    expected[0] = serial[1] + serial[1] - 32;
    expected[1] = serial[1] + serial[2] - 34;
    expected[2] = serial[3] + serial[3] - 31;
    expected[3] = serial[1] + serial[5] - 31;
    expected[4] = serial[2] + serial[1] - 34;
    expected[5] = expected[3] + serial[2] - 33;
    expected[6] = expected[1] + serial[3] - 33;
    expected[7] = '\0';
    break;
  case 15:
    expected[0] = serial[2] + serial[1] - 32;
    expected[1] = serial[3] + serial[3] - 34;
    expected[2] = serial[1] + serial[3] - 33;
    expected[3] = serial[3] + serial[1] - 31;
    expected[4] = serial[4] + serial[2] - 34;
    expected[5] = expected[3] + serial[2] - 32;
    expected[6] = expected[2] + serial[2] - 33;
    expected[7] = '\0';
    break;
  case 16:
    expected[0] = serial[2] + serial[0] - 31;
    expected[1] = serial[2] + serial[3] - 34;
    expected[2] = serial[3] + serial[2] - 30;
    expected[3] = serial[4] + serial[1] - 31;
    expected[4] = serial[4] + serial[2] - 34;
    expected[5] = expected[2] + serial[4] - 32;
    expected[6] = expected[4] + serial[2] - 33;
    expected[7] = '\0';
    break;
  }
  if (sameas(expected, code)) return (ACTGOOD);
  return (check_gen(product));
}

/* Trial days left for a product, 0 when they are used up. */
/* Validate the supplied activation information. */
int check_gen(int product)
{
  char key[12];  /* Access key being checked */
  struct trial_rec trial;
  int used;  /* Time reference from cofdat */

  dfaSetBlk(dfaOpen("wgsgen2.dat", 8192, NULL));
  sprintf(key, "%d", product);
  if (!dfaAcqEQ(&trial, key, 1)) {
    strcpy(trial.product, key);
    strcpy(trial.owner, "D");
    trial.first_day = cofdat(today());
    dfaInsertV(&trial, sizeof(trial));
    return (TRIALDAYS);
  }
  used = cofdat(today()) - trial.first_day;
  if (used > TRIALDAYS) return (0);
  return (TRIALDAYS - used);
}
