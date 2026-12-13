# Game state access

[Functions and tests](functions/game.tsv)

The Linux game instance delegates the phase, segment, command permissions and
turn processing queries at `0x2661cb0` through `0x2661d10` to the corresponding
[processor](turn.md). Supply the live processor to each query. A phase of
−1 has no segment and both command classes are allowed.

The supplied Linux RNG inventory and random wire notes identify one gameplay
stream. The const getter reads it directly. Both mutable accessors call
`FAutoVariable::edit`, which records membership in the owner's changed-variable
set before returning the reference. An unattached variable skips insertion.
Repeated edits have one entry. The simulator uses a membership bit for this
one tracked field. Cross-variable archive ordering is outside this model.

The command driver reads snapshots through the const getter and restores
through the edit path. The membership bit has no serialized bytes. Rejected
commands leave it alone. Direct operations on a bare `Random` still bypass
archive tracking.

`GetStartYear` at `0x29642b0` uses −4000 for calendar values 0 and
`0x32ea8797`. Other values select the first matching start-era definition
or fall back to −4000. The initializer's separate year query at `0x29f55d0`
honors an explicit override and has its own era lookup. Date conversion in
the driver still assumes Standard speed and an Ancient start.

The checks use synthetic state and the pinned Linux XP2 control flow.
