# Fortify for one resolved unit

`fortify::Handler` borrows a `movement::Unit` and its existing
`skip_turn::Operations`. The latter owns the signed turn counter shared
with [Skip Turn](skip_turn.md). Supply the unit's resolved GetCombat(false),
GetRangedCombat and GetBombardCombat results in the three movement strength
fields. Formation presence means the formation lookup succeeded.

Only owner, unit ID, unit human status, friendly count and plot limit are
read from the borrowed context. As in Skip Turn the count comes from the
formation overload of GetFriendlyUnitsOfTypeCount at the unit's actual
layered location with the last argument false. The only effect used is
synchronous Send. A subscriber exception interrupts processing after the
preceding writes. Keep borrowed objects and identities stable.

## Evidence

The Linux research in c6-re (`linux-skip-turn.md`,
`linux-unit-operation-manager.md` and
`native-arena-turn96-unit-order-diagnostic.md`) identified related unit
state and manager paths. The Fortify behavior below comes from instructions,
ELF relocations and DWARF in the supplied Linux XP2 library, build 15296837,
SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
Addresses are module RVAs.

| RVAs | Observations |
| --- | --- |
| `0x20dee90`, `0x2c28df0`, `0x2c28db0`, `0x2c28da0` | IsCombat accepts any positive melee, ranged or bombard strength. NoDefensiveBonus tests sea. IsEverFortifyable requires combat, defensive bonuses and domain land or immobile (2 or 3). IsFortifyable jumps to it. |
| `0x2c12cc0` | IsWaiting recognizes Sleep, Hold, Intercept, Heal and Sentry. DWARF supplies the activity names. |
| `0x20f33b0`, `0x2c29020` | GetFortifyTurns reads a signed word. SetFortifyTurns floors at zero. No upper bound here. |
| `0x2d9dec0` | CanStart first requires a formation. Only a human with exactly zero turns compares unsigned friendly count against the limit. Equality passes. Every unit must be fortifyable, outside waiting activities and unembarked. |
| `0x2d9de90`, `0x2d9e0a0`, `0x2d95650`, `0x2d9df90` | Start sends event `0x3d4006f2` with subtype `0xd3a6f7e8` and unit identity only. It leaves StartData unchanged. |
| `0x2d9dfe0`, `0x2c27b50` | Update increments only if HasMoved is false. Addition wraps at 32 bits before the setter. It clears done and returns false even after movement. |
| `0x2d9e020`, `0x2da1840` | CheckComplete below the signed maximum clears done, sets segment_done and returns true. Otherwise it sets turns to the maximum via the setter, sets done, then calls SetActivityType(Sentry) through slot `+0xc8`. It preserves segment_done and returns false. Changed activity reports its signed value after assignment. |
| `0x2da3200`, `0x1fcce90`, `0x2da1d70` | ProcessingData starts zeroed with an invalid location. Continue can skip Update or CheckComplete independently. The handler slots are `+0x28` and `+0x30`. Completion is indicated by done. |

The default FORTIFY_TURN_MAX of two comes from
`Base/assets/gameplay/data/globalparameters.xml`. Pass the current resolved
maximum for other rules. No direct RNG draws or movement expenditures occur
in these handler methods.

## Verification and limits

Build with C6_CHECKS and run `cargo nextest run --locked -E 'test(=fortify)'`.
The checks exercise the predicates and handler calls directly, including
state at reporting, preexisting flags, signed limits and raw Q8 movement.
These are static reconstructions with unit tests only. No engine comparison
ran. Individual calls do not imply a once-per-turn schedule.

The caller supplies manager legality, queue and activation work, dispatch,
placement, scripts and report subscribers. The handler leaves the queue
alone. Other counter writers such as attack, placement, Heal and Alert are
outside this component. Combat still takes a separate resolved snapshot of
the counter. Archive tracking, scheduling and game driver integration remain
open.
