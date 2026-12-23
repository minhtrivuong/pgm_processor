#include <stdio.h>
#include <stdlib.h>
#include "image_ops.h"
#include "pgm_io.h"

static void print_menu(void) {
    printf("\n=== BO XU LY ANH PGM ===\n");
    printf("1. Dao mau (Invert)\n");
    printf("2. Lat ngang (Flip Horizontal)\n");
    printf("3. Lat doc (Flip Vertical)\n");
    printf("4. Xoay 90 do thuan chieu kim dong ho (CW)\n");
    printf("5. Xoay 90 do nguoc chieu kim dong ho (CCW)\n");
    printf("6. Chinh do sang (Brightness)\n");
    printf("7. Chinh do tuong phan (Contrast)\n");
    printf("8. Luu anh va thoat\n");
    printf("0. Thoat (khong luu)\n");
    printf("Chon chuc nang: ");
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Cach dung: %s <file_vao.pgm> <file_ra.pgm>\n", argv[0]);
        return 1;
    }

    const char* input_file = argv[1];
    const char* output_file = argv[2];

    Image* img = read_pgm(input_file);
    if (!img) {
        return 1;
    }
    printf("Da doc thanh cong '%s' (%s, %dx%d, max=%d)\n",
           input_file, img->format, img->width, img->height, img->max_val);

    int choice;
    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            printf("Vui long nhap mot so nguyen!\n");
            while (getchar() != '\n'); // Xoa bo dem ban phim
            continue;
        }

        if (choice == 1) {
            invert_image(img);
            printf("-> Da dao mau anh.\n");
        } else if (choice == 2) {
            flip_horizontal(img);
            printf("-> Da lat ngang anh.\n");
        } else if (choice == 3) {
            flip_vertical(img);
            printf("-> Da lat doc anh.\n");
        } else if (choice == 4) {
            Image* new_img = rotate_90_cw(img);
            if (new_img) {
                free_image(img); // Giai phong anh cu de tranh memory leak
                img = new_img;
                printf("-> Da xoay 90 do CW. Kich thuoc moi: %dx%d\n", img->width, img->height);
            }
        } else if (choice == 5) {
            Image* new_img = rotate_90_ccw(img);
            if (new_img) {
                free_image(img);
                img = new_img;
                printf("-> Da xoay 90 do CCW. Kich thuoc moi: %dx%d\n", img->width, img->height);
            }
        } else if (choice == 6) {
            int delta;
            printf("Nhap muc do sang can cong/tru (vi du: 30 hoac -30): ");
            if (scanf("%d", &delta) == 1) {
                adjust_brightness(img, delta);
                printf("-> Da chinh do sang (%+d).\n", delta);
            }
        } else if (choice == 7) {
            double factor;
            printf("Nhap he so tuong phan (vi du: 1.5 hoac 0.5): ");
            if (scanf("%lf", &factor) == 1 && factor >= 0.0) {
                adjust_contrast(img, factor);
                printf("-> Da chinh do tuong phan (x%.2f).\n", factor);
            } else {
                printf("He so khong hop le.\n");
            }
        } else if (choice == 8) {
            if (write_pgm(output_file, img)) {
                printf("-> Da luu anh thanh cong vao '%s'.\n", output_file);
            }
            break;
        } else if (choice == 0) {
            printf("-> Thoat chuong trinh.\n");
            break;
        } else {
            printf("Lua chon khong hop le!\n");
        }
    }

    free_image(img); // Luon giai phong bo nho truoc khi ket thuc
    return 0;
}