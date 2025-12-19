import cv2
import numpy as np
import serial
import matplotlib.pyplot as plt
import time

img = cv2.imread('color.jpg')        # BGR
img = cv2.resize(img, (128,128))
img = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)

ser.write(img.tobytes())

data = ser.read(128*128)
out = np.frombuffer(data, dtype=np.uint8).reshape(128,128)

plt.imshow(out, cmap='gray')
plt.title("Q2: Color Otsu Result")
plt.show()
