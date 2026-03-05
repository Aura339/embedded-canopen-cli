# embedded-canopen-cli
A lightweight CANopen diagnostic tool implemented in C using the Linux SocketCAN interface.  The project demonstrates low-level CAN communication, SDO upload/download handling,  and decoding of CANopen abort responses. Built with a modular architecture separating  SocketCAN interface logic and CANopen protocol handling.


CANopen SDO Command Line Tool

A lightweight diagnostic and testing tool for CANopen devices implemented in C using the Linux SocketCAN interface.

The tool allows users to send SDO (Service Data Object) read and write commands over a CAN network and decode responses from CANopen nodes. It is designed as a learning and debugging utility for interacting with CANopen devices and understanding object dictionary communication.


Features

1. Send SDO upload (read) requests
2. Send SDO download (write) requests
3. Decode CANopen SDO responses
4. Display SDO abort codes with explanations
5. Uses raw CAN sockets through SocketCAN
6. Modular architecture for easy extension
7. Works with both real CAN hardware and virtual CAN

Virtual CAN Setup (Testing Without Hardware)

You can test the tool using a virtual CAN interface.

Load the virtual CAN driver:
sudo modprobe vcan

Create a virtual CAN interface:
sudo ip link add dev vcan0 type vcan

Enable the interface:
sudo ip link set up vcan0
