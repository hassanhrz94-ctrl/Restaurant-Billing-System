/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: menu.c
 * Description: Dashboard presentation, navigation menus, and shared safe
 *              terminal input/output utilities.
 * Contributor: MEMBER 1 (Main Menu and Food Management)
 * ============================================================================
 */

#include "../include/menu.h"
#include "../include/common.h"

#ifdef _WIN32
    #include <direct.h>   /* For _mkdir on Windows */
#else
    #include <sys/stat.h>  /* For mkdir on Unix/Linux */
    #include <sys/types.h>
#endif

/* ============================================================================
 * Shared Console Input & Output Utility Implementations
 * ============================================================================ */

/**
 * Safely reads a line from standard input into a buffer.
 * Strips trailing newline characters ('\n' or '\r').
 * Flushes extra characters if input exceeded buffer length to avoid buffer pollution.
 */
bool readSafeLine(char *buffer, int maxLen) {
    if (buffer == NULL || maxLen <= 0) {
        return false;
    }

    if (fgets(buffer, maxLen, stdin) == NULL) {
        return false;
    }

    /* Check if newline exists in the read buffer */
    size_t len = strlen(buffer);
    if (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
        /* Strip the newline character(s) */
        while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
            buffer[len - 1] = '\0';
            len--;
        }
    } else if (len == (size_t)(maxLen - 1)) {
        /* Input was longer than buffer, consume leftover characters until newline or EOF */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard remaining characters */
        }
    }

    return true;
}

/**
 * Prompts the user repeatedly until a valid integer within [min, max] is entered.
 * Protects against non-numeric character strings and out-of-range numbers.
 */
int getSafeInt(const char *prompt, int min, int max) {
    char inputBuffer[128];
    long value;
    char *endPtr;

    while (1) {
        printf("%s", prompt);
        if (!readSafeLine(inputBuffer, sizeof(inputBuffer))) {
            printf("[ERROR] Failed to read input. Please try again.\n");
            continue;
        }

        /* Check for empty input */
        if (inputBuffer[0] == '\0') {
            printf("[WARNING] Input cannot be blank. Please enter a number between %d and %d.\n", min, max);
            continue;
        }

        /* Convert string to long integer with base 10 */
        value = strtol(inputBuffer, &endPtr, 10);

        /* Validate that characters were numeric and endPtr reached string end */
        if (endPtr == inputBuffer || *endPtr != '\0') {
            printf("[ERROR] Invalid numeric input! Please enter digits only.\n");
            continue;
        }

        /* Validate range */
        if (value < min || value > max) {
            printf("[ERROR] Out of range! Value must be between %d and %d.\n", min, max);
            continue;
        }

        return (int)value;
    }
}

/**
 * Prompts the user repeatedly until a valid double within [min, max] is entered.
 */
double getSafeDouble(const char *prompt, double min, double max) {
    char inputBuffer[128];
    double value;
    char *endPtr;

    while (1) {
        printf("%s", prompt);
        if (!readSafeLine(inputBuffer, sizeof(inputBuffer))) {
            printf("[ERROR] Failed to read input. Please try again.\n");
            continue;
        }

        if (inputBuffer[0] == '\0') {
            printf("[WARNING] Input cannot be blank. Please enter a number.\n");
            continue;
        }

        value = strtod(inputBuffer, &endPtr);

        if (endPtr == inputBuffer || *endPtr != '\0') {
            printf("[ERROR] Invalid decimal input! Please enter a valid number.\n");
            continue;
        }

        if (value < min || value > max) {
            printf("[ERROR] Value must be between %.2f and %.2f.\n", min, max);
            continue;
        }

        return value;
    }
}

/**
 * Prompts the user for a Yes/No question and validates input.
 * Accepts 'Y', 'y', 'N', 'n'. Returns true for Yes, false for No.
 */
bool getYesNoConfirmation(const char *prompt) {
    char inputBuffer[32];

    while (1) {
        printf("%s", prompt);
        if (!readSafeLine(inputBuffer, sizeof(inputBuffer))) {
            continue;
        }

        if (strlen(inputBuffer) == 1) {
            char c = inputBuffer[0];
            if (c == 'y' || c == 'Y') {
                return true;
            }
            if (c == 'n' || c == 'N') {
                return false;
            }
        }

        printf("[WARNING] Please answer with 'Y' (Yes) or 'N' (No).\n");
    }
}

/**
 * Prints a horizontal decorative divider line of a specified character and length.
 */
void printDivider(char ch, int length) {
    for (int i = 0; i < length; i++) {
        putchar(ch);
    }
    putchar('\n');
}

/**
 * Prints a centered, styled section header banner.
 */
void printHeader(const char *title) {
    printf("\n");
    printDivider('=', 68);
    printf("  %-64s\n", title);
    printDivider('=', 68);
}

/**
 * Populates a string buffer with the formatted current local date and time.
 * Format: YYYY-MM-DD HH:MM:SS
 */
void getCurrentDateTime(char *buffer, int maxLen) {
    if (buffer == NULL || maxLen <= 0) {
        return;
    }

    time_t rawTime = time(NULL);
    struct tm *timeInfo = localtime(&rawTime);

    if (timeInfo != NULL) {
        strftime(buffer, maxLen, "%Y-%m-%d %H:%M:%S", timeInfo);
    } else {
        snprintf(buffer, maxLen, "Unknown Date/Time");
    }
}

/**
 * Pauses terminal output until the user presses Enter to proceed.
 */
void pauseForUser(void) {
    printf("\nPress [Enter] to return to the menu...");
    char temp[16];
    readSafeLine(temp, sizeof(temp));
}

/**
 * Ensures the target directory exists on disk, creating it if necessary.
 * Cross-platform compatible with Windows and POSIX systems.
 */
bool ensureDirectoryExists(const char *folderPath) {
    if (folderPath == NULL || folderPath[0] == '\0') {
        return false;
    }

#ifdef _WIN32
    /* _mkdir returns 0 on success, -1 if folder already exists or error */
    _mkdir(folderPath);
#else
    mkdir(folderPath, 0777);
#endif

    return true;
}

/* ============================================================================
 * Dashboard & Navigation Display Functions
 * ============================================================================ */

/**
 * Displays the initial application welcome banner.
 */
void displayWelcomeScreen(void) {
    printf("\n");
    printDivider('*', 68);
    printf("*                                                                  *\n");
    printf("*                           FOOD CORNER                            *\n");
    printf("*                    RESTAURANT BILLING SYSTEM                     *\n");
    printf("*                    Your Food, Our Passion!                       *\n");
    printf("*                                                                  *\n");
    printDivider('*', 68);
    printf(" Welcome to Food Corner POS System! Manage orders smoothly and quickly.\n\n");
}

/**
 * Displays the main dashboard navigation options.
 */
void displayMainMenu(void) {
    printf("\n");
    printDivider('=', 68);
    printf("                    MAIN DASHBOARD MENU\n");
    printDivider('=', 68);
    printf("  [1] View Food Menu\n");
    printf("  [2] Create New Order\n");
    printf("  [3] View Sales Report\n");
    printf("  [4] Exit Application\n");
    printDivider('-', 68);
}

/**
 * Displays an exit appreciation message when quitting the program.
 */
void displayExitScreen(void) {
    printf("\n");
    printDivider('=', 68);
    printf("    Thank you for using Food Corner POS System!\n");
    printf("    \"Your Food, Our Passion!\" - Have a wonderful day!\n");
    printDivider('=', 68);
    printf("\n");
}
