# **README – VLSM (Variable Length Subnet Masking) in C**

## **1. Aim**

To implement **VLSM (Variable Length Subnet Masking)** using C programming.

VLSM allows us to divide one large network into multiple subnets of different sizes according to the number of hosts required by each subnet.

Unlike FLSM, where all subnets have equal sizes, VLSM allocates different subnet sizes to avoid wastage of IP addresses.

## **2. Example Input**

We will use the following example to understand and execute your exact code.

**Given:**

- Network Address: `192.168.1.0/24`
- Number of Subnets: `4`

| Subnet   | Required Hosts |
| -------- | -------------- |
| Subnet 1 | 100            |
| Subnet 2 | 50             |
| Subnet 3 | 25             |
| Subnet 4 | 10             |

**Why this example?**

It demonstrates how VLSM allocates different block sizes based on different host requirements.

## **3. Main Logic of the Program**

### **Step 1: Read and validate the network address**

**Code:**

```
printf("Enter Network (IP/CIDR): ");
scanf("%29s", input);

slash = strchr(input, '/');

if (!slash) {
    printf("Invalid format!\n");
    return 1;
}

*slash = '\0';
long p = strtol(slash + 1, &end, 10);
```

**Explanation:**

- The user enters an IP address with its CIDR prefix.
- `strchr()` searches for the `/` symbol.
- `*slash = '\0'` separates the IP address from the prefix.
- `strtol()` converts the CIDR prefix into an integer.

For example:

```
192.168.1.0/24
```

After separation:

```
IP Address = 192.168.1.0
CIDR       = 24
```

**Validation code:**

```
if (*end || p < 0 || p > 32 ||
    inet_pton(AF_INET, input, &addr) != 1) {
    printf("Invalid network!\n");
    return 1;
}
```

- Checks whether the CIDR is between 0 and 32.
- `inet_pton()` checks whether the IP address is valid.
- If the input is invalid, the program terminates.

### **Step 2: Calculate the parent network range**

**Code:**

```
parentPrefix = (int)p;

uint64_t size = 1ULL << (32 - parentPrefix);

uint64_t start = ntohl(addr.s_addr);

uint64_t base = (start / size) * size;

uint64_t limit = base + size - 1;
```

**Explanation:**

This part calculates the complete address range of the parent network.

- `size` calculates the total number of IP addresses in the parent network.
- `ntohl()` converts the IP address into host byte order.
- `base` calculates the actual network starting address.
- `limit` calculates the last address of the parent network.

For our example:

```
Network = 192.168.1.0/24

Total IP addresses = 2^(32-24)
                   = 256

Base  = 192.168.1.0
Limit = 192.168.1.255
```

Therefore, the available parent network range is:

```
192.168.1.0 – 192.168.1.255
```

### **Step 3: Calculate the required block size**

**Code:**

```
s[i].hosts = ...;

uint64_t required = s[i].hosts + 2;

s[i].block = 1;
s[i].bits = 0;

while (s[i].block < required) {
    s[i].block *= 2;
    s[i].bits++;
}

s[i].prefix = 32 - s[i].bits;
```

**Explanation:**

This is one of the most important parts of VLSM.

For every subnet:

1. Add 2 to the required number of hosts.
2. Find the next power of 2 that can accommodate the required addresses.
3. Calculate the number of host bits.
4. Calculate the CIDR prefix.

We add 2 because every subnet requires:

- 1 Network ID
- 1 Broadcast address

**Example: Subnet 1 requires 100 hosts.**

```
Required hosts = 100

Hosts + 2 = 102

Next power of 2 = 128

128 = 2^7

Host bits = 7

CIDR = 32 - 7
     = /25
```

So, Subnet 1 requires a `/25` network.

### **Step 4: Sort subnets from largest to smallest**

**Code:**

```
for (int i = 0; i < n - 1; i++)
    for (int j = i + 1; j < n; j++)
        if (s[i].hosts < s[j].hosts) {

            struct Subnet temp = s[i];
            s[i] = s[j];
            s[j] = temp;
        }
```

**Explanation:**

- This code sorts the subnets in descending order of host requirements.
- The subnet requiring the maximum number of hosts is allocated first.
- Smaller subnets are allocated afterward.

For our example:

Before sorting:

```
Subnet 1 = 100 hosts
Subnet 2 = 50 hosts
Subnet 3 = 25 hosts
Subnet 4 = 10 hosts
```

After sorting:

```
Subnet 1 = 100 hosts
Subnet 2 = 50 hosts
Subnet 3 = 25 hosts
Subnet 4 = 10 hosts
```

The order remains the same in this example, but the sorting logic also works when inputs are entered in a different order.

**Important:** The original subnet IDs are preserved even after sorting.

### **Step 5: Allocate network addresses**

**Code:**

