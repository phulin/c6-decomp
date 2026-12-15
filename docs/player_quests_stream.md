# Player quests and improvements

Bind `PlayerRecords::quests_stream` to the same `GameCore::Player::Quests`
as upkeep. Supply the current game and the stable `Simulation::Influence::Player`
used by the eligibility queries. The version 1 writer saves the signed
parent ID or -1. The reader consumes the version without branching,
resolves the ID in the current game and calls `GameCore::Player::Quests::Initialize`.
The player's participation flag selects the archive ID. The world quest
manager owns the actual assignments and history independently.

Supply `PlayerRecords::wmd_definitions` to stream the intervening
`GameCore::Player::WMDs` inventory. The player owns this component.
The active context supplies its definition collection during initialization
and serialization. Version 1 contains an index-hash array of signed integers.
The reader edits the initialized vector once, consumes unknown entries
and leaves omitted entries unchanged. It reads no separate array-size field.
The [Context comparison](game_stream.md#verification) reads this record at
5,210,118 and reaches Improvements at 5,210,142 on both passes.

Bind `PlayerRecords::improvements_stream` to the initialized
`GameCore::Map::Improvement::Builder::players` entry for this player. When using the activation
roster, point `ImprovementCapture::improvements` at that entry as well.
The player lifecycle then initializes, resets and uninitializes that
entry. Capture and occupation queries use its live list. Without the
binding, capture retains its host-supplied list.

The version 1 improvement record contains an unsigned count, signed plot
indices in vector order and a separate unsigned `improvement_array_size`.
The latter can differ from the list length. Loading preserves the parent,
archive ID and other builder fields. The list clears before the count is
read. Each row is appended before reading its value. Truncation can
therefore leave partially updated state. Local storage grows as data
arrives and initializes an incomplete row to zero. Both readers reject
short streams locally. Owner mismatches and missing quest players are
configuration errors here. Native behavior on malformed records is
unverified.

## Evidence

The [function records](functions/player_quests_stream.tsv) list direct
checks. The Linux XP2 evidence files `player-quests.json` and
`player-improvements.json` in `/home/phulin/c6-re/evidence/linux` identify
the component version words, serializer calls and archive ranges.
Disassembly of the pinned library confirms the quest lookup and
initialization at 0x2b5cc09 and 0x2b5cc14. The improvement vector
reader at 0x1fefe20 clears before reading the count and appends before
each signed read. The writer sends the count at 0x1feffe3.
Archive synchronization and allocator behavior are outside the model.
The native capture pass saves its original end at 0x2beb972. Locally a
shrinking list is bounded by its current size after builder callbacks.
Effects of native reads past a shortened list are unverified.

Run the offline comparison after building the check.

```sh
python3 tests/player_quests_stream.py /home/phulin/c6-re
```

The comparison matched 86 components (11,156 bytes) per current capture
and two historical components (648 bytes). Each current capture has 43
players and 2,574 plot entries. The two captures have identical ordered
component digests. They use the Quests owner cut and the observed
first-player gap to Improvements. The script verifies the complete
ordered record digests for both sets against the Linux reports.
The player ID and participation flag come from each parent prefix.
The historical first-player cuts use `linux-player38-post-stats.md` and
the benchmark parent binding. That isolated comparison omits the inventory.
Only the test uses archive offsets. The synthetic checks cover failed
streams, participant changes, player dispatch, capture and unchanged
gameplay RNG. No engine execution or whole-save replay is involved.
