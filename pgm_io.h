#ifndef PGM_IO_H
#define PGM_IO_H

#include "image_ops.h"

Image* read_pgm(const char* filename);
int write_pgm(const char* filename, const Image* img);

#endif