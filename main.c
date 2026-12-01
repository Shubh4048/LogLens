#include <ctype.h>
#include <stdio.h>
#include <string.h>
#define MAX_ERRORS 100
#define MAX_LENGTH 256

struct Error
{
    char message[MAX_LENGTH];
    int count;
};
#define MAX_ERRORS 100
#define MAX_LENGTH 256
    char message[MAX_LENGTH];
    int count;

void analyzeErrors(const char *filename)
{
    FILE *file;
    char line[256];

    struct Error errors[MAX_ERRORS];

    int errorTypes = 0;
    int i;
    int j;
    int found;

    struct Error temp;

    // Initialize all error counts
    for (i = 0; i < MAX_ERRORS; i++)
    {
        errors[i].count = 0;
        errors[i].message[0] = '\0';
    }

    // Open the log file
    file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("Could not open file for error analysis.\n");
        return;
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file) != NULL)
    {
        char *tag;
        char *message;

        tag = strstr(line, "[ERROR]");

        // Process only ERROR entries
        if (tag != NULL)
        {
            message = tag + strlen("[ERROR]");

            // Skip spaces after [ERROR]
            while (*message == ' ')
            {
                message++;
            }

            // Remove newline from the message
            message[strcspn(message, "\r\n")] = '\0';

            found = 0;

            // Search for an existing error message
            for (i = 0; i < errorTypes; i++)
            {
                if (strcmp(errors[i].message, message) == 0)
                {
                    errors[i].count++;
                    found = 1;
                    break;
                }
            }

            // Store a new error message
            if (found == 0 && errorTypes < MAX_ERRORS)
            {
                strcpy(errors[errorTypes].message, message);
                errors[errorTypes].count++;

                errorTypes++;
            }
        }
    }

    fclose(file);

    // Display the results
    printf("\n===== REPEATED ERROR ANALYSIS =====\n");


    // Sort errors by frequency (highest first)
    for (i = 0; i < errorTypes - 1; i++)
    {
        for (j = 0; j < errorTypes - i - 1; j++)
        {
            if (errors[j].count < errors[j + 1].count)
            {
                temp = errors[j];

                errors[j] = errors[j + 1];

                errors[j + 1] = temp;
            }
        }
    }


    if (errorTypes == 0)
    {
        printf("No errors found.\n");
    }

    for (i = 0; i < errorTypes; i++)
    {
        printf("%-35s : %d\n",
               errors[i].message,
               errors[i].count);
    }

    printf("==================================\n");
}


void convertToLower(char str[])
{
    int i;

    for (i = 0; str[i] != '\0'; i++)
    {
        str[i] = (char)tolower((unsigned char)str[i]);
    }
}
void searchLogs(const char *filename)
{
    FILE *file;
    char line[256];
    char lineLower[256];

    char keyword[100];
    char keywordLower[100];

    int matches = 0;

    printf("\nEnter keyword to search: ");

    // Read keyword from user
    if (fgets(keyword, sizeof(keyword), stdin) == NULL)
    {
        return;
    }

    // Remove newline from keyword
    strcpy(keywordLower, keyword);
    convertToLower(keywordLower);
    keyword[strcspn(keyword, "\r\n")] = '\0';

    if (keyword[0] == '\0')
    {
        printf("Search keyword cannot be empty.\n");
        return;
    }

    // Open log file
    file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("Could not open file for searching.\n");
        return;
    }

    printf("\n===== SEARCH RESULTS =====\n");

    // Search every line
    while (fgets(line, sizeof(line), file) != NULL)
    {
        strcpy(lineLower, line);
        convertToLower(lineLower);

        if (strstr(line, keyword) != NULL)
        {
            printf("%s", line);
            matches++;
        }
    }

    fclose(file);

    printf("\nMatching lines: %d\n", matches);
    printf("=========================\n");
}
void filterLogs(const char *filename)
{
    FILE *file;
    char line[256];
    int choice;
    int matches = 0;

    printf("\n===== LOGLENS SEVERITY FILTER =====\n");
    printf("1. INFO\n");
    printf("2. WARNING\n");
    printf("3. ERROR\n");
    printf("4. ALL\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("Unable to open file.\n");
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if ((choice == 1 && strstr(line, "[INFO]") != NULL) ||
            (choice == 2 && strstr(line, "[WARNING]") != NULL) ||
            (choice == 3 && strstr(line, "[ERROR]") != NULL) ||
            choice == 4)
        {
            printf("%s", line);
            matches++;
        }
    }

    fclose(file);

    printf("\nTotal matching entries: %d\n", matches);
}
void exportReport(const char *filename)
{
    FILE *file;
    FILE *report;

    char line[256];

    int total = 0;
    int info = 0;
    int warning = 0;
    int error = 0;
    int unknown = 0;

    file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("Unable to open log file.\n");
        return;
    }

    report = fopen("report.txt", "w");

    if (report == NULL)
    {
        printf("Unable to create report file.\n");
        fclose(file);
        return;
    }

    /* Count log entries */
    while (fgets(line, sizeof(line), file) != NULL)
    {
        total++;

        if (strstr(line, "[INFO]") != NULL)
            info++;
        else if (strstr(line, "[WARNING]") != NULL)
            warning++;
        else if (strstr(line, "[ERROR]") != NULL)
            error++;
        else
            unknown++;
    }

    /* Write the summary to the report */
    fprintf(report, "========== LOGLENS REPORT ==========\n\n");

    fprintf(report, "Total entries   : %d\n", total);
    fprintf(report, "INFO entries    : %d\n", info);
    fprintf(report, "WARNING entries : %d\n", warning);
    fprintf(report, "ERROR entries   : %d\n", error);
    fprintf(report, "Unknown entries : %d\n\n", unknown);

    fprintf(report, "========== ORIGINAL LOGS ==========\n\n");

    /* Return to the beginning of the file */
    rewind(file);

    /* Copy all log entries into the report */
    while (fgets(line, sizeof(line), file) != NULL)
    {
        fprintf(report, "%s", line);
    }

    fprintf(report, "\n===================================\n");

    fclose(file);
    fclose(report);

    printf("\nReport exported successfully to report.txt\n");
}
int main()
{
    FILE *file;

    char line[256];

    int total = 0;
    int info = 0;
    int warning = 0;
    int error = 0;
    int unknown = 0;

    file = fopen("sample_logs.txt.cpp", "r");

    if (file == NULL)
    {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        total++;

        if (strstr(line, "[INFO]") != NULL)
        {
            info++;
        }
        else if (strstr(line, "[WARNING]") != NULL)
        {
            warning++;
        }
        else if (strstr(line, "[ERROR]") != NULL)
        {
            error++;
        }
        else
        {
            unknown++;
        }
    }

    fclose(file);

    printf("\n========== LOGLENS ==========\n");

    printf("Total entries : %d\n", total);
    printf("INFO entries  : %d\n", info);
    printf("WARNING       : %d\n", warning);
    printf("ERROR entries : %d\n", error);
    printf("Unknown entries: %d\n", unknown);

    printf("============================\n");
    analyzeErrors("sample_logs.txt.cpp");
    searchLogs("sample_logs.txt.cpp");
    filterLogs("sample_logs.txt.cpp");
    exportReport("sample_logs.txt.cpp");

    return 0;
}
