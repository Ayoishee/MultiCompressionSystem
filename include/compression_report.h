#ifndef COMPRESSION_REPORT_H
#define COMPRESSION_REPORT_H

void printCompressionReport(const char *title,
                            const char *compressedFile,
                            const char *decompressedFile,
                            long originalSize,
                            long compressedSize,
                            long decompressedSize);

#endif /* COMPRESSION_REPORT_H */
