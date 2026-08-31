# **SpookyPass - HackTheBox Writeup**

| **Detail** | **Info** |
| --- | --- |
| Challenges | SpookyPass |
| Difficulty | Easy |
| Date Solved | 11 August 2026 |
| Link | [HTB-SpookyPass](https://app.hackthebox.com/challenges/SpookyPass) |

## Solution Breakdown
Run the file, received a prompt requiring a password.
```bash
./pass
```

```bash
Welcome to the SPOOKIEST party of the year.
Before we let you in, you'll need to give us the password: spookiest
You're not a real ghost; clear off!
```

Extract printable character sequences using ```strings``` to possibly reveal hidden files/paths.
```bash
strings 
```

```bash
...
PTE1
u3UH
Welcome to the
[1;3mSPOOKIEST
[0m party of the year.
Before we let you in, you'll need to give us the password:
s3cr3t_p455_f0r_gh05t5_4nd_gh0ul5
Welcome inside!
You're not a real ghost; clear off!
;*3$"
GCC: (GNU) 14.2.1 20240805
...
```

Found the password, which is ```s3cr3t_p455_f0r_gh05t5_4nd_gh0ul5```. Input the password in the prompt and retrieved the **flag**.
![Flag](images/1.png)

## Lessons Learned
1. ```strings``` is a Linux command that extracts printable character sequences, usually used to find hidden files, paths, or texts.

## References
- [strings - Linux](https://linux.die.net/man/1/strings)