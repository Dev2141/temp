# **README – IPv4 Subnetting Using 3 Borrowed Bits in C**

## **1. Aim**

To write a C program to divide an IPv4 network into **8 equal-sized subnets** by borrowing 3 bits from the host portion of the original network.

The program displays:

- Original network address.
- New subnet mask.
- Number of usable hosts per subnet.
- First IP and last IP of each subnet.
- Usable IP address range of each subnet.

## **2. Concept Used – Subnetting**

Subnetting is the process of dividing one large network into smaller networks called subnets.

In this program:

- 3 bits are borrowed from the host portion.
- Borrowing 3 bits creates \\(2^3 = 8\\) subnets.
- The new prefix is calculated by adding 3 to the original prefix.

**Formula:**

\\[ \text{New Prefix} = \text{Original Prefix} + 3 \\]

\\[ \text{Number of Subnets} = 2^3 = 8 \\]

\\[ \text{Hosts per Subnet} = 2^{(32-\text{New Prefix})}-2 \\]

We subtract 2 because the network address and broadcast address cannot normally be assigned to individual hosts.

## **3. Important Variables**

| Variable           | Purpose                                         |
| ------------------ | ----------------------------------------------- |
| `octet[4]`         | Stores the four parts of the IPv4 address       |
| `prefix`           | Stores the original network prefix              |
| `new_prefix`       | Stores the new prefix after borrowing 3 bits    |
| `ip[32]`           | Stores the IP address in binary                 |
| `old_mask[32]`     | Stores the original subnet mask in binary       |
| `new_mask[32]`     | Stores the new subnet mask in binary            |
| `network[32]`      | Stores the original network address in binary   |
| `sub_bits[3]`      | Stores the 3 borrowed subnet bits               |
| `first[32]`        | Stores the subnet network address               |
| `last[32]`         | Stores the subnet broadcast address             |
| `usable_first[32]` | Stores the first usable IP                      |
| `usable_last[32]`  | Stores the last usable IP                       |
| `total`            | Stores the total number of addresses per subnet |
| `s`                | Represents the subnet number from 0 to 7        |

## **4. Main Logic with Code Explanation**

### **Step 1: Convert decimal numbers into binary**

```
void decimal_to_bits(int num, int bits[], int start) {
    for (int i = 7; i >= 0; i--) {
        bits[start + i] = num % 2;
        num = num / 2;
    }
}
```

**Explanation:**

- Converts one decimal octet into 8 binary bits.
- Uses division by 2 and stores the remainder.
- Each octet is represented using 8 bits.

For example:

```
192 = 11000000
168 = 10101000
1   = 00000001
0   = 00000000
```

### **Step 2: Convert binary bits into decimal**

```
int bits_to_decimal(int bits[], int start) {
    int value = 0;

    for (int i = 0; i < 8; i++) {
        value = value * 2 + bits[start + i];
    }

    return value;
}
```

**Explanation:**

- Converts 8 binary bits back into a decimal number.
- Reads bits from left to right.
- Multiplies the current value by 2 and adds the next bit.

### **Step 3: Convert the complete IP address into binary**

```
void ip_to_bits(int octet[], int bits[]) {
    for (int i = 0; i < 4; i++) {
        decimal_to_bits(octet[i], bits, i * 8);
    }
}
```

**Explanation:**

- Converts all four IP octets into binary.
- Each octet contains 8 bits.
- Therefore, the complete IPv4 address contains 32 bits.

### **Step 4: Perform bitwise AND operation**

```
int and_bit(int x, int y) {
    if (x == 1 && y == 1) {
        return 1;
    }
    return 0;
}
```

**Explanation:**

This function performs a logical AND operation between two bits.

| Bit 1 | Bit 2 | Result |
| ----- | ----- | ------ |
| 0     | 0     | 0      |
| 0     | 1     | 0      |
| 1     | 0     | 0      |
| 1     | 1     | 1      |

It is used to calculate the original network address.

### **Step 5: Generate the subnet mask**

```
void make_mask(int prefix, int mask[]) {
    for (int i = 0; i < 32; i++) {
        if (i < prefix) {
            mask[i] = 1;
        } else {
            mask[i] = 0;
        }
    }
}
```

**Explanation:**

- Creates a 32-bit subnet mask.
- The first `prefix` bits are set to 1.
- The remaining bits are set to 0.

For example, `/27` means:

```
11111111.11111111.11111111.11100000
```

In decimal:

```
255.255.255.224
```

### **Step 6: Calculate the original network address**

```
ip_to_bits(octet, ip);
make_mask(prefix, old_mask);
make_mask(new_prefix, new_mask);

for (int i = 0; i < 32; i++) {
    network[i] = and_bit(ip[i], old_mask[i]);
}
```

**Explanation:**

- Converts the given IP address into binary.
- Creates the original subnet mask.
- Performs AND between the IP address and original mask.
- Stores the result in `network[]`.

The result is the original network address.

### **Step 7: Calculate the new prefix and hosts per subnet**

