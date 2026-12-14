# Technology research

`Simulation::Research` takes an initialized technology graph, resolved definition indexes and an independent `GameCore::Player::Techs` value for each player. Pass `ScienceInputs` to `DoResearch` for the player calculation. The integer overload takes an already resolved signed Q8 yield including the science rate change. One science equals 256 raw units. The queue setters are low-level operations. Use `CanResearch` to check a current choice separately. No policy selects a technology here.

## Linux XP2 evidence

These are module-relative addresses in `libGameCore_XP2.so` from Steam build 15296837, SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. I checked the instructions and calls at these entries.

| Operation | RVAs | Behavior covered |
| --- | --- | --- |
| Definition count, game availability and node lookup | `0x2a2d150`, `0x2a2d160`, `0x2a2d180` | Prefer a matching positional node, then search in node order. The active flag gates ownership and progress queries. |
| Game cost, maximum era and player cost | `0x2a2d210`, `0x26ade70`, `0x2b8acb0` | Take the whole node cost, falling back to the definition for −1. For adjusted cost apply the era percentage by chronology, then game speed. Clamp nonpositive Q8 to one science before extracting whole units. A missing node returns −1. |
| Player array initialization, ownership, progress and boost flags | `0x2b8a280`, `0x2b8ac60`, `0x2b8b080`, `0x2b8c170` | Arrays start at the definition count. Invalid or inactive query targets read as zero or false. |
| Visibility and eligibility | `0x2a2d3e0`, `0x2b8c080`, `0x2b8bfb0` | A hidden technology with prerequisites is revealed by acquisition, a boost or any acquired prerequisite. Research requires all prerequisites. Inactive nodes retain prerequisites. Missing nodes give an empty range. |
| Current technology, membership and queue setters | `0x2b8aa50`, `0x2b8b890`, `0x2b8ba90`, `0x2b8bcf0`, `0x2b8e360`, `0x2b8e530` | Membership tests the front. A single front insertion removes the first old occurrence. A queue insertion removes all overlaps from the lower-priority side, keeping duplicates within the higher-priority side. |
| Research turn, direct change and current change | `0x2b8a950`, `0x2b8aa80`, `0x2b8ac20` | A turn consumes overflow once, banking the total with no selection. Direct changes to unavailable targets add to overflow. A valid change replaces prior overflow only on strict excess. |
| Absolute progress and acquisition | `0x2b8acd0`, `0x2b8b0f0` | At cost or higher, acquire, count repeats, clear progress, then prune the acquired queue prefix only if the completed technology was first. Absolute writes create no overflow. |
| Turns left | `0x21895d0`, `0x2b8b8d0`, `0x2b8b8f0`, `0x2d57990` | An empty queue returns −1. A specific target reads science yield before testing its ID. Include only positive overflow. The final remainder test compares single-precision values. |
| Remaining research, percent and count | `0x2b8b010`, `0x2b8dc20`, `0x2b8d8e0`, `0x2b8d970` | Remaining choices exclude absent definitions and include acquired repeatables. Percentage uses the game iteration vector and definition count. Raw acquisition count can include repeats. |
| Trigger, value and reversal | `0x2b8c1c0`, `0x2842cd0`, `0x2b8cd10` | Set the flag before finding the first matching boost. Convert the whole award to a Q8 ratio, multiply by 100, add the modifier, scale cost again, truncate to whole science and cap at the remaining Q8 cost. Reversal clears the flag and sets progress to zero. |
| Era grants, tribal village selection and boost presence | `0x2b8cd70`, `0x2b8d010`, `0x2b8d220`, `0x2842870` | A village finds the earliest eligible chronology via the game iteration vector. Candidates come from ordered era technology references and must be active, unowned, unboosted and have a boost. |
| Random removal, draw and erase | `0x2b8e870`, `0x1fe5240`, `0x2b92830` | Each selection takes one gameplay draw with the current 16-bit pool size, including size one. Erasure preserves order. |
| Research catch-up listener | `0x2b8da30` | After a major researches a technology, a nonmajor, nonbarbarian recipient who lacks it gets progress set to cost minus one whole science if at least half of alive majors know it, rounded up with minimum one. |

The Q8 assignment and conversion entries are `0x1fcdc10`, `0x1fccdb0` and `0x1fe2170`. Addition and subtraction at `0x1fceae0` and `0x1fe4aa0` retain 32 bits. Multiplication, division and percentage scaling at `0x1fceb20`, `0x1fe55e0` and `0x1fe7310` use wide intermediates. The rules database in the recorded scenarios has SHA-256 `c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e`. Its global parameters give +20% for later and −20% for earlier eras.

## Recorded observations

The tests encode selected expected values independently of the local files. No engine ran for these checks. I inspected the version 6 technology records in the archived player streams using the field order of the writer at `0x2b89f90`. Each record contained 77 acquisition, boost and progress entries.

