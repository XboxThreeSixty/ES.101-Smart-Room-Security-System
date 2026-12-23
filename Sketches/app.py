from flask import Flask, request, render_template
import sqlite3
import datetime

app = Flask(__name__)
connect = sqlite3.connect("database.db")

@app.route("/")
def index():
    connect = sqlite3.connect("database.db")
    cursor = connect.cursor()
    cursor.execute("SELECT * FROM events")
    data = cursor.fetchall()
    return render_template("index.html", events=data)

@app.route("/event", methods = ["POST"])
def event():
    data = request.get_json(silent=True) or {}
    reedValue = data.get("reed", "Value not provided or couldn't locate")
    motionValue = data.get("motion", "Value not provided or couldn't locate")
    connect = sqlite3.connect("database.db")
    cursor = connect.cursor()

    if reedValue == 1 or motionValue == 1:
        # using 1 and 0 rather true and false because sqlite has no boolean value, which is stupid.
        print(f"Reed = {reedValue} Motion = {motionValue}")
        cursor.execute("INSERT INTO events (reed, motion, time) VALUES(?, ?, ?)", (reedValue, motionValue, datetime.datetime.now()))
        connect.commit()
    return "hi"

@app.route("/poll", methods = ["GET"])
def poll():
    connect = sqlite3.connect("database.db")
    cursor = connect.cursor()
    cursor.execute("SELECT * FROM events")
    data = cursor.fetchall()
    return data

if __name__ == "__main__":
    app.run(host = "0.0.0.0", port = 3000, debug = True)