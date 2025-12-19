#include "main.h"
#include "usart.h"
#include "image_proc.h"

/* -------- BUFFERS -------- */
uint8_t rgb[IMG_SIZE * 3];    // Q2
uint8_t gray[IMG_SIZE];       // Q1/Q2
uint8_t bin[IMG_SIZE];        // Q1/Q2 output

uint8_t dil[IMG_SIZE];        // Q3
uint8_t ero[IMG_SIZE];
uint8_t open_img[IMG_SIZE];
uint8_t close_img[IMG_SIZE];

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_USART3_UART_Init();

    uint8_t mode;
    uint8_t ready = 0xAA;

    /* -------- MODE SEÇ --------
       0x01 → Q1 (Grayscale)
       0x02 → Q2 (Color)
    */
    HAL_UART_Receive(&huart3, &mode, 1, HAL_MAX_DELAY);

    if(mode == 0x01)
    {
        /* -------- Q1 -------- */
        HAL_UART_Receive(&huart3, gray, IMG_SIZE, HAL_MAX_DELAY);
    }
    else if(mode == 0x02)
    {
        /* -------- Q2 -------- */
        HAL_UART_Receive(&huart3, rgb, IMG_SIZE * 3, HAL_MAX_DELAY);
        rgb_to_gray(rgb, gray, IMG_SIZE);
    }

    /* -------- OTSU -------- */
    uint8_t t = otsu_threshold(gray, IMG_SIZE);
    apply_threshold(gray, bin, IMG_SIZE, t);

    /* -------- Q3 MORPHOLOGY -------- */
    dilation(bin, dil);
    erosion(bin, ero);
    opening(bin, open_img);
    closing(bin, close_img);

    /* -------- SEND RESULTS -------- */
    HAL_UART_Transmit(&huart3, &ready, 1, HAL_MAX_DELAY);
    HAL_UART_Transmit(&huart3, bin, IMG_SIZE, HAL_MAX_DELAY);
    HAL_UART_Transmit(&huart3, dil, IMG_SIZE, HAL_MAX_DELAY);
    HAL_UART_Transmit(&huart3, ero, IMG_SIZE, HAL_MAX_DELAY);
    HAL_UART_Transmit(&huart3, open_img, IMG_SIZE, HAL_MAX_DELAY);
    HAL_UART_Transmit(&huart3, close_img, IMG_SIZE, HAL_MAX_DELAY);

    while (1);
}
