from flask import Flask, request
import sqlite3

app = Flask(__name__)

@app.route("post/<event>", methods = ["POST"])
def post(event):
    if(event == "reed"):
        print("The Magnetic reed switch detected movement")
    else:
        print("The motion sensor deteced movement")

if __name__ == "__main__":
    app.run(debug = True)