- `c6-re/evidence/linux/small-research-batch-8258.json` identifies the original capture. In its `action` directory the player 0 record at offset `0x670d` had Pottery first, cost 25 and science rate change 2560 Q8. The `before` to `progress-after` case advances 0 to 2560. The separate `completion-before` to `after` case starts at 5120 and ends acquired with zero progress, 1280 overflow and an empty queue. Player 62 at offset `0x6600` reaches 6144 Q8 in that second case. The four gameplay random records match byte for byte. The tests set the observed rate with zero additional sources and call the catch-up listener separately.
- `c6-re/artifacts/linux-village-research-boost/native-2/action` shows Astrology boosted at 4864 Q8 by `alpine-hill-before`. Between `village-entry-before` and `village-entry-completed`, Bronze Working gains its boost and 7936 Q8. Both definitions specify 40%, with costs 50 and 80. The tests check the two awards and unchanged Pottery selection.
- Village entry advances gameplay RNG from seed 4273876133 at call 612 to 3100894344 at call 615. The test **conditionally** isolates the third draw using seed 18982955 after two advances and Ancient technologies in definition order. It matches the observed award and final RNG. The endpoints alone do not establish which draw selected the technology or prove the reference order. The other two draws and the full reward procedure remain outside this test.

## Limits

The remaining checks use instruction-derived synthetic cases. The model expects resolved technology boost references, valid era links and era order. [New-game construction](research_init.md) builds the graph from resolved rows. The [graph stream](research_init.md) resolves saved technology hashes. The [player stream](research_stream.md) restores that player’s queue, ownership, boosts and progress. Full command validation remains external. An invalid boost reversal index, inconsistent player array sizes on progress writes and unsupported speed percentages are local input errors.

The acquisition path delegates signal recipients, diplomacy checks and unit and district updates to the caller. The catch-up method is an independently callable listener. Its caller supplies the source and recipient categories and the current alive-major list. The turn manager binds science inputs and `ResearchEffects` via `PlayerUpkeep`. The optional boost manager registers research and civic acquisition listeners. Other subscribers remain external. A grant leaves the science rate unchanged. The random grant methods take the gameplay stream explicitly.

## Queue reports and grant sources

Both setters notify the player's observer synchronously after mutation. A changed selection sends `0x48062f97` with its ID, followed by the queue event `0x4378a305`. A clear publishes −1. Tail changes alone send the queue event. Equal batches are silent, while unequal batches send the queue event even if all incoming choices overlap. At `0x2b8beb9` append compares the old and new front. [Civic append](civics.md) always sends the progress event for unequal batches.

The first village scan checks the reference count. The second requires a live boost, so an all-null early collection can leave the pool empty. Use `boost_refs` for explicit nullable collections or omit it to derive them from matching rows. Erasure moves full weighted records in order. Random removal ignores weights. Callers stop on exhaustion. Empty direct draws are rejected locally. At `0x2842cd0` an absent reference contributes zero initial cost and a civic reference overrides any technology cost. Link the civic graph through `GameCore::Game::Techs::culture` when providing mixed rows.

Random era grants use source 3, all-era grants use 2 and [village effects](village.md) supply their own source. At `0x2b8d680` the signed free-boost counter changes before testing for immediate grants. A positive change with an assigned player era grants that many random boosts in the same era. The modifier read and wrapping change are `0x2b8e860` and `0x2422400`. These checks and the queue event checks use instruction-derived inputs.

## Science and reports

The research call sites described in `c6-re/docs/linux-research.md` and
the pinned XP2 instructions at `0x2b8b390` and `0x2b8aa00` show a zero
result during anarchy. Otherwise sum the cities, beliefs, given tokens,
tributaries, whole delegation and embassy yields, and science rate change.
Apply the sum of tributary, Great People and alliance percentage modifiers
once. `TrackedValue::Value` at `0x1fe7290` applies the upper limit before
the lower one. `GameAttribute::Value` at `0x1fe53a0` adds the signed Q8
percentage term after truncation toward zero. Tracking labels are omitted.

The observer is bound to the player and runs synchronously. At `0x2b8b830`
a changed rate sends `0xdca96e74` after storing it. This also occurs when
`0x2b8aa80` banks a delta on an unavailable target. A below-cost progress
write at `0x2b8acd0` sends `0x48062f97`. On completion, reset progress,
send `0xf621c5ac` and notification `0x715a6581` with the technology index,
then read the current selection again before pruning. At the end of
`DoResearch`, `0x2b8abe0` sends the choose-tech request unconditionally,
including when nothing is selected. The notification manager determines
whether to keep it. No notification is automatically added to a player
without an observer. The observer tests use synthetic state.

## Acquisition and team boosts

At `0x2b8b0f0`, setting ownership to true dispatches the player signal and
the AI gain-tech event, recomputes unit costs, updates units, recomputes
district costs and checks early research agreements. The alive-major pass
then triggers source 6 boosts on other members of the same team that lack
a boost. The global acquired signal follows all of those synchronous calls.
Clearing ownership skips the entire sequence. Bind each participant's
`ResearchEffects` to its player and keep the roster stable for that pass.

