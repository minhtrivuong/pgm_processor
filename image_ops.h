#ifndef IMAGE_OPS_H
#define IMAGE_OPS_H

// Cau truc dai dien cho mot buc anh PGM
typedef struct {
    int width;               // Chieu rong (so cot)
    int height;              // Chieu cao (so hang)
    int max_val;             // Gia tri muc xam toi da (thuong la 255)
    char format[3];          // Dinh dang "P2" (ASCII) hoac "P5" (Binary)
    unsigned char** pixels;  // Con tro cap 2 tro toi ma tran pixel 2D
} Image;

// Quan ly bo nho dong 2D
Image* alloc_image(int width, int height, int max_val, const char* format);
void free_image(Image* img);

// Cac phep bien doi anh
void invert_image(Image* img);
void flip_horizontal(Image* img);
void flip_vertical(Image* img);
Image* rotate_90_cw(const Image* img);
Image* rotate_90_ccw(const Image* img);
void adjust_brightness(Image* img, int delta);
void adjust_contrast(Image* img, double factor);

#endif