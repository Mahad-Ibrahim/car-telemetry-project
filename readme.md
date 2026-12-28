# Car telemetry system

A gateway that reads a car's data through the OBD-II port and makes it
available on Linux through SocketCAN, so normal CAN tools like `candump` can
read it. An ESP32 handles the car side and sends frames over SPI to a
Raspberry Pi 5, where a daemon passes them on to a CAN interface.

This is our final year project at MAJU.

## Status

Early development. There is no hardware support yet. The ESP32 is simulated by
a small program that sends CAN frames over a Unix socket.

| File | Purpose |
| --- | --- |
| `fake_esp.c` | Pretends to be the ESP32 and sends one CAN frame every second |
| `cantest.c` | Connects to it and prints the frames. The daemon will be based on this |

## Building

You need Linux, gcc and make. The build uses the address and undefined
behaviour sanitizers, which Fedora packages separately:

```sh
sudo dnf install gcc make libasan libubsan
```

Then:

```sh
make
```

`make esp` and `make can` build only `fake_esp` or `cantest`. `make clean`
removes both.

## Running

Start the fake ESP32 first:

```sh
./fake_esp
```

Then run the client in another terminal:

```sh
./cantest
```

It should print a line like this every second:

```
123 [4] DE AD BE EF
```

## AI Disclaimer

AI generated code has been labeled as "LLM Generated", enclosed by a "-----".

## Team

- Mahad Ibrahim
- Muhammad Owais Tahir
- Syed Abdul Basit

Supervisor: Dr. Farooq Alam
