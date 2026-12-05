# TCP Client-Server Chat in C (Winsock)

A simple one-to-one chat program written in C for Windows using the Winsock API. It has two parts:

- `server.c`: listens on port 5000 and waits for a client to connect.
- `client.c`: connects to the server and starts the chat.

The chat is **turn-based**: the client sends first, then the server replies, and so on.

## Features

- TCP communication using Winsock (`winsock2.h`)
- Server and client run as separate programs
- Console-based, text chat
- Type `Bye` to end the chat (works from either side)

## Requirements

- Windows OS
- GCC (MinGW) or any C compiler with Winsock support

## Files

```
.
├── server.c
├── client.c
└── README.md
```

## How to Compile

Winsock needs the `ws2_32` library to be linked.

```
gcc server.c -o server.exe -lws2_32
gcc client.c -o client.exe -lws2_32
```

## How to Run

1. Open a terminal and start the server first:

   ```
   server.exe
   ```

   You will see:

   ```
   Server is waiting for client...
   ```

2. Open a second terminal and start the client:

   ```
   client.exe
   ```

   You will see:

   ```
   Connected to server!
   ```

3. Start chatting. The client types first, then the server replies.

4. Type `Bye` to close the connection. Both programs will exit.

## Example Session

**Client terminal**

```
Connected to server!
Client: Hello
Server: Hi, how are you?
Client: I am fine
Server: Great!
Client: Bye
```

**Server terminal**

```
Server is waiting for client...
Client connected!
Client: Hello
Server: Hi, how are you?
Client: I am fine
Server: Great!
Client: Bye
```

## How It Works

| Step | Server | Client |
|------|--------|--------|
| 1 | `WSAStartup()` | `WSAStartup()` |
| 2 | `socket()` | `socket()` |
| 3 | `bind()` to port 5000 | |
| 4 | `listen()` | |
| 5 | `accept()` | `connect()` to 127.0.0.1:5000 |
| 6 | `recv()` / `send()` loop | `send()` / `recv()` loop |
| 7 | `closesocket()` | `closesocket()` |
| 8 | `WSACleanup()` | `WSACleanup()` |

## Connecting Across Two Computers

By default the client connects to `127.0.0.1` (the same machine). To chat between two computers on the same network, change this line in `client.c` to the server computer's IP address:

```c
address.sin_addr.s_addr = inet_addr("127.0.0.1");
```

Also make sure port `5000` is allowed through the firewall on the server computer.

## Notes

- Start the **server before the client**.
- Only one client can connect at a time.
- Messages are sent one at a time, so each side must wait for the other to reply.
