from flask import Flask, request
import numpy as np
from sklearn.ensemble import IsolationForest

app = Flask(__name__)

# Simple AI model (trained on fake normal data)
X_train = np.array([
    [30, 10],
    [35, 12],
    [40, 15],
    [32, 11],
])

model = IsolationForest(contamination=0.2)
model.fit(X_train)

@app.route('/data')
def predict():
    temp = float(request.args.get("temp"))
    vib = float(request.args.get("vib"))

    data = np.array([[temp, vib]])
    result = model.predict(data)

    if result[0] == -1:
        return "ALERT"
    else:
        return "OK"

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)
