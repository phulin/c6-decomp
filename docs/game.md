# Game state access

[Function records](functions/game.tsv)

The Linux game instance delegates the phase, segment, command permissions and
turn processing queries at `0x2661cb0` through `0x2661d10` to the corresponding
[processor](turn.md). A phase of
−1 has no segment and both command classes are allowed.

The const getter reads it directly. Both mutable accessors call
`FAutoVariable::edit`, which records membership in the owner's changed-variable
set before returning the reference. An unattached variable skips insertion.
Repeated edits have one entry.

The membership bit has no serialized bytes. Rejected
commands leave it alone.

`GetStartYear` at `0x29642b0` uses −4000 for calendar values 0 and
`0x32ea8797`. Other values select the first matching start-era definition
or fall back to −4000. The initializer's separate year query at `0x29f55d0`
honors an explicit override and has its own era lookup.
