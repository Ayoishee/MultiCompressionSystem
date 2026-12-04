
#include <stdio.h>

#include "types.h"
#include "path_utils.h"

FileType detectFileType(const char *fileName)
{
    if (pathHasExtension(fileName, ".txt"))
        return TEXT_FILE;

    if (pathHasExtension(fileName, ".bmp"))
    {
        FILE *fp = fopen(fileName, "rb");
        if (fp) 
        {
            BMPFileHeader fileHeader;
            BMPInfoHeader infoHeader;

            fread(&fileHeader, sizeof(BMPFileHeader),1,fp);
            fread(&infoHeader, sizeof(BMPInfoHeader),1,fp);
            fclose(fp);

            if (infoHeader.biBitCount == 8)
            {     
                      return BMP_FILE;
            }

            if (infoHeader.biBitCount == 24 ||
                infoHeader.biBitCount == 32)      
                return FILE_COLOR;

        }
        return BMP_FILE; 
    }
    return UNKNOWN_FILE;
}
