# Byte Stuffing

This folder contains a C/TCP demonstration of byte stuffing. The sender reads a sequence of bits, divides it into 8-bit bytes, and adds an escape byte before any data byte that matches a reserved pattern. The receiver is intended to remove that extra escape byte and reconstruct the original bit string.

## Files and roles

- `byte_stuffing_sen.c` is the TCP server and sender. It accepts a connection, reads the input from the keyboard, stuffs reserved bytes, and sends the result.
- `byte_r.c` is the TCP client and receiver. It connects to the server, receives the stuffed data, and attempts to remove the stuffing.

Although the sender is named as the sender, it acts as the TCP **server**. The receiver acts as the TCP **client**.

## Reserved byte patterns

The program treats each byte as eight text characters (`0` or `1`). It defines these patterns:

| Name | Bit pattern |
| --- | --- |
| `FLAG` | `01111110` |
| `ESC` | `00011011` |

If a data byte equals one of these patterns, the sender puts `ESC` in front of it:

| Original data byte | Stuffed representation |
| --- | --- |
| `01111110` (`FLAG`) | `00011011 01111110` (`ESC FLAG`) |
| `00011011` (`ESC`) | `00011011 00011011` (`ESC ESC`) |
| Any other byte | The same byte |

The `FLAG` pattern is used here as a reserved **data byte**. The code does not add a separate `FLAG` at the beginning or end of the transmitted data. The receiver therefore relies on the escape-byte convention, not start/end frame flags, to distinguish reserved data.

## Sender walkthrough: `byte_stuffing_sen.c`

### 1. Set up the TCP server

The program creates an IPv4 TCP socket with `socket(AF_INET, SOCK_STREAM, 0)`, configures port `9000`, binds the socket to the local machine, and calls `listen`. `accept` waits for the receiver client to connect. The returned `client_socket` is used for sending data to that connected client.

### 2. Read and measure the input

`scanf("%s", NewData)` reads one uninterrupted string. For example, enter `1010101001111110`, not a string containing spaces.

The `while` loop:

```c
len = 0;
while (NewData[len] != '\0') {
    len++;
}
```

starts `len` at zero and advances it one position at a time until it reaches the string's terminating null character (`'\0'`). When the loop ends, `len` is the number of input characters/bits, not the number of bytes.

The following check rejects input whose length is not divisible by eight:

```c
if (len % 8 != 0)
```

For example, 16 bits can be split into two bytes; 15 bits cannot be split into complete bytes.

### 3. Visit the input one byte at a time

The main sender loop is:

```c
for (i = 0; i < len; i += 8)
```

- `i` is the starting character position of the current byte.
- It starts at `0`, so the first byte uses positions `0` through `7`.
- `i += 8` skips the eight characters just processed and points at the next byte.
- The loop ends when `i` reaches `len`.

For 24 input bits, `i` takes the values `0`, `8`, and `16`; therefore the loop processes three bytes.

### 4. Copy one byte and compare it with the reserved patterns

At the start of each main-loop iteration, the code sets:

```c
int matchFlag = 1, matchEsc = 1;
```

Here, `1` means “still possibly a match” and `0` means “not a match.”

The first inner loop copies the current eight input characters into `byte`:

```c
for (j = 0; j < 8; j++) {
    byte[j] = NewData[i + j];
}
byte[8] = '\0';
```

`j` takes values `0` to `7`, copying one character each time. The null character at index `8` makes `byte` a valid C string. For example, when `i` is `8`, the loop copies `NewData[8]` through `NewData[15]`.

The next inner loop compares every bit position with the corresponding position in `flag` and `esc`:

```c
for (j = 0; j < 8; j++) {
    if (byte[j] != flag[j]) matchFlag = 0;
    if (byte[j] != esc[j]) matchEsc = 0;
}
```

If even one bit differs from `FLAG`, `matchFlag` becomes `0`; the same rule applies to `matchEsc`. A variable that becomes `0` stays `0`, because the loop never sets it back to `1`. After all eight comparisons:

- `matchFlag == 1` means the current byte is exactly `01111110`.
- `matchEsc == 1` means it is exactly `00011011`.
- If both are `0`, the byte is an ordinary data byte.

### 5. Append the correct representation

`s` is the next free position in `stuffed_bytes`. It is initialized to zero before the main loop, and each assignment to `stuffed_bytes[s++]` writes one character and then advances `s` by one.

If the byte matches `FLAG`, the first `for` loop appends all eight bits of `ESC`; the second appends all eight bits of the original `FLAG`:

```c
if (matchFlag) {
    for (j = 0; j < 8; j++)
        stuffed_bytes[s++] = esc[j];
    for (j = 0; j < 8; j++)
        stuffed_bytes[s++] = flag[j];
}
```

The result is 16 characters, or two encoded bytes.

If the byte matches `ESC`, the `else if` branch appends `ESC` twice. The first is the escape prefix and the second represents the original data byte.

If neither pattern matches, the `else` branch copies the original eight characters from `byte`. This means ordinary bytes are not changed.

After all input bytes have been processed, `stuffed_bytes[s] = '\0'` terminates the output string. `strlen(stuffed_bytes)` gives the number of bit characters to pass to `send`.

### Sender loop example

Suppose the input is:

```text
10101010 01111110 00011011
```