```
uint64_t current = base;

for (int i = 0; i < n; i++) {

    current = ((current + s[i].block - 1)
              / s[i].block) * s[i].block;

    s[i].network = current;

    s[i].broadcast = current + s[i].block - 1;

    if (s[i].broadcast > limit) {
        printf("ERROR: Not enough network space!\n");
        return 1;
    }

    current = s[i].broadcast + 1;
}
```

**Explanation:**

This is the main address allocation logic.

- `current` initially stores the starting address of the parent network.
- The first line aligns the current address to the next valid block boundary.
- `network` stores the Network ID.
- `broadcast` calculates the last address of that subnet.
- The program checks whether the subnet exceeds the parent network range.
- `current` is updated to the address immediately after the previous subnet's broadcast address.

For example:

```
Subnet 1:
Network ID = 192.168.1.0
Block Size = 128
Broadcast  = 192.168.1.127

Next current address = 192.168.1.128
```

The next subnet starts from the next suitable block boundary.

### **Step 6: Calculate and display subnet details**

**Code:**

```
printf("Required hosts       : %" PRIu64 "\n", s[i].hosts);

printf("Hosts + 2            : %" PRIu64 "\n", s[i].hosts + 2);

printf("Next power of 2      : %" PRIu64 "\n", s[i].block);

printf("Host bits            : %d\n", s[i].bits);

printf("CIDR                 : /%d\n", s[i].prefix);
```

**Explanation:**

This displays the calculations performed for each subnet.

**Subnet mask calculation:**

```
uint32_t mask = s[i].prefix == 0 ? 0 :
                0xFFFFFFFFU << (32 - s[i].prefix);

printIP(mask);
```

This generates the subnet mask from the CIDR prefix.

For example:

```
/25 = 255.255.255.128
/26 = 255.255.255.192
/27 = 255.255.255.224
```

**First Host and Last Host:**

```
printIP(s[i].network + 1);

printIP(s[i].broadcast - 1);
```

- First Host = Network ID + 1
- Last Host = Broadcast Address - 1

**IP printing function:**

```
void printIP(uint64_t ip) {
    struct in_addr a;
    a.s_addr = htonl((uint32_t)ip);
    printf("%s", inet_ntoa(a));
}
```

- `htonl()` converts the address into network byte order.
- `inet_ntoa()` converts the numerical IP address into dotted-decimal format.
- It prints the IP address in a readable format.

## **4. Complete Example Calculation**

Example for practical execution

**Input:**

```
Network = 192.168.1.0/24

Number of subnets = 4

Subnet 1 = 100 hosts
Subnet 2 = 50 hosts
Subnet 3 = 25 hosts
Subnet 4 = 10 hosts
```

### **Manual calculation**

| Subnet | Hosts | Hosts + 2 | Block size | Host bits | CIDR |
| ------ | ----- | --------- | ---------- | --------- | ---- |
| 1      | 100   | 102       | 128        | 7         | /25  |
| 2      | 50    | 52        | 64         | 6         | /26  |
| 3      | 25    | 27        | 32         | 5         | /27  |
| 4      | 10    | 12        | 16         | 4         | /28  |

### **Address allocation**

**Subnet 1 – 100 hosts**

```
Block Size = 128
CIDR       = /25
Subnet Mask = 255.255.255.128

Network ID  = 192.168.1.0
First Host  = 192.168.1.1
Last Host   = 192.168.1.126
Broadcast   = 192.168.1.127
```

Next available address = `192.168.1.128`

**Subnet 2 – 50 hosts**

```
Block Size = 64
CIDR       = /26
Subnet Mask = 255.255.255.192

Network ID  = 192.168.1.128
First Host  = 192.168.1.129
Last Host   = 192.168.1.190
Broadcast   = 192.168.1.191
```

Next available address = `192.168.1.192`

**Subnet 3 – 25 hosts**

```
Block Size = 32
CIDR       = /27
Subnet Mask = 255.255.255.224

Network ID  = 192.168.1.192
First Host  = 192.168.1.193
Last Host   = 192.168.1.222
Broadcast   = 192.168.1.223
```

Next available address = `192.168.1.224`

**Subnet 4 – 10 hosts**

```
Block Size = 16
CIDR       = /28
Subnet Mask = 255.255.255.240

Network ID  = 192.168.1.224
First Host  = 192.168.1.225
Last Host   = 192.168.1.238
Broadcast   = 192.168.1.239
```

## **5. Complete Program Output**

When you execute your exact code and enter the above example, the output will look like this:

