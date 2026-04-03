import cv2
import tensorflow as tf
import numpy as np
from datetime import datetime

# Load model
model = tf.keras.models.load_model("shirt_model.h5")

cap = cv2.VideoCapture(0)

last_capture_time = 0

while True:
    ret, frame = cap.read()
    if not ret:
        print("Camera not working")
        break

    # 🔥 Better crop (focus chest + waist)
    h, w, _ = frame.shape
    crop = frame[int(h*0.25):int(h*0.85), int(w*0.2):int(w*0.8)]
    # Prepare image
    img = cv2.resize(crop, (224, 224))
    img = img / 255.0
    img = np.expand_dims(img, axis=0)

    # Predict
    prediction = model.predict(img, verbose=0)
    print("Prediction:", prediction)

    # 🔥 Strong threshold
    if prediction[0][0] > 0.85:
        label = "INSHIRT"
        color = (0, 255, 0)

    elif prediction[0][1] > 0.85:
        label = "NO_INSHIRT"
        color = (0, 0, 255)

        # Save image every 3 seconds
        if (datetime.now().timestamp() - last_capture_time) > 3:
            filename = f"capture_{datetime.now().strftime('%H%M%S')}.jpg"
            cv2.imwrite(filename, frame)
            print("Captured:", filename)
            last_capture_time = datetime.now().timestamp()

    else:
        label = "UNCERTAIN"
        color = (0, 255, 255)

    # Show label
    cv2.putText(frame, label, (20, 40),
                cv2.FONT_HERSHEY_SIMPLEX, 1, color, 2)

    cv2.imshow("Shirt Detection", frame)

    # Press q to exit
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()