from flask import Flask, jsonify, render_template, request
from datetime import datetime
from zoneinfo import ZoneInfo


app = Flask(__name__)

rooms ={
    "LSC 256": {
	"room_number": "LSC 256",
	"status": "available",
	"timestamp": "",
	"last_occupied": "",
	"maxTemp": 0,
	"hotPixels": 0
    },
    "LSC 205C":{
	"room_number": "LSC 205C",
	"status": "available",
	"timestamp": "",
	"last_occupied": "",
	"maxTemp": 0,
	"hotPixels": 0
    },
    "LSC 406C":{
	"room_number": "LSC 406C",
	"status": "available",
	"timestamp": "",
	"last_occupied": "",
	"maxTemp": 0,
	"hotPixels": 0
    }
}

def current_timestamp():
    now=datetime.now(ZoneInfo("America/New_York"))
    return now.strftime("%I:%M %p | %m/%d/%Y")

@app.route("/")
def index():
    return render_template("index.html")

@app.route("/api/rooms")
def get_rooms():
    return jsonify(list(rooms.values()))

@app.route("/api/update-room", methods=["POST"])
def update_room():
    incoming= request.get_json()
    if not incoming:
        return jsonify({"error": "no JSON received"}), 400
    room_name= incoming.get("room")

    if room_name not in rooms:
        rooms[room_name]={
            "room_number": room_name,
            "status": "available",
            "timestamp": "",
            "last_occupied": "",
            "maxTemp": 0,
            "hotPixels": 0
	}
    occupied=incoming.get("occupied", False)
    rooms[room_name]["status"]="occupied" if occupied else "available"
    rooms[room_name]["timestamp"]=incoming.get("last_update", current_timestamp())
    rooms[room_name]["last_occupied"]=incoming.get("last_occupied", rooms[room_name]["last_occupied"])
    rooms[room_name]["maxTemp"]=incoming.get("maxTemp", 0)
    rooms[room_name]["hotPixels"]=incoming.get("hotPixels",0)
    print("Updated room:", rooms[room_name])

    return jsonify({"message": "Room updated", "room": rooms[room_name]}), 200

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=True)
