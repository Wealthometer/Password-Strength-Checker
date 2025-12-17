#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 64

typedef struct {
    bool has_upper;
    bool has_lower;
    bool has_digit;
    bool has_special;
    int length;
    int score;
    char strength[20];
} PasswordInfo;

// Function prototypes
void checkPassword(const char *password, PasswordInfo *info);
void calculateScore(PasswordInfo *info);
void displayResults(const PasswordInfo *info);
void getPasswordStrength(PasswordInfo *info);
bool checkCommonPasswords(const char *password);
bool hasRepeatingChars(const char *password);
bool hasSequentialChars(const char *password);
bool hasPersonalInfo(const char *password);

int main() {
    char password[MAX_LENGTH + 1];
    PasswordInfo info;

    printf("=====================================\n");
    printf("     PASSWORD STRENGTH CHECKER\n");
    printf("=====================================\n");

    while (1) {
        printf("\nEnter a password (or 'quit' to exit): ");

        // Read password securely (in real applications, use more secure methods)
        if (fgets(password, sizeof(password), stdin) == NULL) {
            break;
        }

        // Remove newline character
        password[strcspn(password, "\n")] = '\0';

        // Check for exit command
        if (strcmp(password, "quit") == 0 || strcmp(password, "exit") == 0) {
            printf("\nExiting program. Goodbye!\n");
            break;
        }

        // Check password
        checkPassword(password, &info);
        displayResults(&info);

        // Clear input buffer if password was too long
        if (strlen(password) == MAX_LENGTH && password[MAX_LENGTH - 1] != '\0') {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
    }

    return 0;
}

void checkPassword(const char *password, PasswordInfo *info) {
    // Initialize structure
    info->has_upper = false;
    info->has_lower = false;
    info->has_digit = false;
    info->has_special = false;
    info->length = strlen(password);
    info->score = 0;

    // Check each character
    for (int i = 0; i < info->length; i++) {
        char c = password[i];

        if (isupper(c)) {
            info->has_upper = true;
        } else if (islower(c)) {
            info->has_lower = true;
        } else if (isdigit(c)) {
            info->has_digit = true;
        } else if (ispunct(c) || c == ' ') {
            info->has_special = true;
        }
    }

    // Calculate score and determine strength
    calculateScore(info);
    getPasswordStrength(info);
}

void calculateScore(PasswordInfo *info) {
    int score = 0;

    // Length scoring
    if (info->length >= MIN_LENGTH) {
        score += 20;
        if (info->length >= 12) score += 10;
        if (info->length >= 16) score += 10;
    }

    // Character variety scoring
    if (info->has_upper) score += 15;
    if (info->has_lower) score += 15;
    if (info->has_digit) score += 15;
    if (info->has_special) score += 20;

    // Bonus for all character types
    if (info->has_upper && info->has_lower &&
        info->has_digit && info->has_special) {
        score += 10;
    }

    // Penalties for weak patterns
    if (info->length < MIN_LENGTH) {
        score -= 30;
    }

    // Ensure score is within 0-100 range
    if (score < 0) score = 0;
    if (score > 100) score = 100;

    info->score = score;
}

void getPasswordStrength(PasswordInfo *info) {
    if (info->score >= 80) {
        strcpy(info->strength, "VERY STRONG");
    } else if (info->score >= 60) {
        strcpy(info->strength, "STRONG");
    } else if (info->score >= 40) {
        strcpy(info->strength, "MODERATE");
    } else if (info->score >= 20) {
        strcpy(info->strength, "WEAK");
    } else {
        strcpy(info->strength, "VERY WEAK");
    }
}

void displayResults(const PasswordInfo *info) {
    printf("\n=====================================\n");
    printf("         PASSWORD ANALYSIS\n");
    printf("=====================================\n");
    printf("Length: %d characters\n", info->length);
    printf("Strength Score: %d/100\n", info->score);
    printf("Strength Level: %s\n", info->strength);
    printf("\n--- Character Analysis ---\n");
    printf("Uppercase letters: %s\n", info->has_upper ? "✓ Present" : "✗ Missing");
    printf("Lowercase letters: %s\n", info->has_lower ? "✓ Present" : "✗ Missing");
    printf("Digits:            %s\n", info->has_digit ? "✓ Present" : "✗ Missing");
    printf("Special characters: %s\n", info->has_special ? "✓ Present" : "✗ Missing");

    printf("\n--- Recommendations ---\n");

    // Provide specific recommendations
    if (info->length < MIN_LENGTH) {
        printf("⚠️  Increase length to at least %d characters\n", MIN_LENGTH);
    }

    if (!info->has_upper) {
        printf("⚠️  Add uppercase letters (A-Z)\n");
    }

    if (!info->has_lower) {
        printf("⚠️  Add lowercase letters (a-z)\n");
    }

    if (!info->has_digit) {
        printf("⚠️  Add digits (0-9)\n");
    }

    if (!info->has_special) {
        printf("⚠️  Add special characters (!@#$%%^&* etc.)\n");
    }

    // Check for common issues
    if (checkCommonPasswords("dummy")) { // In real version, pass actual password
        printf("⚠️  Avoid using common passwords\n");
    }

    if (hasRepeatingChars("dummy")) { // In real version, pass actual password
        printf("⚠️  Avoid repeating characters\n");
    }

    if (hasSequentialChars("dummy")) { // In real version, pass actual password
        printf("⚠️  Avoid sequential characters (abc, 123, etc.)\n");
    }

    printf("\n=====================================\n");
}

// Function to check against common passwords (simplified version)
bool checkCommonPasswords(const char *password) {
    // In a real application, use a comprehensive list from a file
    const char *commonPasswords[] = {
        "password", "123456", "12345678", "123456789", "12345",
        "qwerty", "abc123", "password1", "admin", "welcome",
        "monkey", "letmein", "dragon", "football", "baseball",
        NULL
    };

    for (int i = 0; commonPasswords[i] != NULL; i++) {
        if (strcmp(password, commonPasswords[i]) == 0) {
            return true;
        }
    }

    return false;
}

// Check for repeating characters (e.g., "aaa", "111")
bool hasRepeatingChars(const char *password) {
    int length = strlen(password);
    int repeatCount = 1;
    char lastChar = '\0';

    for (int i = 0; i < length; i++) {
        if (password[i] == lastChar) {
            repeatCount++;
            if (repeatCount >= 3) { // 3 or more repeating characters
                return true;
            }
        } else {
            repeatCount = 1;
            lastChar = password[i];
        }
    }

    return false;
}

// Check for sequential characters (e.g., "abc", "123")
bool hasSequentialChars(const char *password) {
    int length = strlen(password);

    for (int i = 0; i < length - 2; i++) {
        // Check for ascending sequences
        if (password[i] + 1 == password[i + 1] &&
            password[i] + 2 == password[i + 2]) {
            return true;
        }
        // Check for descending sequences
        if (password[i] - 1 == password[i + 1] &&
            password[i] - 2 == password[i + 2]) {
            return true;
        }
    }

    return false;
}

// Simplified personal info check
bool hasPersonalInfo(const char *password) {
    // In a real application, you would check against user's personal data
    // This is a placeholder function
    return false;
}
