#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "huffman.h"
#include "text_compress.h"
#include "compression_report.h"
#include "path_utils.h"

/* Converts a compressed bit-string back into the original text HF*/
static int decodeBitString(const char *bits, int bitLen,
                            HuffmanCode *codes, int codeCount,
                            unsigned char *out, long originalSize)
{
    int  outIdx = 0;
    char cur[256] = "";
    int  curIdx   = 0;

    for (int i = 0; i < bitLen && outIdx < originalSize; i++) {
        cur[curIdx++] = bits[i];
        cur[curIdx]   = '\0';

        for (int j = 0; j < codeCount; j++) 
        {
            if (strcmp(cur, codes[j].code) == 0) 
            {
                out[outIdx++] = codes[j].character;
                curIdx = 0;
                cur[0] = '\0';
                break;
            }
        }
    }
    return outIdx;
}

static void compressTextHuffman(const char *inputFile)
{
    printf("\n=== TEXT FILE COMPRESSION ===\n");
    printf("Algorithm : Huffman Coding\n");

    FILE *fp = fopen(inputFile, "rb");

    if (!fp) 
    {
        printf("Error opening file: %s\n", inputFile);
        return;
    }

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    fseek(fp, 0, SEEK_SET); //Reset file pointer back to the beginning of file

    if (fileSize == 0)
     {
        printf("Input file is empty.\n");
        fclose(fp);
        return;
    }

    char outFile[MAX_FILENAME];
    char decFile[MAX_FILENAME];
    if (!buildOutputPath(inputFile,
                         TEXT_OUTPUT_DIRECTORY,
                         "_compressed.huff",
                         outFile,
                         sizeof(outFile)) ||
        !buildOutputPath(inputFile,
                         TEXT_OUTPUT_DIRECTORY,
                         "_decompressed.txt",
                         decFile,
                         sizeof(decFile)))
    {
        printf("Output path is too long.\n");
        fclose(fp);
        return;
    }

    unsigned char *text = (unsigned char *)malloc(fileSize);
    fread(text, 1, fileSize, fp);
    fclose(fp);

    HuffmanCode  codes[256];
    int codeCount = 0;

    HuffmanNode *root = buildHuffmanTree(text, (int)fileSize, codes, &codeCount);
    
    if (!root) 
    {
        printf("Failed to build Huffman tree\n");
        free(text);
        return;
    }
    /* --- Encode: build bit-string for the whole file --- */
    char *bitStr = (char *)malloc(fileSize * 8);
    if (!bitStr)
     {
       printf("Memory allocation failed\n");
       freeHuffmanTree(root);
       free(text);
       return;
     }
    bitStr[0] = '\0'; 
    int   bitLen = 0;
 
    for (int i = 0; i < (int)fileSize; i++) {
        for (int j = 0; j < codeCount; j++) {
            if (text[i] == codes[j].character) {
                int clen = (int)strlen(codes[j].code);
                memcpy(bitStr + bitLen, codes[j].code, clen);//des,source,len
                bitLen += clen;
                break;
            }
        }
    }
    
    fp = fopen(outFile, "wb");

    fwrite(&codeCount, sizeof(int), 1, fp);
    for (int i = 0; i < codeCount; i++) {
        int clen = (int)strlen(codes[i].code);
        fwrite(&codes[i].character, sizeof(unsigned char), 1, fp);
        fwrite(&clen, sizeof(int), 1, fp);
        fwrite(codes[i].code, sizeof(char), clen, fp);
    }

    fwrite(&fileSize, sizeof(long), 1, fp);
    fwrite(&bitLen, sizeof(int), 1, fp);
    fwrite(bitStr, sizeof(char), bitLen, fp);
    fclose(fp);

    long compBytes;
    compBytes = bitLen / 8;

    if (bitLen % 8 != 0)
     {
        compBytes = compBytes + 1;
     }
     else
      {
       compBytes = bitLen / 8;
      }

  /*--- Auto-decompress: decode the bit-string we just created --- */
    unsigned char *decoded = (unsigned char *)malloc(fileSize + 1);
    int decLen = decodeBitString(bitStr, bitLen, 
                                 codes, codeCount,
                                 decoded, fileSize);
 
    fp = fopen(decFile, "wb");
    fwrite(decoded, 1, decLen, fp);
    fclose(fp);
 
    printCompressionReport("COMPRESSION SUMMARY (HUFFMAN CODING)",
                           outFile,
                           decFile,
                           fileSize,
                           compBytes,
                           decLen);
 
    free(text);
    free(bitStr);
    free(decoded);
    freeHuffmanTree(root);
}

void processTextFile(const char *fileName, int operation)
{
    if (operation == 1)
    {
        compressTextHuffman(fileName);
    }
    else
    {
        printf("Invalid operation! Use 1 = compress, 2 = decompress\n");
    }
}
