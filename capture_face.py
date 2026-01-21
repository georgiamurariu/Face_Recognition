import cv2
import face_recognition
import pickle
import os
import time  


BASE_DIR = os.path.dirname(os.path.abspath(__file__))
FACES_DIR = os.path.join(BASE_DIR, "faces")

if not os.path.exists(FACES_DIR):
    os.makedirs(FACES_DIR)


video_capture = cv2.VideoCapture(0)

def capture_face(name):
    print(f"Look at the camera, {name}, and wait...")

    ret, frame = video_capture.read()

    face_locations = face_recognition.face_locations(frame)
    if len(face_locations) == 0:
        print("No face detected. Try again.")
    else:
        face_encoding = face_recognition.face_encodings(frame, face_locations)[0]

        with open(os.path.join(FACES_DIR, f"{name}.pkl"), 'wb') as file:
            pickle.dump(face_encoding, file)
        print(f"Face of {name} saved.")

    time.sleep(10)


names = ["Georgiana","George"]


for name in names:
    capture_face(name)


video_capture.release()
cv2.destroyAllWindows()
