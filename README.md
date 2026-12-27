# Multi-Room TCP Chat Server and Client

A console chat server and client in C++ using Winsock, made for my multiplayer programming module at Nanyang Polytechnic (Nov – Dec 2026). Many clients can connect at once, chat in rooms, send private messages, and run polls.

## Features

- **Multiple connections.** The server handles each client on its own thread and keeps track of everyone in a session list.
- **Custom packet format.** Every message is wrapped in `< >`, with command values unquoted and message text in quotes.
- **Room chat and whispers.** Messages go to everyone in your room, or privately to one user by ID.
- **Rooms.** You can create or join rooms, optionally locked with a password. The room's creator becomes its master, who can change the password and kick users. When the master leaves, the next member is promoted automatically.
- **Polls.** Anyone can open a yes/no poll in a room. Each user can vote once, and the results are announced when the creator or master ends it.
- **Clean disconnects.** Quitting uses a handshake with the server, and the server also handles clients that crash or close without warning.
- **Welcome messages, user list and help menu.**

## Commands

| Command | What it does |
| --- | --- |
| *any text* | Chat to your room |
| `/w <id> <message>` | Whisper to one user |
| `/l` | List online users |
| `/h` | Show help |
| `/q` | Quit |
| `/j <room> [password]` | Join a room, or create it if it doesn't exist |
| `/p [password]` | Set or clear the room password (master only) |
| `/k <id>` | Kick a user from the room (master only) |
| `/o <question>` | Open a poll |
| `/v y` or `/v n` | Vote in the current poll |
| `/e` | End the poll (creator or master) |

Example session:

```
Welcome to Server! Your ID is 276 2 other users online: 280 252
/j games secret
Join Sent
/o Pizza tonight?
Poll from 276: Pizza tonight?
/e
Poll Ended : Pizza tonight?: 2 yes, 1 no
```

## Running it

1. Open `MPPFinal.sln` in Visual Studio 2022 or later (Windows only, since it uses Winsock).
2. Build the solution. It has two projects, **Server** and **Client**.
3. Start one Server, then as many Clients as you like.

The client connects to `127.0.0.1` on port `7890`. Both are set in `TCPHandler.h` and `TCPHandler.cpp`.

## Code layout

| File | Role |
| --- | --- |
| `Server/TCPHandler` | Listens for connections, runs a thread per client, sends and receives packets |
| `Server/TextHandler` | Parses packets and runs each command |
| `Server/CommandDictionary` | Maps command names to their handlers and help text |
| `Server/RoomManager` | Rooms, passwords, masters and polls |
| `Server/WrapperHandler`, `Server/Logger` | Packet wrapping and server logging |
| `Client/TCPHandler` | Connects to the server and receives packets on a background thread |
| `Client/TextHandler` | Turns typed commands into packets and server replies into readable text |

The full protocol, with every packet and reply, is in [Report.txt](Report.txt).
