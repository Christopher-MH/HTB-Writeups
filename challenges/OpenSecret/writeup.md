# **OpenSecret - HackTheBox Writeup**

| **Detail** | **Info** |
| --- | --- |
| Challenges | OpenSecret |
| Difficulty | Easy |
| Date Solved | 11 August 2026 |
| Link | [HTB-OpenSecret]() |

## Solution Breakdown
Opened the website at ```154.57.164.67:31365```. It shows an IT Help Desk ticket form.

Filled in the form and apparently it did nothing.
![Website](images/1.png)

Inspected the web's element to see what is wrong with the session token.

Found and retrieved **flag** inside ```</script>```.
![Flag](images/2.png)

## Lessons Learned
1. **Never** hardcode credentials or other sensitive information.