# Player citizen names

The name selector
increments the same signed counters that spies and archaeologists use.
Exact duplicate keys resolve to the first matching row.

`Uninitialize` drops the ID and retains usage.

Version 2 stores a signed version, a count and a second length on the
array of signed 16-bit counters. Version 1 also has an earlier array
that the engine consumes and discards. The outer count sets the vector
size. The inner length controls the amount of input consumed. Excess
values are skipped, and missing values stay zero. Padding after load
never truncates a larger saved collection.

All 32 components matched byte for
byte, covering 1,664 bytes with either zero or 40 saved counters.
