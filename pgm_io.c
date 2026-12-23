#include "pgm_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Bo qua khoang trang va cac dong comment bat dau bang '#' trong header PGM
static void skip_comments(FILE* fp) {
    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        if (isspace(ch)) {
            continue;
        } else if (ch == '#') {
            // Doc bo cho den khi gap ky tu xuong dong
            while ((ch = fgetc(fp)) != EOF && ch != '\n');
        } else {
            // Tra lai ky tu khong phai comment/khoang trang vao luong doc
            ungetc(ch, fp);
            break;
        }
    }
}

Image* read_pgm(const char* filename) {
    FILE* fp = fopen(filename, "rb"); // Mo che do "rb" de doc an toan ca P2 va P5 tren Windows
    if (!fp) {
        fprintf(stderr, "Loi: Khong the mo file '%s'\n", filename);
        return NULL;
    }

    char format[3];
    if (fscanf(fp, "%2s", format) != 1 || (strcmp(format, "P2") != 0 && strcmp(format, "P5") != 0)) {
        fprintf(stderr, "Loi: Dinh dang file khong hop le (chi ho tro P2 hoac P5)\n");
        fclose(fp);
        return NULL;
    }

    skip_comments(fp);
    int width, height, max_val;
    if (fscanf(fp, "%d", &width) != 1 || width <= 0) {
        fprintf(stderr, "Loi: Chieu rong (width) khong hop le\n");
        fclose(fp);
        return NULL;
    }

    skip_comments(fp);
    if (fscanf(fp, "%d", &height) != 1 || height <= 0) {
        fprintf(stderr, "Loi: Chieu cao (height) khong hop le\n");
        fclose(fp);
        return NULL;
    }

    skip_comments(fp);
    if (fscanf(fp, "%d", &max_val) != 1 || max_val <= 0 || max_val > 255) {
        fprintf(stderr, "Loi: Gia tri max_val phai nam trong [1, 255]\n");
        fclose(fp);
        return NULL;
    }

    // Nuot dung 1 ky tu khoang trang (thuong la '\n') ngay sau max_val
    fgetc(fp);

    Image* img = alloc_image(width, height, max_val, format);
    if (!img) {
        fprintf(stderr, "Loi: Khong du bo nho de cap phat ma tran anh\n");
        fclose(fp);
        return NULL;
    }

    if (strcmp(format, "P2") == 0) {
        // Doc du lieu dang ASCII
        for (int r = 0; r < height; r++) {
            for (int c = 0; c < width; c++) {
                int val;
                if (fscanf(fp, "%d", &val) != 1) {
                    fprintf(stderr, "Loi: File P2 bi thieu du lieu pixel\n");
                    free_image(img);
                    fclose(fp);
                    return NULL;
                }
                img->pixels[r][c] = (unsigned char)val;
            }
        }
    } else {
        // Doc du lieu dang Binary (P5)
        for (int r = 0; r < height; r++) {
            size_t read_count = fread(img->pixels[r], sizeof(unsigned char), width, fp);
            if (read_count != (size_t)width) {
                fprintf(stderr, "Loi: File P5 bi thieu du lieu pixel\n");
                free_image(img);
                fclose(fp);
                return NULL;
            }
        }
    }

    fclose(fp);
    return img;
}

int write_pgm(const char* filename, const Image* img) {
    if (!img || !img->pixels) return 0;

    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Loi: Khong the tao file '%s'\n", filename);
        return 0;
    }

    // Ghi header PGM
    fprintf(fp, "%s\n%d %d\n%d\n", img->format, img->width, img->height, img->max_val);

    if (strcmp(img->format, "P2") == 0) {
        for (int r = 0; r < img->height; r++) {
            for (int c = 0; c < img->width; c++) {
                fprintf(fp, "%d ", img->pixels[r][c]);
            }
            fprintf(fp, "\n");
        }
    } else {
        for (int r = 0; r < img->height; r++) {
            fwrite(img->pixels[r], sizeof(unsigned char), img->width, fp);
        }
    }

    fclose(fp);
    return 1;
}