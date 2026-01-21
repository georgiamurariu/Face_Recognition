from flask import Flask, render_template, Response, jsonify
import cv2
import face_recognition
import pickle
import os
import numpy as np

app = Flask(__name__)

known_face_encodings = []
known_face_names = []

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
FACES_DIR = os.path.join(BASE_DIR, "faces")

if os.path.isdir(FACES_DIR):
    for filename in os.listdir(FACES_DIR):
        if filename.endswith('.pkl'):
            with open(os.path.join(FACES_DIR, filename), 'rb') as file:
                face_encoding = pickle.load(file)
                known_face_encodings.append(face_encoding)
                known_face_names.append(os.path.splitext(filename)[0])


video_capture = cv2.VideoCapture(0)
if not video_capture.isOpened():
    raise Exception("Could not open video device")

video_capture.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
video_capture.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)

status = "Waiting for face..."
recognized_count = 0

def generate_frames():
    global status
    global recognized_count
    while True:
        success, frame = video_capture.read()
        if not success:
            print("Failed to capture image")
            break

    
        small_frame = cv2.resize(frame, (0, 0), fx=0.5, fy=0.5)

  
        face_locations = face_recognition.face_locations(small_frame)
        face_encodings = face_recognition.face_encodings(small_frame, face_locations)

        if face_encodings:
            status = "Face detected, recording..."
            print("[PYTHON] FACE DETECTED (not recognized yet)")
        else:
            status = "No face detected, please look at the camera..."
            print("[PYTHON] NO FACE DETECTED")


        current_frame_names = []
        for (top, right, bottom, left), face_encoding in zip(face_locations, face_encodings):

            top *= 2
            right *= 2
            bottom *= 2
            left *= 2

            name = "Unknown"

            if known_face_encodings:
                matches = face_recognition.compare_faces(known_face_encodings, face_encoding)
                face_distances = face_recognition.face_distance(known_face_encodings, face_encoding)
                best_match_index = np.argmin(face_distances)
                if matches[best_match_index]:
                    name = known_face_names[best_match_index]
                    current_frame_names.append(name)
                    print(f"[PYTHON] FACE RECOGNIZED: {name}")

            cv2.rectangle(frame, (left, top), (right, bottom), (0, 0, 255), 2)
            cv2.putText(frame, name, (left, top - 10), cv2.FONT_HERSHEY_SIMPLEX, 0.9, (0, 255, 0), 2)

        if current_frame_names:
   
            unique_names = list(dict.fromkeys(current_frame_names))
            status = "Recognized: " + ", ".join(unique_names)
            recognized_count = len(unique_names)
            print(f"[PYTHON] MULTIPLE RECOGNIZED: {status} (count={recognized_count})")
        else:
            if face_encodings:
                status = "Face detected, recording..."
                recognized_count = 0
            else:
                status = "No face detected, please look at the camera..."
                recognized_count = 0
        ret, buffer = cv2.imencode('.jpg', frame)
        if not ret:
            print("Failed to encode image")
            break
        frame = buffer.tobytes()
        yield (b'--frame\r\n'
b'Content-Type: image/jpeg\r\n\r\n' + frame + b'\r\n')

@app.route('/')
def index():
    return render_template('index.html')

@app.route('/video_feed')
def video_feed():
    return Response(generate_frames(), mimetype='multipart/x-mixed-replace; boundary=frame')

@app.route('/status')
def get_status():
    global status
    global recognized_count
    return jsonify(status=status, count=recognized_count)




if __name__ == "__main__":
    app.run(host="0.0.0.0", port=8080, debug=True)

