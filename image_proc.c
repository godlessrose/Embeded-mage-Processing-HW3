#include "image_proc.h"

/* ---------------- OTSU ---------------- */

uint8_t otsu_threshold(uint8_t *img, uint32_t size)
{
    uint32_t hist[256] = {0};
    for(uint32_t i = 0; i < size; i++)
        hist[img[i]]++;

    uint32_t sum = 0;
    for(int i = 0; i < 256; i++)
        sum += i * hist[i];

    uint32_t sumB = 0, wB = 0, wF = 0;
    float varMax = 0;
    uint8_t threshold = 0;

    for(int t = 0; t < 256; t++)
    {
        wB += hist[t];
        if(wB == 0) continue;
        wF = size - wB;
        if(wF == 0) break;

        sumB += t * hist[t];
        float mB = (float)sumB / wB;
        float mF = (float)(sum - sumB) / wF;
        float varBetween = (float)wB * wF * (mB - mF) * (mB - mF);

        if(varBetween > varMax)
        {
            varMax = varBetween;
            threshold = t;
        }
    }
    return threshold;
}

void apply_threshold(uint8_t *img, uint8_t *bin, uint32_t size, uint8_t t)
{
    for(uint32_t i = 0; i < size; i++)
        bin[i] = (img[i] > t) ? 255 : 0;
}

/* ---------------- COLOR ---------------- */

void rgb_to_gray(uint8_t *rgb, uint8_t *gray, uint32_t pixels)
{
    for(uint32_t i = 0; i < pixels; i++)
    {
        uint8_t r = rgb[3*i];
        uint8_t g = rgb[3*i + 1];
        uint8_t b = rgb[3*i + 2];
        gray[i] = (uint8_t)(0.299f*r + 0.587f*g + 0.114f*b);
    }
}

/* ---------------- MORPHOLOGY ---------------- */

static inline uint8_t get_pixel(uint8_t *img, int x, int y)
{
    if(x < 0 || y < 0 || x >= IMG_W || y >= IMG_H)
        return 0;
    return img[y * IMG_W + x];
}

void dilation(uint8_t *img, uint8_t *out)
{
    for(int y = 0; y < IMG_H; y++)
        for(int x = 0; x < IMG_W; x++)
        {
            uint8_t max = 0;
            for(int j = -1; j <= 1; j++)
                for(int i = -1; i <= 1; i++)
                    if(get_pixel(img, x+i, y+j))
                        max = 255;
            out[y*IMG_W + x] = max;
        }
}

void erosion(uint8_t *img, uint8_t *out)
{
    for(int y = 0; y < IMG_H; y++)
        for(int x = 0; x < IMG_W; x++)
        {
            uint8_t min = 255;
            for(int j = -1; j <= 1; j++)
                for(int i = -1; i <= 1; i++)
                    if(!get_pixel(img, x+i, y+j))
                        min = 0;
            out[y*IMG_W + x] = min;
        }
}

void opening(uint8_t *img, uint8_t *out)
{
    static uint8_t temp[IMG_SIZE];
    erosion(img, temp);
    dilation(temp, out);
}

void closing(uint8_t *img, uint8_t *out)
{
    static uint8_t temp[IMG_SIZE];
    dilation(img, temp);
    erosion(temp, out);
}
