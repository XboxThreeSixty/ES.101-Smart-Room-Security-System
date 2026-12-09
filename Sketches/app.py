from flask import Flask, request
import sqlite3

app = Flask(__name__)

@app.route("/event", methods = ["GET"])
def event():
    data = request.get_json(silent=True) or {}
    reedValue = data.get("reed", "Value not provided or couldn't locate")
    motionValue = data.get("motion", "Value not provided or couldn't locate")

    if reedValue:
        print("The Magnetic reed switch detected movement")
    if motionValue:
        print("The motion sensor deteced movement")
    return "hi"

if __name__ == "__main__":
    app.run(host = "0.0.0.0", port = 3000, debug = True)