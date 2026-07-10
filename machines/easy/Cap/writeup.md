# **Cap - HackTheBox Writeup**

| **Detail** | **Info** |
| --- | --- |
| Machine | Cap |
| OS | Linux (Ubuntu) |
| Difficulty | Easy |
| Date Solved | 30 June 2026 |
| Link | [HTB-Cap](https://www.hackthebox.com/machines/cap) |

## Executive Summary
Cap is a machine that uses Linux as its OS and provides a web-based UI of a security dashboard. The web lists out activity logs of users on the machine as a PCAP file, which can be downloaded. An **Insecure Direct Object Reference (IDOR)** vulnerability can be found on the download feature, which inherently allows attackers to get unauthenticated access to another user's activity logs. The capture contains cleartext credentials for FTP, which can be reused for SSH as well. This enables privilege escalation using a simple python script.

## Tools Used
- **nmap** - Network exploration and port scanning.
- **Wireshark**  - Packet analysis.
- **Python** - Scripting and exploit execution.

## Reconnaissance
Using nmap to do a full port scan with service and OS detection.

```bash
nmap -p- -sV -O 10.129.3.109
```
```
21/tcp open  ftp     vsftpd 3.0.3
22/tcp open  ssh     OpenSSH 8.2p1 Ubuntu 4ubuntu0.2 (Ubuntu Linux; protocol 2.0)
| ssh-hostkey:
|   3072 fa:80:a9:b2:ca:3b:88:69:a4:28:9e:39:0d:27:d5:75 (RSA)
|   256 96:d8:f8:e3:e8:f7:71:36:c5:49:d5:9d:b6:a4:c9:0c (ECDSA)
|_  256 3f:d0:ff:91:eb:3b:f6:e1:9f:2e:8d:de:b3:de:b2:18 (ED25519)
80/tcp open  http    Gunicorn
|_http-title: Security Dashboard
|_http-server-header: gunicorn
Device type: general purpose
Running: Linux 4.X|5.X
OS CPE: cpe:/o:linux:linux_kernel:4 cpe:/o:linux:linux_kernel:5
OS details: Linux 4.15 - 5.19
```

It shows that the attack surface is HTTP on port 80, SSH requires credentials, and FTP is vsftpd 3.0.3.

## Enumeration
Navigating to `http://10.129.3.109` reveals a security monitoring dashboard that logs user activities.

![Monitoring Dashboard Overview](images/1.png)

The dashboard has a feature to download captured logs as PCAP file, which redirects URL to a specific id.

`http://10.129.3.109/data/1`

However after downloading, my capture shows no data. The PCAP is empty.

## Exploitation
Exploitation is possible by manipulating the URL for the packet capture. No further authorization is required, thus enabling me to switch and access another user's capture.

From `http://10.129.3.109/data/1` to `http://10.129.3.109/data/0`.

![Monitoring Dashboard Overview (UserId: 0)](images/2.png)

This vulnerability is called Insecure Direct Object Reference (IDOR), which is a recurring item in the OWASP Top 10. It is a common finding in real-world websites.

Remediation can simply be done by making the server validate whether the authenticated session owns the requested captured ID or not.

Exploring the PCAP, there are packets that show the user logging in to FTP. The credentials are blatantly exposed and unencrypted, which is another vulnerability itself.

![Leaked Credentials in PCAP](images/3.png)

I gained access to the FTP and looked through its directories. I fetch the user flag in **user.txt**.

![User Flag](images/4.png)

Tried the same credentials for SSH and turned out it worked as well.

## Privilege Escalation
From here on, I used a Linux tool `getcap` to scan for Linux capabilities assigned to binaries.

```bash 
getcap -r / 2>/dev/null
``` 

This command recursively scans the filesystem for binaries with Linux capabilities set.

One noticeable permission is found on Python3. It has the **cap_setuid** permission, which means any process run through this binary can change its own user ID.

```
/usr/bin/python3.8 = cap_setuid,cap_net_bind_service+eip
```

Using this code to elevate privilege and gain root access to the system.

```bash
python3 -c 'import os; os.setuid(0); os.system("/bin/bash")'
```

This line imports the `os` module, sets the process UID to 0 (root) via `cap_setuid`, and spawns an interactive bash shell inheriting that root UID.

Since I am logged in as root here, now I can fetch the root flag from **root.txt**.

![Root Flag](images/5.png)

## References
- [IDOR - OWASP](https://owasp.org/www-community/attacks/insecure_direct_object_reference)
- [getcap - Linux Manual](https://man7.org/linux/man-pages/man8/getcap.8.html)
- [capabilities - Linux Manual](https://man7.org/linux/man-pages/man7/capabilities.7.html)