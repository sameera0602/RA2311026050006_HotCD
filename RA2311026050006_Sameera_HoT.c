#include <stdio.h>
#include <string.h>

// Structure to hold lexical data for a source file
struct SourceFile {
    char fileName[50];
    int totalTokens;
    int totalLines;
    float tokenDensity;
    int isTokenHeavy; // 1 for True, 0 for False
};

// Threshold for determining if a file is "Token Heavy"
#define DENSITY_THRESHOLD 12.0

int main() {
    // 1. Data processing (using arrays/structures)
    // Simulating lexical analysis logs from multiple source files
    struct SourceFile files[] = {
        {"main.c", 450, 50, 0.0, 0},
        {"utils.h", 120, 20, 0.0, 0},
        {"parser.c", 2500, 150, 0.0, 0},
        {"lexer.l", 850, 100, 0.0, 0},
        {"math_ops.c", 130, 25, 0.0, 0}
    };
    
    int numFiles = sizeof(files) / sizeof(files[0]);

    printf("=================================================================\n");
    printf("         Lexical Analysis - Token Density Indicator              \n");
    printf("=================================================================\n");
    printf("%-15s | %-10s | %-10s | %-10s | %-15s\n", "File Name", "Tokens", "Lines", "Density", "Is Heavy Flag");
    printf("-----------------------------------------------------------------\n");

    // 2. Feature computation & 3. Flag generation (using conditions)
    for (int i = 0; i < numFiles; i++) {
        // Compute the Token Density
        if (files[i].totalLines > 0) {
            files[i].tokenDensity = (float)files[i].totalTokens / files[i].totalLines;
        } else {
            files[i].tokenDensity = 0.0;
        }

        // Generate flag if the density exceeds the defined threshold
        if (files[i].tokenDensity > DENSITY_THRESHOLD) {
            files[i].isTokenHeavy = 1;
        } else {
            files[i].isTokenHeavy = 0;
        }

        // 4. Display output clearly using printf()
        printf("%-15s | %-10d | %-10d | %-10.2f | %-15s\n", 
               files[i].fileName, 
               files[i].totalTokens, 
               files[i].totalLines, 
               files[i].tokenDensity, 
               files[i].isTokenHeavy ? "[YES] Heavy" : "[NO] Normal");
    }

    printf("=================================================================\n");
    printf("\nAnalysis Complete. Threshold used: %.1f tokens/line.\n", DENSITY_THRESHOLD);

    return 0;
}
