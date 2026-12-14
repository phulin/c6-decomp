# Assign property effects

The [XP2 addresses](functions/property_effects.tsv) use the Linux build in
the handoff. Tests use synthetic game owners and rules. There is no live
engine comparison for this group.

All five effects read `Value`, `RemoveValue` and `Key` in that order, with
empty defaults. The strings are at 0x2e2b4d5, 0x2e0af3c and 0x2e9aaaf.
Initialization hashes the key and succeeds even when an argument is absent.
Apply calls the owner's edit accessor before classifying the value. Remove
erases on an empty replacement and succeeds even if the key was absent.
Otherwise it converts the replacement using the **original** value's type.
For instance, removing integer `-12` with replacement `9.8` stores integer
`9`. A null lexical type returns false without a write. The conversion
calls can throw. These paths draw no random numbers.

City, district, unit and game effects use scalar numeric writes. The player
effect calls the XP2 int and float templates at 0x24233a0 and 0x24233d0.
They pass a width of four and count of one to the array overload. The caller
sets the ownership bit 0x01000000. These values retain the array flag and
their bytes in the player map. A scalar conversion can therefore yield zero.

The Linux host executable supplies the virtual map operations. Its string
overloads at 0x3960590 and 0x3965950 pass a terminated buffer for nonempty
text. The owned array paths at 0x39606b0 and 0x3965a70 reuse sufficient
storage, including its dimensions and tail bytes. Every successful array
write signals, even with identical bytes. Removal at 0x3960cc0 and 0x3965e70
signals a null value after erasing an existing key. The simulator uses owned
C++ buffers with checked lengths. Host allocator failures and external
signal subscribers are outside these checks.

The player manager view shares the player's map with the effect and cleanup
orders. A flat lookup consults defaults for an invalid player. A section
lookup also falls back when the section is absent or is not keyed. An
existing keyed section shadows defaults even when the requested inner key
is missing. Host 0x39673c0 accepts type 10 or 22. The simulator represents
both nested keyed types with ordered maps for lookup.

City and player edits use their existing archive hooks. The district save
stream now reads and writes the same map as the effect. District, game and
unit edits lack native delta archive bookkeeping. Game effects resolve the
game interface directly so property writes also work without archaeology.
