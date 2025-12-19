import numpy as np
import serial
import matplotlib.pyplot as plt
import time

W, H = 128, 128
IMG_SIZE = W * H

ser = serial.Serial('COM7', 115200, timeout=3)
time.sleep(2)

# Q1'den gelen binary image
bin_img = np.fromfile('input.png', dtype=np.uint8)
ser.write(bin_img.tobytes())

# READY byte
ready = ser.read(1)
if ready != b'\x55':
    print("STM32 hazır değil")
    exit()

# Sonuçları al
dil  = np.frombuffer(ser.read(IMG_SIZE), dtype=np.uint8).reshape(H,W)
ero  = np.frombuffer(ser.read(IMG_SIZE), dtype=np.uint8).reshape(H,W)
open_img  = np.frombuffer(ser.read(IMG_SIZE), dtype=np.uint8).reshape(H,W)
close_img = np.frombuffer(ser.read(IMG_SIZE), dtype=np.uint8).reshape(H,W)

# Göster
titles = ["Dilation", "Erosion", "Opening", "Closing"]
images = [dil, ero, open_img, close_img]

plt.figure(figsize=(8,8))
for i in range(4):
    plt.subplot(2,2,i+1)
    plt.imshow(images[i], cmap='gray')
    plt.title(titles[i])
    plt.axis('off')

plt.suptitle("Q3 – Morphological Operations (STM32)")
plt.show()

ser.close()
