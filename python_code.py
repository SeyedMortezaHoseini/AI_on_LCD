from flask import Flask, request
import serial, time
app = Flask(__name__)
arduino = serial.Serial('COM59', 9600)
time.sleep(1)
@app.route('/msg', methods=['GET'])
def send_msg():
    text = request.args.get('text', '')
    print("Received message:", text)
    text_to_send = text + "\n"
    arduino.write(text_to_send.encode())
    return "Message sent to Arduino"
if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5678)
