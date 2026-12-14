# Emergency alliances and competitions

The [manager and instance records](functions/emergency.tsv) cover 133 Linux
XP2 addresses. Another [20 records](functions/emergency_requirements.tsv)
cover membership and score requirements. The [manager tests](../tests/GameCore/Emergency/Manager.cpp)
and [requirement tests](../tests/GameEffects/Requirements/Emergency.cpp) use synthetic
state. No live emergency comparison or recorded gameplay replay was
performed.

## Ownership and scheduling

The game's `EmergencyManager` factory can return a `Simulation::Components::EmergencyComponent`
that borrows the manager below. `Manager::Get` resolves the registered game
slot. `EditParent` returns the bound event source used by the simulator.
Supply dense indices starting at zero for the native collection queries.
`Find` treats unsigned values below the row count as indices and searches
for a matching type hash otherwise. The simulator reserves `UINT32_MAX`
for rows without a supplied hash. The direct tests exercise these branches
with synthetic rows.

Construct one `GameCore::Emergency::Manager` with references to the game's
`GameCore::Congress::Manager` and `GameCore::Diplomacy::Manager`. Keep both at stable addresses
and avoid copying the session while attached. Congress uses the attached
manager for special-session invitations and rejection of nonpositive
voters. Without an attached manager, its existing callback interfaces
remain available.

The shared `Simulation::Congress::EmergencyStore` keeps entries in insertion order.
A completed entry remains queryable until its lockout expires. A reference
with an explicit start turn can still resolve it later. The second list
holds provisional data for requirement evaluation. The host supplies
definition indices, trigger hashes, speed rules, teams, valid players
including eliminated ones, ordered living majors, and the city and
capital queries. The optional hostility flag distinguishes a missing XP2
row from a non-hostile alliance. `Manager::add` initializes supplied
records. `StartEmergency` uses the target and member requirement hooks
and calls the data initializer twice on a successful start.

For automatic subscriptions, load the definitions and score rules in
collection order, set the capability flag and call `Initialize(&events)`.
This subscribes starts and goals for each definition, then score callbacks,
then player destruction and player turn callbacks. It clears both lists
and the report queue. `Uninitialize` disconnects the listeners and keeps
the records. `Reset` calls both in order with the same parent. Keep the
event source and subscribed score rows alive and stable until disconnect.
Emit the signals synchronously at the original boundaries and keep
`congress.current_turn` current. The host supplies the event producers.
Trigger 0xf4a7407b subscribes to the nuclear event at signal offset 0xf18.
The listener at 0x2933e80 forwards the player and coordinates. The start
check ignores coordinates, skips a null target and clears the data vector
and type during both provisional and accepted setup.

The occupation listener passes the previous and current city owners. A
completed emergency targeting the previous owner can block a reverse
start while the new owner still participates. The goal listener marks
every matching plot. City-state starts check the original capital and
minor owner. Conversion starts use the holy city and last real majority.
The host supplies the holy city, names, minor roster, and military aid
grievance threshold. Disaster aid uses the signed minimum against the
double-precision sum of half the first count and both other counts.

Call `DoTurn(turn)` before Congress upkeep. With capability 0x370521e0
disabled even old signals survive. Otherwise a snapshot of the current
entries is taken before clearing signals. An emergency appended by a
subscriber waits until the next pass. The first eligible turn is exactly
start plus one. It takes precedence over the lockout check. A failed
confirmation or empty invitation list ends at the start turn without
applying rewards. Lockout expiry precedes later goal and deadline checks.
A dead target wins the emergency for the members even with no members or
an outstanding failure flag. An ordinary city goal succeeds on a missing
city or a change of owner. Religious goals ignore ownership changes.

Resolution clears matching owned modifiers in ownership order and
attaches rewards in definition order according to success. Open borders
and shared visibility then unwind. The completion flag and end turn
(current turn minus one) change after the notification requests and
before the end signal. The human event queue is newest first.
`OnPlayerTurnStarted` replays matching entries without removing them.

## City selection and favor queries

