import time
import paho.mqtt.client as paho
import json
import pymysql
import time
import datetime
import os

# Configure these values with environment variables before running.
broker = os.getenv("MQTT_BROKER_HOST", "localhost")
db_host = os.getenv("DB_HOST", "localhost")
db_port = int(os.getenv("DB_PORT", "3306"))
db_user = os.getenv("DB_USER", "visiflo_app")
db_password = os.getenv("DB_PASSWORD")
db_name = os.getenv("DB_NAME", "visiflo")

if not db_password:
    raise RuntimeError("Set the DB_PASSWORD environment variable before starting.")

recvData = ""

conn = pymysql.connect(
    host=db_host,
    port=db_port,
    user=db_user,
    password=db_password,
    db=db_name
)
curs=conn.cursor()

def on_message(client, userdata, message):
    time.sleep(1)
    recvData = str(message.payload.decode("utf-8"))
    print("received message =", recvData)
    jsonData = json.loads(recvData)
    Seq=str(jsonData["Seq"])
    Node=str(jsonData["Node"])
    MAC=str(jsonData["MAC"])
    RSSI=str(jsonData["RSSI"])
    Last=str(jsonData["Last"])
    Date = str(datetime.date.today())
    
    sql ="INSERT INTO esp(Seq,Node,MAC,RSSI,Last,date_scan) VALUES(%s,%s,%s,%s,%s,%s)"
    val=(Seq,Node,MAC,RSSI,Last,Date)
    curs.execute(sql,val)
    conn.commit()

mqtt_username = os.getenv("MQTT_USERNAME")
mqtt_password = os.getenv("MQTT_PASSWORD")

client = paho.Client()
if mqtt_username:
    client.username_pw_set(mqtt_username, mqtt_password or "")
client.on_message=on_message

print("connecting to broker",broker)
client.connect(broker,1883)
while True:
    client.loop_start()
    client.subscribe("Sniffer")
    time.sleep(5)
    client.loop_stop() #stop loop
    time.sleep(10)
    

