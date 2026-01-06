from flask import Flask, request, jsonify, send_from_directory
import subprocess
import os

app = Flask(__name__)

# Absolute path to library.exe
BASE_DIR = os.path.dirname(os.path.abspath(__file__))
LIBRARY_EXE = os.path.join(BASE_DIR, "..", "library.exe")

def run_cmd(args):
    result = subprocess.run(
        [LIBRARY_EXE] + args,
        capture_output=True,
        text=True
    )
    return result.stdout.strip()

@app.route("/")
def home():
    return send_from_directory(".", "index.html")

@app.route("/search")
def search():
    title = request.args.get("title", "")
    output = run_cmd(["search", title])
    return jsonify({"result": output})

@app.route("/prefix")
def prefix():
    q = request.args.get("q", "")
    output = run_cmd(["prefix", q])
    return jsonify({"result": output})

@app.route("/borrow")
def borrow():
    title = request.args.get("title", "")
    output = run_cmd(["borrow", title])
    return jsonify({"result": output})

@app.route("/recent")
def recent():
    output = run_cmd(["recent"])
    return jsonify({"result": output})

@app.route("/return")
def return_book():
    title = request.args.get("title", "")
    return jsonify({"result": run_cmd(["return", title])})

@app.route("/all")
def all_books():
    return jsonify({"result": run_cmd(["prefix", ""])})

if __name__ == "__main__":
    app.run(debug=True)
