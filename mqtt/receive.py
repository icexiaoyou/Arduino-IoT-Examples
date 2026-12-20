# Copyright (c) 2026 Yu Junzhan
# SPDX-License-Identifier: MIT
"""Read the UNO counter from an authenticated LAN broker."""
import getpass
import sys
import paho.mqtt.client as mqtt


def connected(client, userdata, flags, reason_code, properties):
    if reason_code.is_failure:
        print("Connection refused:", reason_code)
        return
    client.subscribe("lab/uno/seq")


def received(client, userdata, msg):
    if msg.payload.isdigit() and len(msg.payload) <= 10:
        print("UNO sequence:", int(msg.payload), flush=True)


if __name__ == "__main__":
    client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
    client.username_pw_set("lab", getpass.getpass("MQTT password: "))
    client.on_connect = connected
    client.on_message = received
    client.connect(sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1", 1883)
    client.loop_forever()
