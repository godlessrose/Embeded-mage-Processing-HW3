#ifndef IMAGE_PROC_H
#define IMAGE_PROC_H

#include <stdint.h>

#define IMG_W 128
#define IMG_H 128
#define IMG_SIZE (IMG_W * IMG_H)

/* Otsu */
uint8_t otsu_threshold(uint8_t *img, uint32_t size);
void apply_threshold(uint8_t *img, uint8_t *bin, uint32_t size, uint8_t t);

/* Color */
void rgb_to_gray(uint8_t *rgb, uint8_t *gray, uint32_t pixels);

/* Morphology */
void dilation(uint8_t *img, uint8_t *out);
void erosion(uint8_t *img, uint8_t *out);
void opening(uint8_t *img, uint8_t *out);
void closing(uint8_t *img, uint8_t *out);

#endif
