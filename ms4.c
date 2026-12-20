/* MS4 - First semester study planner */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LINE   320
#define MAX_NAME   50
#define SUBJ_COUNT 4
#define DAYS       7
#define SLOTS      2

#define RULE "============================================================"
#define THIN "------------------------------------------------------------"

/* Details used for each subject. */
typedef struct {
    const char *name;
    const char *shortName;
    const char *prefix;
    const char *syllabusFile;
} Subject;

/* One item in the revision checklist. */
typedef struct {
    char text[80];
} Topic;

/* Subject and exam information used in the menus. */
const Subject SUBJECTS[SUBJ_COUNT] = {
    { "Mathematics (23I101)",              "Maths",     "maths", "maths_syllabus.txt"     },
    { "Electrical & Electronics (23I102)", "EES",       "beee",  "beee_syllabus.txt"      },
    { "Applied Chemistry (23I103)",        "Chemistry", "chem",  "chemistry_syllabus.txt" },
    { "C Programming (23I104)",            "C Prog",    "cprog", "cprog_syllabus.txt"     }
};

const char *PORTIONS[4] = {
    "CA 1          -> Unit I & Unit II   (Tentative: Oct 10 - Oct 15)",
    "CA 2          -> Unit III & Unit IV (Tentative: Nov 10 - Nov 15)",
    "CA 3          -> Unit V only        (Tentative: Dec 10 - Dec 15)",
    "Semester Exam -> All 5 Units        (Tentative: Late Dec - Jan)"
};

const char *PART_LABEL[3] = {
    "CA 1 (Unit I & II)",
    "CA 2 (Unit III & IV)",
    "CA 3 (Unit V)"
};

const char *EXAM_TAG[4] = { "CA1", "CA2", "CA3", "Semester" };

const char *LEVEL_NAMES[4] = {
    "Low Pass      (50+ Marks - Must-Do Only)",
    "Below Average (60+ Marks - Pass + Buffer)",
    "Above Average (75+ Marks - Full Core Set)",
    "Topper 90+    (O Grade   - Complete + Edge)"
};

const char *LEVEL_FILES[4] = { "1_lowpass", "2_belowavg", "3_aboveavg", "4_topper" };
const char *DAY_NAMES[DAYS] = { "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun" };

/* Read a line and discard any characters that don't fit. */
int getLine(char *buf, int size) {
    int ch;
    size_t end;

    if (size < 2 || fgets(buf, size, stdin) == NULL)
        return 0;

    end = strcspn(buf, "\r\n");
    if (buf[end] == '\0') {
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    buf[end] = '\0';
    return 1;
}

/* Keep asking until the user enters a valid menu number. */
int getInt(const char *prompt, int min, int max) {
    char line[80];
    char *end;
    long value;

    for (;;) {
        printf("%s", prompt);
        if (!getLine(line, sizeof(line))) {
            printf("\nGoodbye!\n");
            exit(0);
        }

        errno = 0;
        value = strtol(line, &end, 10);
        if (end != line && errno != ERANGE && value >= min && value <= max) {
            while (*end == ' ' || *end == '\t')
                end++;
            if (*end == '\0')
                return (int)value;
        }
        printf("Please enter a number from %d to %d.\n", min, max);
    }
}

/* Replace spaces/symbols with '_' so a student's name is safe for filenames */
void makeSafeName(const char *in, char *out, int size) {
    int i;
    int j = 0;

    for (i = 0; in[i] != '\0' && j < size - 1; i++) {
        char c = in[i];
        int isLetter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        int isDigit  = (c >= '0' && c <= '9');

        if (isLetter || isDigit) {
            out[j] = c;
        } else {
            out[j] = '_';
        }
        j++;
    }

    out[j] = '\0';

    if (j == 0) {
        strcpy(out, "Student");
    }
}

/* Print an entire .txt file to the screen */
void showFile(const char *filename) {
    FILE *fp;
    char line[MAX_LINE];

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("\n  [Note] File '%s' not found.\n", filename);
        return;
    }

    printf("\n");
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }
    printf("\n");

    fclose(fp);
}