```
int new_prefix = prefix + 3;

long long total = power_of_2(32 - new_prefix);
```

**Explanation:**

- Adds 3 to the original prefix because 3 bits are borrowed.
- Calculates the total number of addresses using the remaining host bits.

The number of usable hosts is:

```
total - 2
```

### **Step 8: Generate the 8 subnet combinations**

```
for (int s = 0; s < 8; s++) {
    int sub_bits[3];
    int temp = s;

    for (int k = 2; k >= 0; k--) {
        sub_bits[k] = temp % 2;
        temp = temp / 2;
    }
}
```

**Explanation:**

- The loop runs 8 times, from 0 to 7.
- Each number is converted into a 3-bit binary value.
- These 3 bits represent the subnet ID.

| Subnet | Decimal value | 3-bit subnet ID |
| ------ | ------------- | --------------- |
| 1      | 0             | 000             |
| 2      | 1             | 001             |
| 3      | 2             | 010             |
| 4      | 3             | 011             |
| 5      | 4             | 100             |
| 6      | 5             | 101             |
| 7      | 6             | 110             |
| 8      | 7             | 111             |

### **Step 9: Calculate the first and last IP of each subnet**

```
for (int i = 0; i < 32; i++) {
    if (i < prefix) {
        first[i] = network[i];
        last[i] = network[i];
    } else if (i < new_prefix) {
        first[i] = sub_bits[i - prefix];
        last[i] = sub_bits[i - prefix];
    } else {
        first[i] = 0;
        last[i] = 1;
    }
}
```

**Explanation:**

The program divides the 32 bits into three parts:

1. Original network bits remain unchanged.
2. The next 3 bits are filled using the subnet ID.
3. Remaining host bits are set to 0 for the first address and 1 for the last address.

Therefore:

- `first[]` represents the subnet network address.
- `last[]` represents the subnet broadcast address.

### **Step 10: Calculate the usable IP range**

```
usable_first[31] = 1;
usable_last[31] = 0;
```

**Explanation:**

- Changes the last bit of the network address to 1 to get the first usable IP.
- Changes the last bit of the broadcast address to 0 to get the last usable IP.

### **Step 11: Display subnet details**

```
printf("\nSubnet %d\n", s + 1);

printf("  1st IP       : ");
print_ip(first);

printf("\n  Last IP      : ");
print_ip(last);

printf("\n  Usable range : ");
print_ip(usable_first);
printf(" - ");
print_ip(usable_last);

printf("\n  Subnet mask  : ");
print_ip(new_mask);
printf("\n");
```

**Explanation:**

- Displays each subnet's network address.
- Displays its broadcast address.
- Displays the usable host range.
- Displays the new subnet mask.

## **5. Worked Example**

Let's take the following input:

**Given network**

# **192.168.1.0/24**

| Detail                     | Value           |
| -------------------------- | --------------- |
| Original prefix            | /24             |
| Original host bits         | 8               |
| Borrowed bits              | 3               |
| Number of subnets          | 8               |
| New prefix                 | /27             |
| Remaining host bits        | 5               |
| Total addresses per subnet | 32              |
| Usable hosts per subnet    | 30              |
| New subnet mask            | 255.255.255.224 |

### **Step 1: Calculate the new prefix**

\\[ 24+3=27 \\]

New prefix = `/27`

### **Step 2: Calculate the number of subnets**

\\[ 2^3=8 \\]

Therefore, 8 subnets are created.

### **Step 3: Calculate hosts per subnet**

\\[ 2^{32-27}-2 \\]

\\[ =2^5-2=32-2 \\]

\\[ \boxed{30\text{ usable hosts}} \\]

### **Step 4: Calculate the subnet mask**

```
/27 = 11111111.11111111.11111111.11100000

    = 255.255.255.224
```

### **Step 5: Calculate the subnet ranges**

Each subnet contains 32 addresses, so the subnet network addresses increase by 32.

| Subnet | Network address | Broadcast address | Usable IP range               |
| ------ | --------------- | ----------------- | ----------------------------- |
| 1      | 192.168.1.0     | 192.168.1.31      | 192.168.1.1 – 192.168.1.30    |
| 2      | 192.168.1.32    | 192.168.1.63      | 192.168.1.33 – 192.168.1.62   |
| 3      | 192.168.1.64    | 192.168.1.95      | 192.168.1.65 – 192.168.1.94   |
| 4      | 192.168.1.96    | 192.168.1.127     | 192.168.1.97 – 192.168.1.126  |
| 5      | 192.168.1.128   | 192.168.1.159     | 192.168.1.129 – 192.168.1.158 |
| 6      | 192.168.1.160   | 192.168.1.191     | 192.168.1.161 – 192.168.1.190 |
| 7      | 192.168.1.192   | 192.168.1.223     | 192.168.1.193 – 192.168.1.222 |
| 8      | 192.168.1.224   | 192.168.1.255     | 192.168.1.225 – 192.168.1.254 |

## **6. Expected Output (Exactly According to Your Code)**

