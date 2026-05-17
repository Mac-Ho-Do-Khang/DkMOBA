from consts import SESSION_NAME_KEY, SESSION_SEARCH_ID_KEY, PORT_KEY
from flask import Flask, request, jsonify
import subprocess
import re

app = Flask(__name__)

def GetUsedPorts():
    result = subprocess.run(['docker', 'ps', '--format', '{{.Ports}}'], capture_output=True, text=True)
    output = result.stdout
    # `ouput` example:
    #   0.0.0.0:7778->7778/tcp, 0.0.0.0:7778->7778/udp, [::]:7778->7778/tcp, [::]:7778->7778/udp
    #   0.0.0.0:80->80/tcp, [::]:80->80/tcp

    usedPorts = set()

    for line in output.strip().split('\n'):
        matches = re.findall(r'0\.0\.0\.0:(\d+)->', line)
        usedPorts.update(map(int, matches))
    
    return usedPorts

def FindNextAvailablePort(startPort=7777, endPort=8000):
    usedPorts = GetUsedPorts()
    for port in range(startPort, endPort + 1):
        if port not in usedPorts:
            return port
    raise 0

def CreateServerImplementation(sessionName, sessionSearchId):
    port = FindNextAvailablePort()
    print(f"Creating server on port {port} for session '{sessionName}' with search ID '{sessionSearchId}'")

    subprocess.Popen([
        'docker', 'run', '--rm', '-p', f'{port}:{port}/tcp', '-p', f'{port}:{port}/udp', 'server',
        '-server', '-log',
        '-epicapp="ServerClient"',
        f'-SESSION_NAME="{sessionName}"',
        f'-SESSION_SEARCH_ID="{sessionSearchId}"',
        f'-PORT={port}'
    ])

    return port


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
    port = CreateServerImplementation(sessionName, sessionSearchId)

    return jsonify({"status": "Session created successfully!", PORT_KEY: port}), 200

if __name__ == '__main__':
    app.run(host="0.0.0.0", port=80)