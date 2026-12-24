# Plot fallout and reactor counters

The [function records](functions/fallout.tsv) cover Linux XP2 code reached from
the world turn path described in the Linux turn progression research. Branches,
event arguments and sentinel values come from the pinned library disassembly.

At `0x29a8690` active plots lose one turn in map index order. Each changed
plot sends the signal and report before querying the local observer. The
visibility report includes zero on a hidden plot. Adding turns only emits the
visibility report when fully visible. Direct setters and removals skip that
report. Subscribers receive the saved countdown and work flag.

The unit end pass at `0x2ba79e0` reads the current map and damage override.

Reactor records keep insertion order. Removal, accident stamps and age resets
affect the first matching plot.

## Reactor events

The [event manager](random_events.md) checks the age before each world
turn increments it. A pillaged building blocks selection. A missing city
does not. The candidate weight truncates the product of age and frequency
minus the speed-adjusted minimum. The generation loop retains entries at
the exact age cutoff even when their weight is zero.

Each damage row requests pillage and rolls once for the center before
visiting the map rings in order. An impassable ring plot consumes no draw.
Totals include living players only. The history record receives the site
and totals before damage signals, reports and notifications.
