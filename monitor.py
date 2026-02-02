import serial
import requests
import time
import subprocess
import os
from dotenv import load_dotenv

load_dotenv()

ser = serial.Serial('COM7', 9600, timeout=1)
BESZEL_URL = "https://stats.zklau.com/api/collections/systems/records"
SYSTEM_NAME = "M720q-0"
HEADERS = {"Authorization": os.getenv("BESZEL_KEY")}

while True:
    try:
        resp = requests.get(f"{BESZEL_URL}?filter=(name='{SYSTEM_NAME}')&perPage=1&sort=-created", headers=HEADERS)
        data = resp.json()['items'][0]
        info = data['info']
        cpu = info.get('cpu', 'N/A')
        mem = info.get('mp', 'N/A')
        load = info.get('l1', 'N/A')
        uptime = info.get('u', 0) / 3600

        ser.write(f"L1:CPU {cpu:.0f}%|MEM {mem:.0f}%\n".encode())
        ser.write(f"L2:Load {load}|Uptime {uptime:.0f}h\n".encode())
        print(f"Sent: CPU {cpu}%, MEM {mem}%, Load {load}, Uptime {uptime}h")

    except:
        cpu = subprocess.check_output("powershell -c \"(Get-Counter 'Processor(_Total)\\% Processor Time').CounterSamples.CookedValue\"", shell=True).decode()[:4]
        ser.write(f"L1:Win CPU {cpu}\nL2:N/A\n".encode())
    time.sleep(5)
ser.close()
