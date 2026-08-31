# **Flag Command - HackTheBox Writeup**

| **Detail** | **Info** |
| --- | --- |
| Challenges | Flag Command |
| Difficulty | Easy |
| Date Solved | 11 August 2026 |
| Link | [HTB-Flag Command](https://app.hackthebox.com/challenges/Flag%2520Command) |

## Solution Breakdown
Opened website with address ```154.57.164.69:31328```, which reveals a CLI based short game of adventure.
![Website](images/1.png)

Inspected the website and searched for hidden secrets or clues from Elements, Sources and Network tab.

Found a secret at **Network** tab, which reveals everything the API sends including the secret phrase.
```bash
{
  "allPossibleCommands": {
    "1": [
      "HEAD NORTH",
      "HEAD WEST",
      "HEAD EAST",
      "HEAD SOUTH"
    ],
    "2": [
      "GO DEEPER INTO THE FOREST",
      "FOLLOW A MYSTERIOUS PATH",
      "CLIMB A TREE",
      "TURN BACK"
    ],
    "3": [
      "EXPLORE A CAVE",
      "CROSS A RICKETY BRIDGE",
      "FOLLOW A GLOWING BUTTERFLY",
      "SET UP CAMP"
    ],
    "4": [
      "ENTER A MAGICAL PORTAL",
      "SWIM ACROSS A MYSTERIOUS LAKE",
      "FOLLOW A SINGING SQUIRREL",
      "BUILD A RAFT AND SAIL DOWNSTREAM"
    ],
    "secret": [
      "Blip-blop, in a pickle with a hiccup! Shmiggity-shmack"
    ]
  }
}
```

Entered the secret phrase to the CLI. Retrieved the **flag**.
![Flag](images/2.png)

## Lessons Learned
1. Becareful with data that is sent through API. They might not appear or be shown, but still readable.