/* Copy one [CAx] .. [END_CAx] section from a study file to 'out' */
void copySection(FILE *out, const char *filename, int ca) {
    FILE *fp;
    char line[MAX_LINE];
    char startTag[16];
    char endTag[16];
    int inside = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(out, "  [Error] Missing file: %s\n", filename);
        return;
    }

    snprintf(startTag, sizeof(startTag), "[CA%d]", ca);
    snprintf(endTag, sizeof(endTag), "[END_CA%d]", ca);

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (inside == 0) {
            /* Look for the start tag like [CA1] */
            if (strncmp(line, startTag, strlen(startTag)) == 0) {
                inside = 1;
            }
            continue;
        }

        /* Stop copying when we reach [END_CA1] */
        if (strncmp(line, endTag, strlen(endTag)) == 0) {
            break;
        }

        fprintf(out, "%s", line);
    }

    fprintf(out, "\n");
    fclose(fp);
}

/* Write the full study plan to either a file or the screen (stdout) */
void writePlan(FILE *out, const char *name, int subj, int exam, int level, const char *src) {
    int ca, first, last;

    if (exam == 4) {
        /* Semester exam includes all 3 CA parts */
        first = 1;
        last = 3;
    } else {
        first = exam;
        last = exam;
    }

    fprintf(out, RULE "\n  Ms4 STUDY PLAN\n" RULE "\n"
            "  Student      : %s\n  Subject      : %s\n  Exam Portion : %s\n  Target Level : %s\n"
            RULE "\n  HOW TO USE: 1. Check Idea  2. Do Action  3. Tick off topics.\n" RULE "\n\n",
            name, SUBJECTS[subj].name, PORTIONS[exam - 1], LEVEL_NAMES[level - 1]);

    for (ca = first; ca <= last; ca++) {
        if (exam == 4) {
            fprintf(out, THIN "\n  PART %d OF 3 - %s\n" THIN "\n\n", ca, PART_LABEL[ca - 1]);
        }
        copySection(out, src, ca);
    }
}

/* Let the student choose a study plan. */
void runStudyGuide(const char *studentName) {
    int subj, exam, level, i;
    char src[64];
    char outName[160];
    char safe[MAX_NAME];
    FILE *fp;

    printf("\n" RULE "\n  STEP 1: CHOOSE SUBJECT\n" RULE "\n");
    for (i = 0; i < SUBJ_COUNT; i++) {
        printf("  %d. %s\n", i + 1, SUBJECTS[i].name);
    }
    subj = getInt("  Choose subject (1-4): ", 1, SUBJ_COUNT);
    if (subj == -1) return;

    subj = subj - 1; /* Menu numbers start at 1. */
    showFile(SUBJECTS[subj].syllabusFile);

    printf(RULE "\n  STEP 2: CHOOSE EXAM PORTION\n" RULE "\n");
    for (i = 0; i < 4; i++) {
        printf("  %d. %s\n", i + 1, PORTIONS[i]);
    }
    exam = getInt("  Choose exam (1-4): ", 1, 4);
    if (exam == -1) return;

    printf("\n" RULE "\n  STEP 3: CHOOSE TARGET MARKS LEVEL\n" RULE "\n");
    for (i = 0; i < 4; i++) {
        printf("  %d. %s\n", i + 1, LEVEL_NAMES[i]);
    }
    level = getInt("  Choose target level (1-4): ", 1, 4);
    if (level == -1) return;

    /* Build the input and output filenames. */
    snprintf(src, sizeof(src), "%s_%s.txt", SUBJECTS[subj].prefix, LEVEL_FILES[level - 1]);
    makeSafeName(studentName, safe, sizeof(safe));
    snprintf(outName, sizeof(outName), "Ms4_Plan_%s_%s_%s.txt", safe, SUBJECTS[subj].prefix, EXAM_TAG[exam - 1]);

    /* Save a copy of the plan. */
    fp = fopen(outName, "w");
    if (fp != NULL) {
        writePlan(fp, studentName, subj, exam, level, src);
        fclose(fp);
    }

    /* Also display the plan. */
    printf("\n");
    writePlan(stdout, studentName, subj, exam, level, src);

    if (fp != NULL) {
        printf("  Plan saved to %s\n", outName);
    }
}

