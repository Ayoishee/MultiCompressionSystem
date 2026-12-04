#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "path_utils.h"

static const char *fileNameFromPath(const char *path)
{
    const char *forwardSlash = strrchr(path, '/');
    const char *backSlash = strrchr(path, '\\');
    const char *separator = forwardSlash;

    if (backSlash != NULL && (separator == NULL || backSlash > separator))
        separator = backSlash;

    return separator == NULL ? path : separator + 1;
}

int pathHasExtension(const char *path, const char *extension)
{
    if (path == NULL || extension == NULL)
        return 0;

    const char *fileName = fileNameFromPath(path);
    const char *dot = strrchr(fileName, '.');

    if (dot == NULL)
        return 0;

    while (*dot != '\0' && *extension != '\0')
    {
        unsigned char pathCharacter = (unsigned char)*dot;
        unsigned char extensionCharacter = (unsigned char)*extension;

        if (tolower(pathCharacter) != tolower(extensionCharacter))
            return 0;

        dot++;
        extension++;
    }

    return *dot == '\0' && *extension == '\0';
}

int buildOutputPath(const char *inputPath,
                    const char *outputDirectory,
                    const char *suffix,
                    char *outputPath,
                    size_t outputPathSize)
{
    if (inputPath == NULL || outputDirectory == NULL || suffix == NULL ||
        outputPath == NULL || outputPathSize == 0)
        return 0;

    const char *fileName = fileNameFromPath(inputPath);
    const char *dot = strrchr(fileName, '.');
    size_t stemLength = dot == NULL ? strlen(fileName) : (size_t)(dot - fileName);

    int written = snprintf(outputPath,
                           outputPathSize,
                           "%s/%.*s%s",
                           outputDirectory,
                           (int)stemLength,
                           fileName,
                           suffix);

    return written >= 0 && (size_t)written < outputPathSize;
}

long fileSizeInBytes(const char *path)
{
    FILE *file = fopen(path, "rb");
    if (file == NULL)
        return 0;

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return 0;
    }

    long size = ftell(file);
    fclose(file);
    return size < 0 ? 0 : size;
}
