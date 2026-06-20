from pyboardx import LED
import time 

while True:
    led = LED(2)
    led.on()
    time.sleep(1)
    led.off()
    time.sleep(1)
