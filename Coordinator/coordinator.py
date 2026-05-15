from consts import SESSION_NAME_KEY, SESSION_SEARCH_ID_KEY, PORT_KEY
from flask import Flask, request, jsonify
import subprocess
import re

app = Flask(__name__)

nextAvailablePort = 7777

def CreateServerLocalTest(sessionName, sessionSearchId):
    global nextAvailablePort
    subprocess.Popen([
        'D:/UnrealEngine/Engine/Binaries/Win64/UnrealEditor.exe',
        'D:/UE/DkMOBA/DkMOBA.uproject', '-server', '-log',
        '-epicapp="ServerClient"',
        f'-SESSION_NAME="{sessionName}"',
        f'-SESSION_SEARCH_ID="{sessionSearchId}"',
        f'-PORT={nextAvailablePort}'
    ])
    nextAvailablePort += 1
    return nextAvailablePort - 1

@app.route('/Sessions', methods=['POST'])
def CreateServer():
    print(dict(request.headers))

    sessionName = request.get_json().get(SESSION_NAME_KEY)
    sessionSearchId = request.get_json().get(SESSION_SEARCH_ID_KEY)
    port = CreateServerLocalTest(sessionName, sessionSearchId)

    return jsonify({"status": "Session created successfully!", PORT_KEY: port}), 200

if __name__ == '__main__':
    app.run(host="0.0.0.0", port=80)