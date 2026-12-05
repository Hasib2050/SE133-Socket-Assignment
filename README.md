# TCP Client-Server Chat in C (Winsock)

A simple one-to-one chat program written in C for Windows using the Winsock API. It has two parts:

- `server.c`: listens on port 5000 and waits for a client to connect.
- `client.c`: connects to the server and starts the chat.

The chat is **turn-based**: the client sends first, then the server replies, and so on.

## Features

- TCP communication using Winsock (`winsock2.h`)
- Server and client run as separate programs
- Console-based, text chat
- Type `Bye` (case-sensitive) to end the chat (works from either side)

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

- Start the **server before the client**. If the client is started first, it still prints `Connected to server!` but the connection will not actually work.
- The exit word must be typed exactly as `Bye` (capital B, lowercase `ye`).

## Limitations

- **Turn-based chat:** the client must send first, and each side has to wait for the other to reply before typing again.
- **Case-sensitive exit word:** `bye` or `BYE` will not end the chat; only `Bye` works.
- **Minimal error handling:** the return values of `socket()`, `bind()`, `listen()`, `accept()` and `connect()` are not checked, so problems such as the port already being in use or the server not running are not reported.
- **Single client only:** the server accepts one client and exits when that chat ends.
- **Windows only:** it uses Winsock, so it does not compile on Linux or macOS without changes.
- **Console only:** there is no graphical interface.
- **Fixed settings:** the port (`5000`) and the server IP (`127.0.0.1`) are hard-coded in the source.
- **Message size limit:** each message is limited to 255 characters.
- **No security:** messages are sent as plain text with no encryption or authentication.
- **No chat history:** messages are not saved anywhere.

## Future Improvements

- Allow both sides to send messages at any time using threads or `select()`.
- Support multiple clients at once (group chat) using multithreading.
- Take the server IP and port as command-line arguments instead of hard-coding them.
- Add usernames so messages show who sent them.
- Save chat history to a log file.
- Add file transfer between client and server.
- Encrypt messages (for example with TLS/SSL).
- Make the code cross-platform using POSIX sockets, so it also runs on Linux and macOS.
- Build a graphical interface for a better user experience.
- Add better error handling and automatic reconnection.
