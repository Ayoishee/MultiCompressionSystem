#ifndef PATH_UTILS_H
#define PATH_UTILS_H

#include <stddef.h>

#define TEXT_OUTPUT_DIRECTORY  "data/output/text"
#define IMAGE_OUTPUT_DIRECTORY "data/output/images"

int pathHasExtension(const char *path, const char *extension);

int buildOutputPath(const char *inputPath,
                    const char *outputDirectory,
                    const char *suffix,
                    char *outputPath,
                    size_t outputPathSize);

long fileSizeInBytes(const char *path);

#endif /* PATH_UTILS_H */
