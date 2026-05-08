from pynput import keyboard
import serial

arduino = serial.Serial('COM7', 9600)

def on_press(key):
    try:
        # Normal keys
        if key.char == 'w':
            arduino.write(b'w')
            print("W pressed")
        elif key.char == 's':
            arduino.write(b's')
            print("S pressed")
            
    except AttributeError:
        # Special keys
        if key == keyboard.Key.enter:
            arduino.write(b'e')
            print("Enter pressed")

with keyboard.Listener(on_press=on_press) as listener:
    listener.join()