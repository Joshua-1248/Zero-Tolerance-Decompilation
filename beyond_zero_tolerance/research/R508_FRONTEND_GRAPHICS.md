# Beyond frontend: R508 verified boundaries

| Routine/data | 3 MiB | June |
|---|---:|---:|
| Sound dispatch | 7ACE4 | 64726 |
| Sound flush | 7AE76 | 648C0 |
| Frontend prefix | DAE | DAE |
| Frontend preparation | 223F0 | 53E28 |
| Initial menu body | 23996 | 55402 |
| Initial menu setup | 23C16 | 55682 |
| Tile upload segment | 23C32 | 556A8 |
| Font source | 14D038 (packed) | 1544DA (raw) |
| Menu artwork | 245D4 (packed) | 56068 (raw) |
| Menu plane B table | 23D14 | 557A8 |
| Two palette sources | 28664, 81C3C | 5CBE8, 6B6A0 |
| Fade call (not executed) | 23CB8 | 55746 |
| Graphics decompressor | 98B98 | not used by these transfers |

Packed format: one-byte dictionary entry count, then triples `(symbol,left,right)`; align stream address to even; big-endian 16-bit number of tokens; recursively expand each token into leaves; preserve four-byte pack across blocks; align source at block end; 0xFF dictionary-count terminator. Flags and children occupy `$FF5F44`, `$FF6044`, `$FF6144`. The original clear loop includes the first byte of the next array. Verified source spans (inclusive): font `$14D038..$14D68E`, main menu `$245D4..$28662`. Font payload SHA256 `913cefe21b8aa90318ce9aba6b4c9106d3b6df6f87f62f101816863a7cd6056a`, main tile payload SHA256 `9d7950721c690e33a04cefe582d4ecf2fb0b2310a0c70afe870ce2e6f54d6620` (both identical to June raw data). Plane map 2240 bytes identical across prototypes, written at VRAM E000 using 40x28 cells, stride 128 bytes, +1 tile attribute bias. Main font destination 9600; artwork starts at 0020. Initial link/frontend isolated font destinations differ (3 MiB 0200, June 0020).

Sound helper opcodes from native MOVEQ and argument loads: class 0 FF05 auxiliary then FF10 first; class 1 optional FF01 channel, FF02 channel first, FF00 channel; class 2/3 FF1A 15 auxiliary, FF00 15. Flush bypasses class 1/2 and otherwise FF12 first. The original class 1 last auxiliary value determines whether a stop helper is called, but the helper consumes the channel argument only. No sound-driver code altered. The actual title/menu loop, timed fade and palette animation, actor initialization, and complete frontend integration remain unimplemented.