/* Print the 7-day study timetable to screen or file */
void printTimetable(FILE *out, const char *name, int subj[DAYS][SLOTS], int hrs[DAYS][SLOTS]) {
    int d, sl;
    int filled = 0;
    int totalHrs = 0;

    fprintf(out, RULE "\n  %s's 7-DAY STUDY TIMETABLE\n" RULE "\n"
            "  Day | Morning Slot         | Evening Slot\n"
            "  ----+----------------------+----------------------\n", name);

    for (d = 0; d < DAYS; d++) {
        char cell[SLOTS][24];

        for (sl = 0; sl < SLOTS; sl++) {
            if (subj[d][sl] >= 0 && subj[d][sl] < SUBJ_COUNT) {
                snprintf(cell[sl], sizeof(cell[sl]), "%s (%dh)", SUBJECTS[subj[d][sl]].shortName, hrs[d][sl]);
                filled++;
                totalHrs = totalHrs + hrs[d][sl];
            } else {
                strcpy(cell[sl], "--");
            }
        }

        fprintf(out, "  %s | %-20s | %s\n", DAY_NAMES[d], cell[0], cell[1]);
    }

    fprintf(out, "\n  Filled: %d/14 | Total hours: %d | Points: %d\n" RULE "\n",
            filled, totalHrs, totalHrs * 10);
}

/* Edit and save the weekly timetable. */
void runTimetable(const char *name) {
    int subj[DAYS][SLOTS];
    int hrs[DAYS][SLOTS];
    int d, sl, cmd, pick, h, i;
    char safe[MAX_NAME];
    char exportFile[96];
    FILE *fp;

    makeSafeName(name, safe, sizeof(safe));
    snprintf(exportFile, sizeof(exportFile), "Ms4_Timetable_%s.txt", safe);

    /* Load saved slots. Missing slots start empty. */
    fp = fopen("study_log.txt", "r");
    for (d = 0; d < DAYS; d++) {
        for (sl = 0; sl < SLOTS; sl++) {
            if (fp == NULL || fscanf(fp, "%d %d", &subj[d][sl], &hrs[d][sl]) != 2) {
                subj[d][sl] = -1;
                hrs[d][sl] = 0;
            }
        }
    }
    if (fp != NULL) {
        fclose(fp);
    }

    while (1) {
        printf("\n");
        printTimetable(stdout, name, subj, hrs);
        printf("  1. Add / Update Slot   2. Clear All   0. Back\n");

        cmd = getInt("  Choose (0-2): ", 0, 2);
        if (cmd == 0) {
            return;
        }

        if (cmd == 2) {
            /* Reset all slots to empty */
            for (d = 0; d < DAYS; d++) {
                for (sl = 0; sl < SLOTS; sl++) {
                    subj[d][sl] = -1;
                    hrs[d][sl] = 0;
                }
            }
        } else if (cmd == 1) {
            d = getInt("  Day (0=Mon .. 6=Sun): ", 0, 6);
            if (d == -1) continue;

            sl = getInt("  Slot (0=Morning, 1=Evening): ", 0, 1);
            if (sl == -1) continue;

            for (i = 0; i < SUBJ_COUNT; i++) {
                printf("  %d. %s\n", i + 1, SUBJECTS[i].shortName);
            }

            pick = getInt("  Subject (1-4): ", 1, SUBJ_COUNT);
            if (pick == -1) continue;

            h = getInt("  Study hours (1-8): ", 1, 8);
            if (h == -1) continue;

            subj[d][sl] = pick - 1;
            hrs[d][sl] = h;
        }

        /* Save the slots so they can be loaded next time. */
        fp = fopen("study_log.txt", "w");
        if (fp != NULL) {
            for (d = 0; d < DAYS; d++) {
                for (sl = 0; sl < SLOTS; sl++) {
                    fprintf(fp, "%d %d\n", subj[d][sl], hrs[d][sl]);
                }
            }
            fclose(fp);
        }

        /* Export a readable copy. */
        fp = fopen(exportFile, "w");
        if (fp != NULL) {
            printTimetable(fp, name, subj, hrs);
            fclose(fp);
            printf("  Saved to %s\n", exportFile);
        }
    }
}

/* Print checklist topics one by one using recursion */
void printChecklistRec(FILE *out, const Topic *list, int idx, int count) {
    /* Stop at the end of the list. */
    if (idx >= count) {
        return;
    }

    fprintf(out, "  [ ] %d. %s\n", idx + 1, list[idx].text);

    /* Print the next topic. */
    printChecklistRec(out, list, idx + 1, count);
}

void printChecklist(FILE *out, const char *name, const Topic *list, int count) {
    fprintf(out, RULE "\n  REVISION CHECKLIST - %s\n" RULE "\n", name);
    printChecklistRec(out, list, 0, count);
    fprintf(out, "  Total: %d topic(s)\n" RULE "\n", count);
}

