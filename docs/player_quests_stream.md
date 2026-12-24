# Player quests and improvements

The version 1 improvement record contains an unsigned count, signed plot
indices in vector order and a separate unsigned `improvement_array_size`.
The latter can differ from the list length. Loading preserves the parent,
archive ID and other builder fields. The list clears before the count is
read. Each row is appended before reading its value. Truncation can
therefore leave partially updated state. Local storage grows as data
arrives and initializes an incomplete row to zero. Both readers reject
short streams locally. Owner mismatches and missing quest players are
configuration errors here.

## Evidence

The Linux XP2 evidence files `player-quests.json` and
`player-improvements.json` in `/home/phulin/c6-re/evidence/linux` identify
the component version words, serializer calls and archive ranges.
Disassembly of the pinned library confirms the quest lookup and
initialization at 0x2b5cc09 and 0x2b5cc14. The improvement vector
reader at 0x1fefe20 clears before reading the count and appends before
each signed read. The writer sends the count at 0x1feffe3.
The native capture pass saves its original end at 0x2beb972. Locally a
shrinking list is bounded by its current size after builder callbacks.

The comparison matched 86 components (11,156 bytes) per current capture
and two historical components (648 bytes). Each current capture has 43
players and 2,574 plot entries. The two captures have identical ordered
component digests. They use the Quests owner cut and the observed
first-player gap to Improvements. The script verifies the complete
ordered record digests for both sets against the Linux reports.
The player ID and participation flag come from each parent prefix.
