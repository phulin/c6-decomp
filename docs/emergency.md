# Emergency alliances and competitions

[Function records](functions/emergency.tsv) cover 61 Linux XP2 addresses.
The [tests](../tests/emergency.cpp) use synthetic state. No live emergency
comparison or recorded gameplay replay was performed.

## Ownership and scheduling

Construct one `emergency::Manager` with references to the game's
`congress::Manager` and `diplomacy::Manager`. Keep both at stable addresses
and avoid copying the session while attached. Congress uses the attached
manager for special-session invitations and rejection of nonpositive
voters. Without an attached manager, its existing callback interfaces
remain available.

The shared `congress::EmergencyStore` keeps entries in insertion order.
A completed entry remains queryable until its lockout expires. A reference
with an explicit start turn can still resolve it later. The second list
holds provisional data for requirement evaluation. The host supplies
definition indices, trigger hashes, speed rules, teams, valid players
including eliminated ones, ordered living majors, and the city and
capital queries. The optional hostility flag distinguishes a missing XP2
row from a non-hostile alliance. `Manager::add` initializes supplied
records. `StartEmergency` uses the target and member requirement hooks
and calls the data initializer twice on a successful start.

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

## Scoring and remaining dependencies

The two score-update overloads skip pending and completed records.
They exclude the target even if it also appears in the member list.
Positive member scores form the denominator for both brackets. With
zero-based rank, the upper bracket includes rank floor(N/4). The next
bracket extends through floor(N/2). All positive ties for best score
take first place. Equal-score ordering is stable through 32 positive
scores. Larger groups use the observed pivot partition before the
stable finishing pass, with a nine-element sample above 41.

Supply the score and religious callbacks at their event boundaries.
The manager does not infer score-listener timing from world upkeep.
The available sources cover military presence, new favor, two CO₂
comparisons, buildings and districts. Building and district replacement
indices are resolved in definition order. Supply the live score views,
player stats and units as appropriate. District counts include pillaged
completed districts. The remaining score triggers, requirement evaluator,
modifier effects, other goal listeners, and game-wide signal subscriptions
remain external.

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
The ranking comparators at 0x29379b0 and 0x2938290 compare signed
scores in descending order. The district query at 0x2ae2530 establishes
the completion and pillage filters. These dependencies are evidence for
the caller tests and are excluded from the count.

Build `check_emergency` and `check_congress` with CMake checks enabled,
then run `cargo nextest run --locked -E 'test(=emergency) | test(=congress)'`.