The spaces are only for readability. There are 24 bits, so the main loop runs with `i = 0`, `8`, and `16`:

| `i` | Current byte | Comparison result | Characters appended |
| ---: | --- | --- | --- |
| 0 | `10101010` | Ordinary byte | `10101010` |
| 8 | `01111110` | Matches `FLAG` | `00011011 01111110` |
| 16 | `00011011` | Matches `ESC` | `00011011 00011011` |

The complete stuffed string is:

```text
10101010 00011011 01111110 00011011 00011011
```

## Receiver walkthrough: `byte_r.c`

### 1. Connect and receive

The receiver creates a TCP socket, configures port `9000`, and calls `connect`. It then calls `recv` to put data into `serverresponse`.

The program intends to treat the received data as a null-terminated string of `0` and `1` characters. However, the current code does not check the return value of `recv` or add `'\0'` after the received characters. Also, TCP is a byte stream: one `recv` call is not guaranteed to return the entire sent string. See [Current limitations](#current-limitations).

### 2. Count the received bits and derive a byte count

The receiver uses this `while` loop:

```c
totalBits = 0;
while (serverresponse[totalBits] != '\0') {
    totalBits++;
}
byteNum = totalBits / 8;
```

The loop advances `totalBits` until it finds a null character, so it intends to count the received bit characters. Dividing by eight gives the number of encoded bytes. This assumes the received string is complete, terminated, and has a length divisible by eight.

### 3. Examine a byte

The receiver initializes:

```c
byteIndex = 0;
outIndex = 0;
```

- `byteIndex` points to the next encoded byte in `serverresponse`.
- `outIndex` points to the next free position in the reconstructed `original_bytes`.

The receiver's main loop is:

```c
for (i = 0; i < byteNum; i++)
```

On each iteration, an inner `for` loop copies eight characters from `serverresponse[byteIndex]` into `current_byte`. A second loop compares those eight characters with `ESC`, using `equalESC` in the same way the sender uses its match variables: it begins as `1` and becomes `0` if any bit differs.

If `current_byte` is not `ESC`, the receiver copies its eight bits into `original_bytes[outIndex]` through `original_bytes[outIndex + 7]`. The `outIndex++` in each assignment advances the output position, and `byteIndex += 8` advances to the next encoded byte.

### 4. Decode an escape sequence

If `current_byte` equals `ESC`, the receiver first does `byteIndex += 8`, moving past the escape prefix. It then copies the next eight characters into `next_byte` and compares them against both reserved patterns:

- If `next_byte` equals `FLAG`, the receiver appends `FLAG` to `original_bytes`.
- If `next_byte` equals `ESC`, the receiver appends `ESC` to `original_bytes`.
- If it matches neither pattern, the program prints `Invalid Byte Stuffing` and exits.

After a valid escaped byte, `byteIndex += 8` moves past that second encoded byte too. So a normal encoded byte advances `byteIndex` by 8 bits, while an escape sequence advances it by 16 bits.

At the end, `original_bytes[outIndex] = '\0'` is intended to terminate the reconstructed string, which is then printed.

## Important receiver loop issue

The receiver's loop counter `i` counts **encoded bytes to process**, but `byteIndex` also advances by an extra byte whenever it sees `ESC`. The loop still increments `i` only once per iteration:

```c
for (i = 0; i < byteNum; i++)
```

For example, if the sender encodes one `FLAG`, the received data consists of two encoded bytes (`ESC FLAG`), so `byteNum` is 2. The first iteration sees `ESC` and consumes both encoded bytes by advancing `byteIndex` by 16. But the `for` loop only increments `i` by 1. It starts another iteration even though all received bytes have already been consumed; that iteration can read beyond the received data.

This means the receiver's current loop does **not** reliably decode frames containing escaped bytes. A robust implementation should advance through the received data according to `byteIndex` (and check that a complete 8-bit byte remains before every read), rather than separately counting every encoded byte with this `for` loop.

## Current limitations

- **Receive handling:** `recv` may return fewer bytes than requested or fail. Its return value must be checked, and the received data must be explicitly terminated if it is to be processed as a C string.
- **Receiver loop:** As explained above, the `for` loop can read past the data after consuming an escape sequence.
- **Input validation:** The sender checks that the input length is a multiple of eight, but it does not check that every character is `0` or `1`.
- **Fixed-size arrays:** The sender and receiver use fixed-size buffers. The sender's stuffed output may be longer than its input, so large inputs can exceed the available array space.
- **Client address:** The receiver sets its destination address to `INADDR_ANY`. For a same-machine connection, a client should normally connect to the loopback address; for another machine, it should use that server's IP address.
- **No explicit frame boundaries:** This example escapes reserved data bytes, but does not add separate beginning/end markers.

## Build and run

The source uses POSIX socket headers, so build it in Linux, macOS, or WSL:

```sh
gcc byte_stuffing_sen.c -o byte_stuffing_sen
gcc byte_r.c -o byte_r
```

Open two terminals in this folder:

1. In the first terminal, run `./byte_stuffing_sen`.
2. In the second terminal, run `./byte_r`.
3. Enter a continuous string of `0` and `1` characters in the sender terminal. Its length must be a multiple of eight.

The server listens on port `9000`. The receiver's destination address should be configured as described under [Current limitations](#current-limitations) for the machine where the server is running.