/* Increase the array size when there is no space left. */
int addTopic(Topic **listPtr, int *capPtr, int *countPtr, const char *text) {
    Topic *list = *listPtr;
    int cap = *capPtr;
    int count = *countPtr;

    if (count == cap) {
        int newCap = cap * 2;
        Topic *bigger = (Topic *)realloc(list, (size_t)newCap * sizeof(Topic));
        if (bigger == NULL) {
            return 0; /* Allocation failed. */
        }
        list = bigger;
        cap = newCap;
        *listPtr = list;
        *capPtr = cap;
    }

    strncpy(list[count].text, text, 79);
    list[count].text[79] = '\0';
    *countPtr = count + 1;

    return 1;
}

/* Collect topics for the revision checklist. */
void runChecklist(const char *name) {
    int cap = 2;
    int count = 0;
    int more = 1;
    Topic *list;
    char line[80];
    char safe[MAX_NAME];
    char fname[96];
    FILE *fp;

    /* Allocate initial memory for 2 topics */
    list = (Topic *)malloc((size_t)cap * sizeof(Topic));
    if (list == NULL) {
        printf("  [Error] Out of memory.\n");
        return;
    }

    printf("\n" RULE "\n  QUICK REVISION CHECKLIST\n" RULE "\n");

    while (more == 1) {
        printf("\n  Enter topic #%d to revise: ", count + 1);
        if (!getLine(line, sizeof(line))) {
            break;
        }

        if (line[0] != '\0') {
            int added = addTopic(&list, &cap, &count, line);
            if (!added) {
                break;
            }
        }

        more = getInt("  Add another topic? (1=Yes, 0=No): ", 0, 1);
    }

    printf("\n");
    printChecklist(stdout, name, list, count);

    makeSafeName(name, safe, sizeof(safe));
    snprintf(fname, sizeof(fname), "Ms4_Checklist_%s.txt", safe);

    fp = fopen(fname, "w");
    if (fp != NULL) {
        printChecklist(fp, name, list, count);
        fclose(fp);
        printf("  Saved to %s\n", fname);
    }

    free(list);
}

int main(int argc, char *argv[]) {
    char studentName[MAX_NAME] = "";
    int choice, i;

    /* Handle optional command-line arguments. */
    if (argc >= 2) {
        if (strcmp(argv[1], "--help") == 0) {
            printf("Usage: %s [--guide | --timetable | --help | Your Name]\n", argv[0]);
            return 0;
        }
        if (strcmp(argv[1], "--guide") == 0) {
            showFile("first_year_guide.txt");
            return 0;
        }
        if (strcmp(argv[1], "--timetable") == 0) {
            showFile("class_timetable.txt");
            return 0;
        }

        /* Otherwise join arguments to form the student's name */
        for (i = 1; i < argc; i++) {
            if (i > 1 && strlen(studentName) + 1 < MAX_NAME) {
                strcat(studentName, " ");
            }
            strncat(studentName, argv[i], MAX_NAME - strlen(studentName) - 1);
        }
    }

    printf(RULE "\n   MS4 - First Semester Study Planner\n" RULE "\n");

    if (studentName[0] == '\0') {
        printf("  Enter your name: ");
        if (!getLine(studentName, sizeof(studentName)) || studentName[0] == '\0') {
            strcpy(studentName, "Student");
        }
    }

    /* Keep showing the menu until the student exits. */
    while (1) {
        printf("\n" RULE "\n  Main Menu - %s\n" RULE "\n"
               "  1. First-Year Survival Guide (CA & Sem Rules)\n"
               "  2. Ms4 Study Guide (Subject -> Portion -> Marks)\n"
               "  3. View Class Timetable (Mon - Fri)\n"
               "  4. 7-Day Personal Study Timetable\n"
               "  5. Quick Revision Checklist\n"
               "  6. Exit\n", studentName);

        choice = getInt("  Enter your choice (1-6): ", 1, 6);

        switch (choice) {
            case 1:
                showFile("first_year_guide.txt");
                break;
            case 2:
                runStudyGuide(studentName);
                break;
            case 3:
                showFile("class_timetable.txt");
                break;
            case 4:
                runTimetable(studentName);
                break;
            case 5:
                runChecklist(studentName);
                break;
            case 6:
                printf("\n  Good luck with your exams, %s!\n\n", studentName);
                return 0;
        }
    }
}

