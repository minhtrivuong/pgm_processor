#include "image.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Ham phu tro: ep gia tri pixel nam trong khoang [0, 255]
static unsigned char clamp_pixel(double val) {
    if (val < 0.0) return 0;
    if (val > 255.0) return 255;
    return (unsigned char)val;
}

Image* alloc_image(int width, int height, int max_val, const char* format) {
    if (width <= 0 || height <= 0) return NULL;

    Image* img = (Image*)malloc(sizeof(Image));// cấp bộ nhớ cho img = sizeof(Image)
    if (!img) return NULL;

    img->width = width;
    img->height = height;// gán các thông tin vào img
    img->max_val = max_val;
    strncpy(img->format, format, 2);
    img->format[2] = '\0';

    // Cap phat mang chua 'height' con tro hang
    img->pixels = (unsigned char**)malloc(height * sizeof(unsigned char*));// cấp bộ nhớ cho khung pixels bên trong img
    if (!img->pixels) {
        free(img);
        return NULL;
    }

    // Vong lap cap phat 'width' byte cho tung hang
    for (int r = 0; r < height; r++) {
        img->pixels[r] = (unsigned char*)malloc(width * sizeof(unsigned char));// cấp bộ nhớ cho từng hàng
        if (!img->pixels[r]) {
            // Neu loi o hang thu r, giai phong toan bo cac hang tu 0 den r-1 truoc khi thoat
            for (int k = 0; k < r; k++) {
                free(img->pixels[k]);
            }
            free(img->pixels);
            free(img);// giải phóng bộ nhớ từ trong ra ngoài nếu ko sẽ bị lỗi ko tồn tại bộ nhớ bé
            return NULL;
        }
    }
    return img;
}

void free_image(Image* img) {
    if (!img) return;
    if (img->pixels) {
        for (int r = 0; r < img->height; r++) {
            free(img->pixels[r]); // Giai phong tung hang
        }
        free(img->pixels);        // Giai phong mang con tro hang
    }
    free(img);                    // Giai phong struct Image
}

void invert_image(Image* img) {
    if (!img || !img->pixels) return;
    for (int r = 0; r < img->height; r++) {
        unsigned char* row = *(img->pixels + r); // con trỏ chỉ vào hàng r và lưu vào row
        for (int c = 0; c < img->width; c++) {
            *(row + c) = (unsigned char)(img->max_val - *(row + c));// điều chỉnh ô pixel[r][c] = 255- giá trị pixel[r][c] cũ
        }
    }
}

void flip_horizontal(Image* img) {
    if (!img || !img->pixels) return;
    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width / 2; c++) {
            int opp = img->width - 1 - c;
            unsigned char temp = img->pixels[r][c];
            img->pixels[r][c] = img->pixels[r][opp];
            img->pixels[r][opp] = temp;
        }
    }
}

void flip_vertical(Image* img) {
    if (!img || !img->pixels) return;
    for (int r = 0; r < img->height / 2; r++) {
        int opp = img->height - 1 - r;
        // Meo con tro: chi can hoan doi con tro hang, khong can doi tung pixel!
        unsigned char* temp_row = img->pixels[r];
        img->pixels[r] = img->pixels[opp];
        img->pixels[opp] = temp_row;
    }
}

Image* rotate_90_cw(const Image* img) {// const là ko làm thay đổi Image* 
    if (!img || !img->pixels) return NULL;
    // Xoay 90 do: chieu rong moi = chieu cao cu, chieu cao moi = chieu rong cu
    Image* rotated = alloc_image(img->height, img->width, img->max_val, img->format);// cấp bộ nhớ cho rotated và đổi height <-> width
    if (!rotated) return NULL;

    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            rotated->pixels[c][img->height - 1 - r] = img->pixels[r][c];// hàng r cột c của img -> hàng c cột height - 1 - r của rotated
        }
    }
    return rotated;
}

Image* rotate_90_ccw(const Image* img) {
    if (!img || !img->pixels) return NULL;
    Image* rotated = alloc_image(img->height, img->width, img->max_val, img->format);
    if (!rotated) return NULL;

    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            rotated->pixels[img->width - 1 - c][r] = img->pixels[r][c];
        }
    }
    return rotated;
}

void adjust_brightness(Image* img, int delta) {
    if (!img || !img->pixels) return;
    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            img->pixels[r][c] = clamp_pixel((double)img->pixels[r][c] + delta);// tăng độ sáng của từng điểm thêm delta
        }// clamp_pixel = giữ giá trị [0,255];double = tránh tràn 
    }
}

void adjust_contrast(Image* img, double factor) {
    if (!img || !img->pixels) return;
    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            double new_val = (img->pixels[r][c] - 128.0) * factor + 128.0;// so sánh độ sáng ô pixels với 128.0 rồi nhân với factor +128.0 để trở về ban đầu
            img->pixels[r][c] = clamp_pixel(new_val);// đưa giá trị về thang[0,255]
        }
    }
}
