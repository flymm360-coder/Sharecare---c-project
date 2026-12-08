#include <stdio.h>
#include <string.h>

/* ============================ PART 1 (Person 1) ============================
   Starts here: setup (#define, const, global variables, structure), prototypes.
   Features  : 1) Banner  2) Login
               3) Add donor with eligibility check
               4) Compatibility check (who can give blood to whom)
   ========================================================================= */

#define MAX 5
const int MIN_GAP = 90;
int count = 0;
char temp[10];
char patient[10];

struct donor
{
    char name[20];
    char group[10];
    float age;
    float weight;
    int lastDays;
    int ready;
};
struct donor list[MAX];

void showBanner();
int login();
int validGroup();
int addDonor();
int isCompatible(int i);
void showUrgency(int urgency, int units);
void findMatch();
void report();

void showBanner()
{
    puts("+==========================================+");
    puts("|         BLOOD DONOR MATCHER              |");
    puts("+==========================================+");
}

int login()
{
    char pass[10];
    int tries = 3;
retry:
    printf("  Password: ");
    gets(pass);
    if (strcmp(pass, "1234") == 0)
    {
        return 1;
    }
    --tries;
    if (tries > 0)
    {
        puts("  Wrong password, try again.");
        goto retry;
    }
    return 0;
}

int addDonor()
{
    struct donor d = {"None", "O-", 0, 0, 0, 0};
    char junk[100];

    printf("  Donor name (or done) : ");
    gets(d.name);
    if (strcmp(d.name, "done") == 0)
    {
        return 0;
    }
    printf("  Blood group (like A+) : ");
    gets(temp);
    if (validGroup() == 0)
    {
        puts("  Invalid blood group, donor skipped.");
        return 1;
    }
    strcpy(d.group, temp);
    printf("  Age in years  : ");
    scanf("%f", &d.age);
    gets(junk);
    printf("  Weight in kg  : ");
    scanf("%f", &d.weight);
    gets(junk);
    printf("  Days since last donation : ");
    scanf("%d", &d.lastDays);
    gets(junk);
    printf("  Last donation : %d months %d days ago\n", d.lastDays / 30, d.lastDays % 30);
    if (d.age < 18 || d.age > 60)
    {
        puts("  Status: NOT ELIGIBLE (age must be 18 to 60)");
    }
    else if (d.weight < 50)
    {
        puts("  Status: NOT ELIGIBLE (weight must be 50 kg or more)");
    }
    else if (d.lastDays < MIN_GAP)
    {
        printf("  Status: PLEASE WAIT %d more days\n", MIN_GAP - d.lastDays);
    }
    else
    {
        puts("  Status: ELIGIBLE");
        d.ready = 1;
    }
    list[count] = d;
    count++;
    return 1;
}

int isCompatible(int i)
{
    char g[10];
    strcpy(g, list[i].group);

    if (strcmp(patient, "O-") == 0)
    {
        if (strcmp(g, "O-") == 0)
        {
            return 1;
        }
    }
    else if (strcmp(patient, "O+") == 0)
    {
        if (strcmp(g, "O-") == 0 || strcmp(g, "O+") == 0)
        {
            return 1;
        }
    }
    else if (strcmp(patient, "A-") == 0)
    {
        if (strcmp(g, "O-") == 0 || strcmp(g, "A-") == 0)
        {
            return 1;
        }
    }
    else if (strcmp(patient, "A+") == 0)
    {
        if (strcmp(g, "O-") == 0 || strcmp(g, "O+") == 0 || strcmp(g, "A-") == 0 || strcmp(g, "A+") == 0)
        {
            return 1;
        }
    }
    else if (strcmp(patient, "B-") == 0)
    {
        if (strcmp(g, "O-") == 0 || strcmp(g, "B-") == 0)
        {
            return 1;
        }
    }
    else if (strcmp(patient, "B+") == 0)
    {
        if (strcmp(g, "O-") == 0 || strcmp(g, "O+") == 0 || strcmp(g, "B-") == 0 || strcmp(g, "B+") == 0)
        {
            return 1;
        }
    }
    else if (strcmp(patient, "AB-") == 0)
    {
        if (strcmp(g, "O-") == 0 || strcmp(g, "A-") == 0 || strcmp(g, "B-") == 0 || strcmp(g, "AB-") == 0)
        {
            return 1;
        }
    }
    else
    {
        return 1;
    }
    return 0;
}

