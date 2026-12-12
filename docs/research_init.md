# New-game technology and civic graphs

[Function records](functions/research_init.tsv) cover both game components,
their graph operations, the technology player reset and the acquisition
listeners of the boost manager. The existing [research](research.md) and
[civic](civics.md) operations read these same graphs.

## Inputs and order

Pass the gameplay stream to each manager's `InitializeNewGame` in game
component order. The definitions vector is indexed by collection ID. Mark a
null slot with `present = false`. Resolve the XP2 extension, static
prerequisite IDs and matching random cost rows on each definition in their
native collection order. Costs in definitions are whole values. Keep null
prerequisite references as −1 or omit them. Era lists and boost award rows
remain independent inputs. No production database loader is included.

Both builders clear the node and iteration vectors, even with no game
attached. In the first pass each present definition contributes one active
node and its ID. A random cost row is eligible while fewer than seven
technologies or six civics have already received that Q8 cost. A nonempty
candidate list consumes one gameplay draw, including singletons. With no
eligible rows the definition cost still applies, regardless of group size.

The second pass walks distinct signed Q8 costs in ascending order. Member
order stays in definition order. Static links use the first occurrence of
each resolved prerequisite. A random node ignores static links and draws
from the nearest cheaper group. Each candidate starts with weight 100.
Divide candidate count by the current group's size in single precision,
truncate to Q8 and take its ceiling for the draw bound. Skip nonpositive
ratios. Use one plus the draw, capped at candidate count, for the number
of weighted draws. Each selected entry now weighs one for the rest of the
group. A duplicate draw consumes RNG and adds no second edge.

The relevant instructions are at `0x2a2ca85` and `0x2977c55` for the cost
caps, `0x2a2dc60` and `0x2979df0` for ordering, and `0x2a2cf20` and
`0x29780f0` for the single-precision ratios. Fixed-point conversion and
ceiling are at `0x1fceb70` and `0x20de330`. The delegate slot at `0x3b1c648`
resolves to `Game::Instance::GetRandNum`. All bounds narrow to 16 bits.

## Boosts and starting grants

Bind a `research::BoostWorld` to both game managers. Provide the ordered
resolved `BoostRule` rows and a player lookup. For [starting grants](starting_grants.md)
set `world.player` to call `grants.FindBoostPlayer(id)` and assign
`grants.boost_manager` before first accessing a player's state. Initialize
the manager with `&world`. Keep the world and live managers alive throughout
play. Reset saves the parent, unsubscribes and initializes again.

Only the two acquisition cases of the switch at `0x283ee93` are modeled.
Boost values 10 and 39 register on the global technology and civic signals
at `0x283f272` and `0x28400c3`. Both ordinary completions and the earlier-era
passes at `0x2b8c6b0` and `0x2a76c10` deliver these signals. The earlier-era
passes write ownership directly, without completing current research.
Match the triggering ID before resolving the player. Scratch and barbarian
players receive no award. Check the technology first, then the civic, against
live ownership and boost flags. Amounts come from the existing game boost
lists. Keep those consistent with the trigger rows. Unrelated subscribers
remain external and the local acquisition dispatch runs supplied callbacks
before these listeners. There is no general cross-subscriber ordering model,
registration for other boost kinds, telemetry or logging. Requirement set
and external message unsubscriptions are supplied calls. The civic player
reset still covers only fresh state and the separate policy component.

## Archived comparison

`c6-re/evidence/linux/small-research-batch-8258.json` identifies the original
Linux XP2 capture. [The comparison](../tests/research_init.py) checks hashes,
reads the immutable gameplay catalog in row order, and supplies only resolved
definitions to C++. It checks the version 6 culture and version 3 technology
graph streams independently. All 61 civic and 77 technology node IDs, active
flags, Q8 costs, ordered prerequisite lists and both iteration vectors match.

The entry RNG state is **inferred**. Starting from the recorded sync seed
591941, draw 601 gives the later archived gameplay seed 3017048674.
Testing offsets 0 through 600 with culture immediately before technologies
produced both graphs only at offset 30. The regression fixes that entry
state. The following boundaries are C++ results under that assumption.

| Boundary | Gameplay calls | Seed |
|---|---:|---:|
| Before culture | 30 | 899892879 |
| After culture | 50 | 1256531611 |
| After technologies | 75 | 2369312128 |

This checks the initialized graphs. The native trace does not isolate
the intervening RNG consumers. Listener ordering, rejection, previous-era
grants and reset coverage here are instruction-derived unit tests. No
engine was run for this comparison.

```sh
cargo nextest run --locked --run-ignored all -E 'test(/^(research_init|captured_research_init)$/)'
```

In a worktree set `C6_RE_DIR` to the external research root if it is not
a sibling of the checkout.
