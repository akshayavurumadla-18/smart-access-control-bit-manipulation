# smart-access-control-bit-manipulation
Interactive 5-bit smart access control system built in c and html/js for ads 
# Smart Access Control System Using Bit Manipulation

Project Based Learning (PBL) prototype for **Advanced Data Structures (`25CS21001`)** — II Year I Semester, B.Tech CSE (Cyber Security), 2026–2027, **Geethanjali College of Engineering and Technology (Autonomous)**.

## Live Demo
- **Interactive Web Simulator:** https://akshayavurumadla-18.github.io/smart-access-control-bit-manipulation/
- **C Console Source:** [`smart_access_control.c`](./smart_access_control.c)
- **Project Report PDF:** [`bit-manipulation-report.pdf`](./bit-manipulation-report.pdf)

## Team & Guidance
- **V. Akshaya** (`25R11A6264`)
- **K. Vaishnavi** (`25R11A62634`)
- **Under the Guidance of:** Ms. D Subhashini, Sr. Assistant Professor, Cyber Security

## Permission Bit Layout
All five independent permissions are stored inside a single `unsigned int` variable initialized to `0`:

| Permission | Bit Position | Mask (`1U << pos`) | Decimal |
| :--- | :---: | :---: | :---: |
| Read | `0` | `00001` | `1` |
| Write | `1` | `00010` | `2` |
| Execute | `2` | `00100` | `4` |
| Delete | `3` | `01000` | `8` |
| Share | `4` | `10000` | `16` |

## Bitwise Operations & Complexity
| Menu Option | Operation | Bitwise Expression | Time Complexity |
| :---: | :--- | :--- | :---: |
| 1 | Grant | `permissions = permissions \| mask;` | `O(1)` |
| 2 | Revoke | `permissions = permissions & (~mask);` | `O(1)` |
| 3 | Toggle | `permissions = permissions ^ mask;` | `O(1)` |
| 4 | Check | `if (permissions & mask)` | `O(1)` |
| 5 | Display All | Loop `i = 0..4` with `permissions & (1U << i)` | `O(n)` (`n = 5`) |

## Compile and Run the C Program Locally
```bash
gcc -Wall -Wextra smart_access_control.c -o smart_access_control
./smart_access_control