```
Enter Network (IP/CIDR): 192.168.1.0/24
Enter number of subnets: 4
Enter hosts for Subnet 1: 100
Enter hosts for Subnet 2: 50
Enter hosts for Subnet 3: 25
Enter hosts for Subnet 4: 10

========== STEP-BY-STEP SOLUTION ==========

--- Subnet 1 ---
Required hosts       : 100
Hosts + 2            : 102
Next power of 2      : 128
Host bits            : 7
CIDR                 : /25
Subnet Mask          : 255.255.255.128
Block Size           : 128
Network ID            : 192.168.1.0
First Host            : 192.168.1.1
Last Host             : 192.168.1.126
Broadcast             : 192.168.1.127


--- Subnet 2 ---
Required hosts       : 50
Hosts + 2            : 52
Next power of 2      : 64
Host bits            : 6
CIDR                 : /26
Subnet Mask          : 255.255.255.192
Block Size           : 64
Network ID            : 192.168.1.128
First Host            : 192.168.1.129
Last Host             : 192.168.1.190
Broadcast             : 192.168.1.191


--- Subnet 3 ---
Required hosts       : 25
Hosts + 2            : 27
Next power of 2      : 32
Host bits            : 5
CIDR                 : /27
Subnet Mask          : 255.255.255.224
Block Size           : 32
Network ID            : 192.168.1.192
First Host            : 192.168.1.193
Last Host             : 192.168.1.222
Broadcast             : 192.168.1.223


--- Subnet 4 ---
Required hosts       : 10
Hosts + 2            : 12
Next power of 2      : 16
Host bits            : 4
CIDR                 : /28
Subnet Mask          : 255.255.255.240
Block Size           : 16
Network ID            : 192.168.1.224
First Host            : 192.168.1.225
Last Host             : 192.168.1.238
Broadcast             : 192.168.1.239


========== FINAL VLSM TABLE ==========

Subnet   Network ID        First Host        Last Host         Broadcast          CIDR
1        192.168.1.0        192.168.1.1       192.168.1.126     192.168.1.127      /25
2        192.168.1.128      192.168.1.129     192.168.1.190     192.168.1.191      /26
3        192.168.1.192      192.168.1.193     192.168.1.222     192.168.1.223      /27
4        192.168.1.224      192.168.1.225     192.168.1.238     192.168.1.239      /28
```

*Note: Spacing may vary slightly depending on the terminal, but the values will be the same.*

## **6. Important Functions Used**

| Function      | Purpose                                                   |
| ------------- | --------------------------------------------------------- |
| `strchr()`    | Finds `/` in the IP/CIDR input.                           |
| `strtol()`    | Converts CIDR string into an integer.                     |
| `inet_pton()` | Converts IPv4 address into binary network representation. |
| `ntohl()`     | Converts network byte order to host byte order.           |
| `htonl()`     | Converts host byte order to network byte order.           |
| `inet_ntoa()` | Converts IP address into dotted-decimal format.           |
| `strchr()`    | Finds a particular character in a string.                 |
| `scanf()`     | Accepts input from the user.                              |
| `printf()`    | Displays the subnet details.                              |

## **7. Important Viva Questions**

**Q1. What is VLSM?**

VLSM stands for Variable Length Subnet Masking. It allows us to create subnets of different sizes according to host requirements.

**Q2. What is the difference between FLSM and VLSM?**

- FLSM: All subnets have the same subnet mask.
- VLSM: Different subnets can have different subnet masks.

**Q3. Why do we add 2 to the required hosts?**

Because every subnet reserves one address for Network ID and one for Broadcast.

**Q4. Why do we find the next power of 2?**

Because subnet block sizes must be powers of 2.

**Q5. Why do we sort subnets in descending order?**

To allocate the largest subnet first and avoid wasting available address space.

**Q6. What is block size?**

Block size is the total number of IP addresses allocated to a subnet, including network and broadcast addresses.

**Q7. How do you calculate the CIDR?**

```
CIDR = 32 - Number of Host Bits
```

**Q8. How do you calculate the number of usable hosts?**

```
Usable Hosts = 2^(Host Bits) - 2
```

**Q9. What is Network ID?**

It identifies a particular subnet and cannot be assigned to an ordinary host.

**Q10. What is Broadcast Address?**

It is the last address of a subnet and is used to send packets to all hosts in that subnet.

**Q11. What happens if the parent network does not have enough space?**

The program displays:

```
ERROR: Not enough network space!
```

**Q12. Why is&#x20;**`uint64_t`**&#x20;used instead of&#x20;**`int`**?**

It provides a larger integer range and safely handles address block calculations, including large IPv4 address spaces.

## **8. Important Logic to Remember for Practical**

If your mam asks you to explain the entire program, remember this sequence:

**1. Read Network Address and CIDR**

**2. Calculate Parent Network Range**

**3. Calculate Block Size and CIDR for Each Subnet**

**4. Sort Subnets – Largest to Smallest**

**5. Allocate Network ID and Broadcast Address**

**6. Display Subnet Mask, Host Range and Final VLSM Table**

**One important thing to remember:** Your program preserves the original subnet numbers even after sorting. Therefore, if you enter host requirements in a different order, the final table displays the original subnet IDs but in descending host requirement order.

This is the complete flow of your VLSM program and the example output you can use for your practical record and execution.