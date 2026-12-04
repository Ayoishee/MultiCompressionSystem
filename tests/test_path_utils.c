#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "path_utils.h"

int main(void)
{
    assert(pathHasExtension("sample.txt", ".txt"));
    assert(pathHasExtension("SAMPLE.TXT", ".txt"));
    assert(pathHasExtension("folder.with.dot/image.BMP", ".bmp"));
    assert(!pathHasExtension("sample.txt.bak", ".txt"));
    assert(!pathHasExtension("sample", ".txt"));

    char output[128];
    assert(buildOutputPath("data/input/text/article.txt",
                           "data/output/text",
                           "_compressed.huff",
                           output,
                           sizeof(output)));
    assert(strcmp(output,
                  "data/output/text/article_compressed.huff") == 0);

    assert(buildOutputPath("folder.with.dot/archive.name.txt",
                           "output",
                           "_decoded.txt",
                           output,
                           sizeof(output)));
    assert(strcmp(output, "output/archive.name_decoded.txt") == 0);

    char tooSmall[8];
    assert(!buildOutputPath("article.txt",
                            "data/output/text",
                            "_compressed.huff",
                            tooSmall,
                            sizeof(tooSmall)));

    puts("path_utils tests passed");
    return 0;
}
