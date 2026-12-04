#include <stdio.h>

#include "compression_report.h"

void printCompressionReport(const char *title,
                            const char *compressedFile,
                            const char *decompressedFile,
                            long originalSize,
                            long compressedSize,
                            long decompressedSize)
{
    double reduction = 0.0;
    if (originalSize > 0 && compressedSize < originalSize)
        reduction = (1.0 - (double)compressedSize / originalSize) * 100.0;

    double ratio = compressedSize > 0
                       ? (double)originalSize / compressedSize
                       : 1.0;

    int filled = (int)(reduction / 10.0);
    if (filled > 10)
        filled = 10;
    if (filled < 0)
        filled = 0;

    char bar[11];
    for (int i = 0; i < 10; i++)
        bar[i] = i < filled ? '#' : '-';
    bar[10] = '\0';

    const char *stars;
    const char *verdict;

    if (reduction >= 85)
    {
        stars = "*****";
        verdict = "EXCELLENT";
    }
    else if (reduction >= 70)
    {
        stars = "**** ";
        verdict = "GREAT";
    }
    else if (reduction >= 50)
    {
        stars = "***  ";
        verdict = "GOOD";
    }
    else if (reduction >= 30)
    {
        stars = "**   ";
        verdict = "FAIR";
    }
    else
    {
        stars = "*    ";
        verdict = "LOW";
    }

    printf("\n+---------------------------------------------------------------+\n");
    printf("| %-61s |\n", title);
    printf("+---------------------------------------------------------------+\n");
    printf("| Compressed file   : %-40s |\n", compressedFile);
    printf("| Decompressed file : %-40s |\n", decompressedFile);
    printf("+---------------------------------------------------------------+\n");
    printf("| Original size     : %-10ld bytes                         |\n", originalSize);
    printf("| Compressed size   : %-10ld bytes                         |\n", compressedSize);
    if (decompressedSize >= 0)
        printf("| Decompressed size : %-10ld bytes                         |\n", decompressedSize);
    printf("+---------------------------------------------------------------+\n");
    printf("| Space saved       : %-6.2f%% [%-10s]                      |\n", reduction, bar);
    printf("| Ratio             : %-10.2f : 1                           |\n", ratio);
    printf("| Rating            : %-10s %-5s                          |\n", verdict, stars);
    printf("+---------------------------------------------------------------+\n\n");
}
