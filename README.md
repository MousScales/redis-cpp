Redis in C++

A Redis server written from scratch in C++, built through the CodeCrafters "Build your own Redis" challenge.

The server listens on port 6379, speaks the Redis protocol (RESP), and works with the real redis-cli. Each client gets its own thread, and shared data is protected with a mutex.

What works
bash
$ redis-cli PING
PONG

$ redis-cli SET name moustapha PX 5000
OK
$ redis-cli GET name
"moustapha"

$ redis-cli RPUSH fruits apple banana grape
(integer) 3
$ redis-cli LRANGE fruits 0 1
1) "apple"
2) "banana"

Supported commands so far:

Command	Notes
PING	Replies PONG
ECHO <msg>	Returns the message as a bulk string
SET <key> <value> [EX s | PX ms]	Optional expiry in seconds or milliseconds
GET <key>	Returns the value, or null if missing or expired
RPUSH <key> <value...>	Appends one or more values, returns the new length
LRANGE <key> <start> <stop>	Returns a range of a list (positive indexes)

Commands are case-insensitive.

How it works

Networking. A TCP socket is bound to port 6379. The main thread loops on accept(), and every new client is handed to its own detached std::thread, so several clients can talk to the server at once.

Parsing. Clients send commands as RESP arrays:

*3\r\n$3\r\nSET\r\n$4\r\nname\r\n$9\r\nmoustapha\r\n

The parser reads the element count after *, then walks the buffer one \r\n pair at a time. It skips each $<length> line and pushes the word after it into a std::vector<std::string>. After parsing, items[0] is the command and items[1...] are its arguments.

Storage. Two global hash maps hold the data:

std::unordered_map<std::string, std::string> for string keys (SET / GET)
std::unordered_map<std::string, std::vector<std::string>> for lists (RPUSH / LRANGE)

A single std::mutex guards both maps. Every command that reads or writes them takes a std::lock_guard first.

Expiry. SET ... EX and SET ... PX start a detached timer thread that sleeps for the given duration, locks the map, and erases the key.

Replies. Responses are written back in RESP: simple strings (+OK), integers (:3), bulk strings ($5\r\nhello\r\n), null bulk strings ($-1), and arrays (*2\r\n...).

Running it

The server uses Linux socket headers (sys/socket.h, unistd.h), so it needs Linux, macOS, or WSL on Windows.

bash
./your_program.sh

In a second terminal:

bash
redis-cli PING
Progress
Base
[x] Bind to a port
[x] Respond to PING
[x] Respond to multiple PINGs
[x] Handle concurrent clients
[x] ECHO
[x] SET & GET
[x] Expiry
Lists
[x] Create a list
[x] Append an element
[x] Append multiple elements
[x] List elements (positive indexes)
[ ] List elements (negative indexes)
[ ] Prepend elements
[ ] Query list length
[ ] Remove an element
[ ] Remove multiple elements
[ ] Blocking retrieval
[ ] Blocking retrieval with timeout
Streams
[ ] TYPE
[ ] Create a stream
[ ] Validate entry IDs
[ ] Partially auto-generated IDs
[ ] Fully auto-generated IDs
[ ] Query entries (XRANGE, -, +)
[ ] XREAD on one and multiple streams
[ ] Blocking reads (with timeout, without timeout, using $)
Transactions
[ ] INCR
[ ] MULTI / EXEC / DISCARD
[ ] Queueing and executing commands
[ ] Failures and multiple transactions
Optimistic locking
[ ] WATCH / UNWATCH
[ ] Tracking modifications and missing keys
[ ] Unwatch on EXEC and DISCARD
Replication
[ ] Configurable listening port
[ ] INFO on master and replica
[ ] Replica handshake
[ ] RDB transfer
[ ] Command propagation to one and many replicas
[ ] ACKs and WAIT
RDB persistence
[ ] RDB file config
[ ] Read keys, string values, and expiries from an RDB file
AOF persistence
[ ] AOF options and directory setup
[ ] Append-only file and manifest
[ ] Write and filter commands
[ ] Replay commands on startup
Pub/Sub
[ ] SUBSCRIBE to one and many channels
[ ] Subscribed mode and PING
[ ] PUBLISH and message delivery
[ ] UNSUBSCRIBE
Sorted sets
[ ] ZADD
[ ] ZRANK
[ ] ZRANGE (including negative indexes)
[ ] ZCARD, ZSCORE, ZREM
Bitmaps
[ ] SETBIT / GETBIT
[ ] Strings as bits and bits as strings
[ ] Growing bitmaps
[ ] BITCOUNT
[ ] BITOP AND / OR
Geospatial
[ ] GEOADD with coordinate validation
[ ] Location scores and GEOPOS
[ ] GEODIST
[ ] Radius search
Authentication
[ ] ACL WHOAMI / ACL GETUSER
[ ] nopass and passwords
[ ] AUTH and enforced authentication
Known limitations
Each read() call is treated as one full command. A command split across two TCP packets, or two commands sent in one packet, won't parse correctly yet.
Expiry uses one sleeping thread per key. If a key is overwritten before its timer fires, the old timer still deletes it. A planned fix is storing an expiry timestamp with each value and checking it on read.
One mutex guards all data, so commands from different clients never run in parallel.
Built with
C++17
POSIX sockets
std::thread, std::mutex