At `0x2b8c1c0`, mark the boost and save Q8 progress before resolving the
definition. The trigger report and notification include the pre-trigger
whole progress and source. The game signal precedes the cost calculation.
Use the saved progress to cap the award even if a callback changed the
player's progress. The early agreement check also runs when there was no
matching definition. The default source argument in isolated calculations
is zero. Grant callers can pass the same player-bound `ResearchEffects`.
These transitions were checked with direct tests and
Linux instructions, using the acquisition sequence in
`c6-re/docs/linux-research.md` as a starting point.

## Research and civic modifiers

[Research effects](../include/GameEffects/Effects/Research.hpp) borrow both player
components, both initialized graphs, the player's research observers and
the gameplay stream. Supply the current player era and culture turn inputs
when needed. The host resolves player interfaces on each invocation.
`BindOwner` and `BindSubject` adapt an initialized effect to
`GameEffects::Modifiers::DynamicModifier`. The host still selects the effect, resolves
arguments and supplies the collection. Keep the components and observers
alive through synchronous callbacks.

The [function records](functions/research_effects.tsv) give the Linux XP2
entry addresses and direct tests. The amount is signed Q8 with default
zero. The argument processor's whole conversion shifts right eight bits.
Technology and era definition lookups default to −1. Both boolean options
default to false. I checked the argument names in the pinned module and
the values used in the archived
`c6-re/artifacts/linux-village-research-boost/native-3/rules/gameplay.sqlite`
catalog. That catalog includes an amount of ten for both boost
adjustments and one for both wonder counters. I found no
`GrantTechIfBoosted` argument on the Great Person technology boost rows.

* The two boost adjustments retain the initialization context. Applying
  and removing query that owner even if a different subject was selected.
  A missing interface still returns true. Attach, detach and the two
  update hooks are empty. The wonder effects instead adjust counters on
  the supplied player. Wonder completion dispatch remains external.
* At `0x236bd70` and `0x236be60`, random civic and technology grants
  return false for a missing player. Otherwise they return true, including
  when there are no draws. Both use the current subject. The technology
  pool at `0x2b8d500` is built once in graph iteration order, excluding
  absent definitions, owned entries and ineligible choices. Each draw
  consumes a slot before the ownership recheck. A technology acquired
  during an earlier callback can use up a draw. [Villages](village.md)
  call the same implementation. The civic grant forwards the full turn
  inputs for tourism, reports and policy obsolescence.
* At `0x236c0e0`, the Great Person effect queries its retained owner.
  It triggers source 3 unless `GrantTechIfBoosted` is true and the player
  already has the boost. In that case, an unowned technology gets absolute
  progress equal to its current research cost. At `0x236c280`, the specific
  technology grant instead sets ownership directly, preserving the queue
  and saved progress. Both effects return false even after a grant.
* Era range grants forward the two resolved bounds, return false and
  cannot be removed. Random grants draw from the shared stream. Applying
  a new-era effect changes the signed counter and passes
  `ApplyImmediately` to the player. Removal always passes false, even
  when negating the stored amount makes the change positive. Prior
  boosts persist. The host supplies subsequent era transitions.

The new checks use instruction-derived examples and exact gameplay seeds
and call counts. The catalog establishes argument usage only. There was
no new engine run or recorded state comparison for these modifiers.

## Object prerequisites and boost eligibility

The [technology records](functions/technology.tsv) include four Linux
`HasTechFor` overloads at 0x2b8c840, 0x2b8c940, 0x2b8ca40 and 0x2b8cb40.
The last one and its predicate at 0x2b8dcd0 appear in the pinned module
even though the inventory omits them. Supply the nullable prerequisite
names in each unit, building, improvement and district collection. A
missing object fails. A null name passes. Otherwise XP2 hashes the name,
searches in definition order and checks live ownership of the first
match. An unmatched name also passes. Research itself still requires a
valid collection index and an active node.

At 0x2b8cc40, `CanTriggerBoost` requires an active target and looks for
the first matching row with a technology reference. The grant path
at 0x2b8c288 uses the same case-sensitive string comparison. A host
supplying just resolved references may omit both names. The query calls
the existing `CanTriggerThisBoost` with the player's technology and civic
state, ordered object prerequisites and a supplied district count.
The query does not reject an already boosted or owned target on its own.
The grant still has both guards.

The spy modifier reads the whole part of the Q8 Amount and adjusts the
live espionage counter used when stealing boosts. The Great Person
modifier defaults TechBoost and OtherPlayers to true and GreatPersonClass
to −1. It appends a record to the player's Great People points manager.
Removing it erases every exact triple while preserving survivor order.
The [Great People listener](great_people.md) dispatches matching records
after a grant advances the timeline. These checks use synthetic player
state and instruction-derived expectations.
