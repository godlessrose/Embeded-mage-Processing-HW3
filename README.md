# Embeded-image-Processing-HW3
#Embedded Digital Image Processing HW2

**Members:**
| Name               | Student ID |
|--------------------|--------------|
| **Eren Karagül**   | 150722007     |
| **Mehmet Akif Takcı** | 150721058   |

---

Q1 – Otsu’s Thresholding on Grayscale Images
Q1-a: Otsu Threshold Calculation on STM32

In this section, Otsu’s thresholding method was implemented on the STM32 microcontroller using the C programming language.
The algorithm computes the optimal threshold by maximizing the between-class variance of pixel intensities in a grayscale image.
All histogram calculations and threshold selection were performed on the microcontroller without the use of external image processing libraries.

Q1-b: Grayscale Image Transfer and Thresholding

A grayscale image was created on the PC and transferred to the STM32 microcontroller via UART communication.
After receiving the image, the microcontroller applied Otsu’s thresholding algorithm to generate a binary image.
The thresholded image was then transmitted back to the PC and visualized using Python.

Q2 – Otsu’s Thresholding on Color Images
Q2-a: Color Image Processing on STM32

In this section, Otsu’s thresholding method was extended to color images.
The color image was transferred to the STM32 in RGB888 format and converted to a grayscale image on the microcontroller using a weighted RGB-to-grayscale conversion.
After conversion, Otsu’s thresholding was applied to obtain a binary output image.

Q2-b: Color Image Transfer and Result Visualization

The processed binary image obtained from the color input was transmitted back to the PC via UART.
Python was used to receive and display the resulting image.
This section demonstrates the capability of the STM32 microcontroller to handle color image preprocessing and thresholding operations in an embedded environment.

Q3 – Morphological Operations on Binary Images
Q3-a: Implementation of Morphological Operations

In this section, fundamental morphological operations—dilation, erosion, opening, and closing—were implemented on the STM32 microcontroller.
These operations were applied to binary images using a fixed 3×3 structuring element.
All processing was performed on the microcontroller without relying on external libraries.

Q3-b: Morphological Processing of the Thresholded Image

The binary image obtained in Q1 was used as the input for the morphological operations.
Each operation (dilation, erosion, opening, and closing) was applied separately, and the resulting images were transmitted back to the PC.
The outputs were visualized using Python to evaluate the effects of each morphological operation on the binary image.
---


Q1 – Otsu Thresholding (Grayscale)
<p align="center"> <img src="q1.png" width="400"> </p>

Q2 – Otsu Thresholding (Color Image)
<p align="center"> <img src="q2.png" width="400"> </p>

Q3 – Morphological Operations
<p align="center"> <img src="q3.png" width="600"> </p>
</div>