**Input:**

```
Enter network: 192.168.1.0/24
```

**Output:**

```
Original network: 192.168.1.0
New subnet mask : 255.255.255.224 (/27)
Hosts per subnet: 30

Subnet 1
  1st IP       : 192.168.1.0
  Last IP      : 192.168.1.31
  Usable range : 192.168.1.1 - 192.168.1.30
  Subnet mask  : 255.255.255.224

Subnet 2
  1st IP       : 192.168.1.32
  Last IP      : 192.168.1.63
  Usable range : 192.168.1.33 - 192.168.1.62
  Subnet mask  : 255.255.255.224

Subnet 3
  1st IP       : 192.168.1.64
  Last IP      : 192.168.1.95
  Usable range : 192.168.1.65 - 192.168.1.94
  Subnet mask  : 255.255.255.224

Subnet 4
  1st IP       : 192.168.1.96
  Last IP      : 192.168.1.127
  Usable range : 192.168.1.97 - 192.168.1.126
  Subnet mask  : 255.255.255.224

Subnet 5
  1st IP       : 192.168.1.128
  Last IP      : 192.168.1.159
  Usable range : 192.168.1.129 - 192.168.1.158
  Subnet mask  : 255.255.255.224

Subnet 6
  1st IP       : 192.168.1.160
  Last IP      : 192.168.1.191
  Usable range : 192.168.1.161 - 192.168.1.190
  Subnet mask  : 255.255.255.224

Subnet 7
  1st IP       : 192.168.1.192
  Last IP      : 192.168.1.223
  Usable range : 192.168.1.193 - 192.168.1.222
  Subnet mask  : 255.255.255.224

Subnet 8
  1st IP       : 192.168.1.224
  Last IP      : 192.168.1.255
  Usable range : 192.168.1.225 - 192.168.1.254
  Subnet mask  : 255.255.255.224
```

## **7. Important Functions**

| Function            | Purpose                                             |
| ------------------- | --------------------------------------------------- |
| `decimal_to_bits()` | Converts decimal octet into 8-bit binary            |
| `bits_to_decimal()` | Converts 8-bit binary into decimal                  |
| `ip_to_bits()`      | Converts the complete IP address into 32-bit binary |
| `and_bit()`         | Performs AND operation between two bits             |
| `make_mask()`       | Generates a subnet mask using the prefix            |
| `print_ip()`        | Displays binary IP address in decimal format        |
| `power_of_2()`      | Calculates the power of 2                           |

## **8. Important Viva Questions**

**1. What is subnetting?**

Subnetting is the process of dividing a large network into smaller networks called subnets.

**2. What is the purpose of borrowing bits?**

Borrowing bits from the host portion helps create multiple smaller subnets.

**3. How many subnets are created by borrowing 3 bits?**

\\[ 2^3=8 \\]

Therefore, 8 subnets are created.

**4. What is the formula for the new prefix?**

New prefix = Original prefix + Number of borrowed bits.

**5. What is the formula for hosts per subnet?**

\\[ 2^{\text{Remaining host bits}}-2 \\]

**6. Why do we subtract 2?**

One address is reserved for the network ID and another for the broadcast address.

**7. What is a subnet mask?**

A subnet mask separates the network portion and host portion of an IP address.

**8. What is a broadcast address?**

It is an address used to send packets to all devices in a particular subnet.

**9. What is the use of the AND operation?**

It is used to calculate the network address from the IP address and subnet mask.

**10. What is the difference between network address and usable IP address?**

The network address identifies the subnet and cannot normally be assigned to a host. A usable IP address can be assigned to a device.

**11. What is the use of&#x20;**`sub_bits[]`**?**

It stores the 3 borrowed bits that identify each subnet.

**12. What is the subnet mask of&#x20;**`/27`**?**

`255.255.255.224`

## **9. Quick Practical Revision**

Remember these steps:

1. Read the network address and prefix.
2. Convert the IP address into 32-bit binary.
3. Add 3 to the original prefix.
4. Generate the original and new subnet masks.
5. Perform AND operation to get the original network address.
6. Generate 8 subnet IDs using 3 bits.
7. Calculate the network and broadcast address of each subnet.
8. Calculate the usable IP range.
9. Display all 8 subnets.

**One-line explanation to tell mam:**

"Ma'am, this program performs subnetting by borrowing 3 bits from the host portion of the given network. It creates 8 subnets and displays the network address, broadcast address, usable IP range and subnet mask of each subnet."

## **10. Important Note About Your Code**

Your program is specifically designed to create **8 subnets by borrowing exactly 3 bits**.

It assumes:

- The given prefix is valid.
- The IP address belongs to the given network.
- The prefix is between `/0` and `/29`, so adding 3 does not exceed `/32`.
- The input contains valid IPv4 octets.

It does not validate these conditions, so use valid input during your practical. Also, the labels `1st IP` and `Last IP` in your output refer to the subnet's network address and broadcast address, respectively—not the first and last usable host addresses.