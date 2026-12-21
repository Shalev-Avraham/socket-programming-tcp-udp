# Socket Programming: TCP & UDP Client/Server (C++ and Python)

[![CI](https://github.com/Shalev-Avraham/socket-programming-tcp-udp/actions/workflows/ci.yml/badge.svg)](https://github.com/Shalev-Avraham/socket-programming-tcp-udp/actions/workflows/ci.yml)

Client/server pairs over **UDP** and **TCP**, written twice: in **C++ with the POSIX socket API** (built with `g++` on Linux/WSL) and in **Python** with the `socket` module.

## What it shows

| Topic                                                                              | Where                                                                              |
| ---------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------- |
| UDP: connectionless `sendto` / `recvfrom`, echo in upper case                      | [`python/1_udp_s.py`](python/1_udp_s.py), [`python/1_udp_c.py`](python/1_udp_c.py) |
| UDP in C++: `socket(AF_INET, SOCK_DGRAM)`, `sockaddr_in`, `htons`                  | [`cpp/2_udp_s.cpp`](cpp/2_udp_s.cpp), [`cpp/2_udp_c.cpp`](cpp/2_udp_c.cpp)         |
| TCP: `bind` → `listen` → `accept` → `recv`/`send`, server-side timestamped logging | [`python/3_tcp_s.py`](python/3_tcp_s.py), [`python/3_tcp_c.py`](python/3_tcp_c.py) |
| TCP in C++: three-way handshake through `connect`, a separate socket per client    | [`cpp/4_tcp_s.cpp`](cpp/4_tcp_s.cpp), [`cpp/4_tcp_c.cpp`](cpp/4_tcp_c.cpp)         |

Key ideas:

- **UDP vs. TCP**: datagrams with no connection and no delivery guarantee, versus a reliable, ordered byte stream set up by a handshake.
- **Byte order**: ports and addresses go on the wire in network byte order (big-endian), so the code converts them with `htons` and `inet_addr`.
- **Server lifecycle**: the listening socket only accepts connections, and `accept()` returns a new socket for each client.

## Robustness details

- `recv`/`recvfrom` fill a byte buffer, not a C string. The code reads at most `sizeof(buffer) - 1` bytes and adds the `'\0'` itself before printing.
- Every failed system call (`socket`, `bind`, `listen`, `accept`, `connect`) prints `perror` and exits with a non-zero code instead of carrying on with an invalid descriptor.
- Lengths use `ssize_t`/`socklen_t`, the types the POSIX API actually returns and expects.

## CI

On every push, GitHub Actions compiles every C++ file with `-Wall -Wextra -Werror`, then starts each server, runs its client against it on the loopback interface, and checks the echoed reply (C++ and Python, TCP and UDP).

## Run it (Linux / WSL)

```bash
# C++ TCP
g++ cpp/4_tcp_s.cpp -o server_tcp && ./server_tcp      # terminal 1
g++ cpp/4_tcp_c.cpp -o client_tcp && ./client_tcp      # terminal 2

# C++ UDP
g++ cpp/2_udp_s.cpp -o server_udp && ./server_udp
g++ cpp/2_udp_c.cpp -o client_udp && ./client_udp

# Python
python3 python/3_tcp_s.py    # terminal 1
python3 python/3_tcp_c.py    # terminal 2, type 'quit' to exit
```

Screenshots of the runs are in [`Proof/`](Proof).

![TCP client and server running on WSL](Proof/14.png)
