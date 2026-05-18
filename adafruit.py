from Adafruit_IO import Client
import serial
import time

AIO_USERNAME = "rua24024"
AIO_KEY = "aio_xSme88zdaYVciHuMIt1mBSXDJ7dZ"

arduino = serial.Serial("COM4", 9600, timeout=1)

time.sleep(2)

aio = Client(AIO_USERNAME, AIO_KEY)

while True:

    rotacion = int(aio.receive("rotacion").value)
    brazo = int(aio.receive("brazo").value)
    articulacion = int(aio.receive("articulacion").value)
    garra = int(aio.receive("garra").value)

    arduino.write(b'1')
    arduino.write(bytes([rotacion]))

    arduino.write(b'2')
    arduino.write(bytes([brazo]))

    arduino.write(b'3')
    arduino.write(bytes([articulacion]))

    arduino.write(b'4')
    arduino.write(bytes([garra]))

    time.sleep(0.1)