For `GetLowestLoyaltyCities`, bind `Events::game` to the initializer with
the live map and player activation roster. The query copies city pointers
in recycled slot order. It appends up to the requested number of plot
indices without clearing existing output. The comparator at 0x2937080
uses ascending signed Q8 loyalty, then ascending signed population.
The ASL sort at 0x2931b60 uses insertion sort through 32 cities. Larger
ranges can move exact ties during partitioning, with nine pivot samples
above 41 cities. The same sort is used for scores and luxury allocation.

The [economic rules](functions/game_components.tsv) read `EMERGENCY_FAVOR`
from the current global parameters. With an installed player manager,
the member and target queries use the registered Congress player, wrap
the product to 32 bits and divide by 100 toward zero. An absent target
(-1) returns zero before any lookups. No direct XP2 calls to these two
queries or the city selector were found. The separate AddFavor effect
at 0x23cc8d0 uses its own amount and the member modifier. These queries
do not grant favor or draw RNG. The tests use synthetic state.

## Scoring and remaining dependencies

The two score-update overloads skip pending and completed records.
They exclude the target even if it also appears in the member list.
Positive member scores form the denominator for both brackets. With
zero-based rank, the upper bracket includes rank floor(N/4). The next
bracket extends through floor(N/2). All positive ties for best score
take first place. Equal-score ordering is stable through 32 positive
scores. Larger groups use the observed pivot partition before the
stable finishing pass, with a nine-element sample above 41.

Turn listeners score military and religious presence, war, new favor, two
CO₂ comparisons, buildings and districts. Military presence counts once
per target. Religious presence counts each qualifying unit whose owning
city matches the first goal city. Two independent flags subscribe that
same religious handler. Building and district replacement indices are
resolved in definition order. District counts include pillaged completed
districts. Supply the live score views, player stats, units, ownership,
climate queries and resolved rule indices. Other signals carry gift terms,
reneged items, project and Great Person class hashes, combat results or a
sacrificed unit. A per-turn gift scores at most the remaining emergency
turns. Reneging reverses only the remaining portion.

The constant score requirements resolve the context's emergency key,
including explicit historical start turns. Combat checks prefer a unit
owner over a district owner and exclude the emergency target. The player
membership check includes the target. Any nonzero score qualifies, even
a negative one. The joint check consumes a single start or end event and
ignores the event's start turn when looking up the emergency. With
`HostileOnly` enabled, a missing base definition fails and a missing XP2
extension passes. The war and envoy checks refresh on the subject's turn.
The envoy check uses maximum tokens ever received by the original minor
owner of each goal city. Supply the modifier interfaces, arguments and
requirement set binding.

Diplomacy uses the bound player war and alliance flags and the supplied
directed friendship set. The relation callback handles the diplomacy
commands, open borders and visibility. A war request represents war type
0x1f4de45 with arguments true, false, false. Supply synchronous updates
for war and peace. Attach and clear callbacks own modifier execution,
including the success or failure of attachment. Notification and
reporting hooks carry gameplay keys. Localization and logs are omitted.
The inspected manager paths make no direct RNG draws. Subscriber draws
and native execution have not been checked.

## Evidence

The supplied Linux research includes the start and matching guards in
`c6-re/evidence/linux/city-capture-callback-guards-source.json` and
their city-event callers in `city-capture-callback-dependencies-source.json`.
The inventory's registered dispatch at 0x2d78037 identifies the world
turn entry at 0x292c470. The control flow, widths, constants, callback
ordering and additional addresses come from static inspection of build
15296837 of `libGameCore_XP2.so` (SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`).
The ranking comparators at 0x29379b0 and 0x2938290 compare signed scores
in descending order. The district query at 0x2ae2530 establishes the
completion and pillage filters. The supplied research in
`c6-re/docs/linux-river-flood-dependency.md` identifies the inclusive
aid threshold and damage subscription. The turn signal at offset 0x708
also appears in `c6-re/docs/native-arena-phase-pipeline-costs.md`.
The callback and requirement paths were checked statically. The tests
exercise the local event adapter and omit native listener scheduling.

Build `check_emergency`, `check_emergency_requirements` and `check_congress`
with CMake checks enabled, then run
`cargo nextest run --locked -E 'test(=emergency) | test(=emergency_requirements) | test(=congress)'`.
