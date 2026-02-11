import asyncio
from bleak import BleakScanner, BleakClient

DEVICE_NAME = "ESP32_CAM_BLE"
CHAR_UUID = "abcd1234-1234-1234-1234-abcdef123456"

image_data = bytearray()

def notification_handler(sender, data):
    global image_data

    if data == b"START":
        print("Image started")
        image_data.clear()

    elif data == b"END":
        print("Image complete! Saving...")
        with open("image.jpg", "wb") as f:
            f.write(image_data)
        print("Saved image.jpg")

    else:
        image_data.extend(data)

async def main():
    print("Scanning for ESP32...")
    devices = await BleakScanner.discover(timeout=5.0)

    target = None
    for d in devices:
        if d.name == DEVICE_NAME:
            target = d
            break

    if target is None:
        print("ESP32 not found.")
        return

    print("Connecting to", target.name)

    async with BleakClient(target.address) as client:
        print("Connected! Waiting for image...")
        await client.start_notify(CHAR_UUID, notification_handler)

        # Wait long enough for transfer
        await asyncio.sleep(20)

asyncio.run(main())
