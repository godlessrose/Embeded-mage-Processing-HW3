import cv2
import numpy as np
import serial
import matplotlib.pyplot as plt
import time

ser = serial.Serial('COM7', 115200, timeout=2)
time.sleep(2)   # Allow STM32 reset

img = cv2.imread('color.png')        # BGR
img = cv2.resize(img, (128,128))
img = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)

ser.write(img.tobytes())

data = ser.read(128*128)
out = np.frombuffer(data, dtype=np.uint8).reshape(128,128)

plt.imshow(out, cmap='gray')
plt.title("Q2: Color Otsu Result")
plt.show()
