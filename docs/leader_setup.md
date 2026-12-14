# Linux XP2 leader and city-state setup

[Function records](functions/leader_setup.tsv) cover the selection and
dependent configuration calls. The [initializer](initialization.md) owns
the participant traversal. Keep its configuration, RNG and the supplied
`LeaderRules` alive for the duration of these calls.

```cpp
using namespace Simulation::Initialization;
LeaderSetup setup{game, rules};
game.config.UpdatePlayerLists();
bool choices = game.ResolveRandomValues(setup.Resolution());
bool defaults = setup.ResolveDependentValues();
```

These are separate entry points. The example uses the sequence tested
by `test_startup`. A host can request a single participant through
`setup.ResolveRandomLeader(id)`. These calls do not initialize the RNG.
Supply the gameplay state at entry. Run the normal player manager and
player initialization calls to turn the resulting configuration into
the live roster.

## Pool inputs and draw order

* Fill `rules.leaders` in database row order, `rules.civilizations` in dense
  collection order and `rules.civilization_leaders` with pairs of leader
  and civilization type names in link row order. Supply non-null names,
  omitting rows with null type keys. The global query orders by leader
  row only. This model uses link order to break ties and for each leader's
  civilization references. Supply matching definition indices in
  `config.leaders` and `config.civilizations` for later gameplay lookups.
* Use `GameCore::Configuration::Player::Instance::SetLeaderTypeName` and `SetCivilizationTypeName` to populate
  fixed choices. The duplicate checks read the names on cached participants.
  Numeric IDs alone do not populate these names. An absent civilization
  name permits inferring all links from the leader. An empty string from
  a random choice suppresses that inference. Each duplicate pair works
  in both directions with no transitive expansion.
* The global pool excludes barbarian leaders and requires full civilization
  level. A slot's optional `leader_values` string instead expands each
  comma-delimited token into every linked civilization, preserving repeats.
  Only text after the last colon matters. A missing or empty result falls
  back to the global pool.
* `RANDOM_POOL1` and `RANDOM_POOL2` select entries in `config.leader_pools`
  keyed by `random_pool1` and `random_pool2`. Their values exclude leaders
  by exact name. A missing pool fails the custom attempt. An empty list
  excludes nobody. The custom attempt precedes the fixed leader check.
* First eliminate used leaders and civilizations, sort the distinct
  civilization names and draw one. Draw again among its eligible pairs
  in input order. If no candidate exists, try the same process on unused
  leaders alone. Each successful pass draws twice even for singletons.
  Failed passes draw nothing. All weights are one and each bound narrows
  to 16 bits.
* An exhausted custom pool permits a single unrestricted draw within that
  pool only when `no_duplicate_leaders` is explicitly false. Otherwise
  resolution retries without the custom exclusion list. The ordinary
  resolver always makes the unrestricted draw if both passes failed.
  XP2 then indexes the result unchecked. For an empty final pool the
  model consumes the zero-bound draw and throws `std::logic_error`.
* Assignment writes leader name and hash, clears the custom pool ID,
  writes civilization name and hash, then applies civilization defaults.
  For an undefined civilization, supply the desired first linked row
  first. The native query has a one-row limit without an ordering clause.
  A fixed civilization missing its leader uses the lexically first link
  and a major can fall back to leader definition zero.

## Hidden participants and teams

The city-state inputs represent database results for the current map script.
Supply serialized player names already filtered to city-state rows. Supply
start markers as plot and type name pairs. Serialized leader markers take
precedence over civilization markers at the same plot. Configuration and
then gameplay rows each clear plots, overwrite with leader starts, then
overwrite with civilization starts. The host supplies the map targeting
and civilization allowance predicates. They apply together to serialized
rows. An empty result falls back to all allowed city-state definitions.
Sorting and deduplication precede the configured exclusions.

A city-state shuffle removes types held by in-use minor slots, including
reserves. With an attached game, the gameplay stream draws once for
each remaining index including the final singleton. Random resolution
always runs this shuffle, even with no random city-state slots. It fills
random slots in ID order, preserves their teams and closes overflow slots.

Dependent resolution applies defaults and single-player difficulty first.
The Barbarian and Free Cities resolvers then search from the highest slot
down. Both allocate hidden players even when disabled. The corresponding
game options select `NO_BARBARIAN_TRIBES` and `NO_FREE_CITIES` as agendas.
Free Cities also sets its leader explicitly. Only the Barbarian resolver
copies the civilization adjective.
Any in-use minor suppresses automatic city-state addition. Otherwise
the configured count defaults to zero on serialized maps and 150 percent
of visible participants rounded down on generated maps. Positive counts
trigger another shuffle. Available types take the first unused slots.
Types past the count receive status 5. Last, participants missing a team
receive successive unused numbers in slot order, skipping all explicit
teams including those held by later participants.

## Evidence and limits

The supplied `c6-re/artifacts/linux-rng-inventory/symbols.txt` identifies
the exported entry points. Its `calls.json` confirms the random call
at 0x28e8ab9. Control flow and draw bounds come from the pinned Linux XP2
disassembly, including the two weighted selectors at 0x29fca20 and
0x29feea0. Tests are synthetic. No native setup run was made.

The name transform at 0x29faa40 changes gameplay input. The string
formatters at 0x29fa9a0 and 0x29fab90 serve logging only. The selectors
copy the civilization from the indexed pair at 0x29fb0c0 and the leader
from a pair at 0x29fb2a0. The filter at 0x29fb280 checks the leader
against existing participants and aliases. City-state exclusion at
0x28e8960 tests membership by index. These steps consume no RNG.

The existing `InitializeTeams` and `PlaceOnSameTeam` already collect
and apply pairs. The remaining PlayerPair addresses 0x29fb410,
0x29fb4f0 and 0x29fb500 forward to the backward copy at 0x29fb510.
0x29fb460 moves entries during vector growth. The C++ vector supplies
that storage behavior. `test_team_pairs` checks ten pairs with unsorted
allocation order.

Civilization defaults fill missing descriptions and adjectives, reset the
color for a fixed civilization, and apply leader defaults using the supplied
display names and historical agendas. The host supplies decoded variant
values and rule data. SQL execution, localization and AI decisions remain
outside this model. The name setters recognize ASCII keywords.
