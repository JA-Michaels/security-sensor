# security-sensor
Control program targetting a Raspberry Pi 4B for a ultrosonic security sensor. Created for SWENG 452W at Pennsylvania State University.  

## Prerequisites
This project is setup for use with Visual Studio Code in a Podman Debain container.  

`podman` on the host system  
`libgpiod3` and `gdbserver` on the Raspberry Pi  

For passwordless SSH an SSH Agent must be running.  

In `.devcontainer/rpi.env` place:
```
RPI_HOST=<Raspberry Pi IP>
RPI_USER=<Raspberry PI User>
```