/* ============================ PART 2 (Person 2) ============================
   Starts here: validGroup().
   Features  : 5) Blood group name check
               6) Urgency level message (nested switch)
               7) Find matching donors + SMS text
               8) Report: group chart, average age, total blood
   ========================================================================= */

int validGroup()
{
    if (strcmp(temp, "O-") == 0 || strcmp(temp, "O+") == 0 || strcmp(temp, "A-") == 0 || strcmp(temp, "A+") == 0)
    {
        return 1;
    }
    if (strcmp(temp, "B-") == 0 || strcmp(temp, "B+") == 0 || strcmp(temp, "AB-") == 0 || strcmp(temp, "AB+") == 0)
    {
        return 1;
    }
    return 0;
}

void showUrgency(int urgency, int units)
{
    switch (urgency)
    {
        case 3:
            switch (units)
            {
                case 1:
                    puts("  CRITICAL: call 1 donor now!");
                    break;
                default:
                    puts("  CRITICAL: call all matching donors now!");
            }
            break;
        case 2:
            puts("  HIGH: contact donors within 2 hours.");
            break;
        default:
            puts("  NORMAL: contact donors today.");
    }
}

void findMatch()
{
    char sms[60];
    char junk[100];
    int urgency = 0;
    int units = 0;
    int i;
    int len;
    int found = 0;

    printf("\n  Patient blood group : ");
    gets(temp);
    if (validGroup() == 0)
    {
        puts("  Invalid blood group!");
        return;
    }
    strcpy(patient, temp);
    printf("  Urgency (1=Normal 2=High 3=Critical) : ");
    scanf("%d", &urgency);
    gets(junk);
    printf("  Blood bags needed : ");
    scanf("%d", &units);
    gets(junk);
    showUrgency(urgency, units);

    puts("  ---------- Matching donors ----------");
    for (i = 0; i < count; i++)
    {
        if (list[i].ready == 0)
        {
            continue;
        }
        if (isCompatible(i) == 1)
        {
            printf("  %d. %s  %s", i + 1, list[i].name, list[i].group);
            if (strcmp(list[i].group, patient) == 0)
            {
                puts("  (exact match)");
            }
            else
            {
                puts("  (compatible)");
            }
            found++;
        }
    }
    puts(found >= units ? "  Enough donors are available." : "  Not enough donors, contact the blood bank!");
    strcpy(sms, "URGENT: blood needed for ");
    strcat(sms, patient);
    len = strlen(sms);
    printf("  SMS (%d letters): %s\n", len, sms);
}

void report()
{
    int groupCount[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    char label[5];
    int i;
    int j;
    float ageSum = 0;
    float avgAge;
    double liters;

    if (count == 0)
    {
        puts("  No donors yet.");
        return;
    }
    for (i = 0; i < count; i++)
    {
        ageSum += list[i].age;
    }
    puts("\n  ---------- Donors by group ----------");
    for (i = 0; i < 8; i++)
    {
        switch (i)
        {
            case 0:
                strcpy(label, "O-");
                break;
            case 1:
                strcpy(label, "O+");
                break;
            case 2:
                strcpy(label, "A-");
                break;
            case 3:
                strcpy(label, "A+");
                break;
            case 4:
                strcpy(label, "B-");
                break;
            case 5:
                strcpy(label, "B+");
                break;
            case 6:
                strcpy(label, "AB-");
                break;
            default:
                strcpy(label, "AB+");
        }
        for (j = 0; j < count; j++)
        {
            if (strcmp(list[j].group, label) == 0)
            {
                groupCount[i]++;
            }
        }
        printf("  %s : ", label);
        for (j = 0; j < groupCount[i]; j++)
        {
            printf("#");
        }
        printf("\n");
    }
    avgAge = ageSum / count;
    liters = (double) count * 450 / 1000;
    printf("  Average age : %f years\n", avgAge);
    printf("  Blood if all donate : %lf liters\n", liters);
}

/* ============================ MAIN (both explain together) ============================ */

int main()
{
    showBanner();
    if (login() == 0)
    {
        puts("  Access denied.");
        return 0;
    }

    puts("  Add donors (type done as name to stop):");
    while (count < MAX)
    {
        if (addDonor() == 0)
        {
            break;
        }
    }

    findMatch();
    report();
    return 0;
}
