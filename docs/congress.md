# World Congress and diplomatic favor

The [function records](functions/congress.tsv) cover 55 Linux XP2 addresses, 52 implemented and three partial. The incomplete paths concern resolution target classes. This component models the player target seen on the archived ballot. It rejects other target kinds when the manager constructs a ballot.

## State and hooks

Keep one `congress::Manager` across sessions. The existing `world::Congress` owns the interval, era gate, session counters and disabled segments. Its world turn awards favor to alive majors before advancing the counters. Supply the manager with the current game turn, live segment hash, era chronology, ordered alive majors, player map, initialized definitions and emergency instances. The phase-start argument is compared with the two Congress segment hashes only when neither segment is live. In that case it can produce the closing event and per-major results notifications.

Player upkeep compares whole diplomatic victory points against the last reported balance. The notification sees the old balance. Favor changes clamp the balance to zero, add only positive requests to cumulative earnings and report the requested delta even on zero or overdraw. Per-turn sources are summed in signed Q8. The detailed view records the source and amount of each addition. The government step is conditional on a government, no anarchy and a strictly positive total. Suzerain percentages truncate separately for each minor. Grievances read the other living majors' balances against the player. CO₂ compares the previous world average with the player's current increment.

Culture, trade, diplomacy, player stats, slot counts, climate, influence and city ownership supply input state. Configure the global parameters and speed explicitly. The zero defaults are empty fixture values. Reports, notifications and modifier application use callbacks. An attached [emergency manager](emergency.md) handles invitation preparation and rejection. The original hooks remain available for standalone Congress fixtures. Resolution effects are passed to the modifier hook in definition order with the final player ID. A matching vote adds one point to the supplied Q8 balance unless a stats hook handles it. Localized strings, logs, tracked tooltip entries, and general modifier execution are outside the model.

## Session and voting behavior

* A regular session archives the current resolutions by type, sharing their target objects. The manager sends era-eligible hashes to the supplied processor. A successful call replaces the mask with its returned hashes. A failed call or absent processor retains the original all-true mask, including out-of-era rows. An empty successful result admits none.
* The manager draws up to three ordinary resolutions without replacement to fill up to two seats. With a spare draw only the **first** candidate is checked against the prior ballot. A repeat later in the draw can still be accepted. One injection-only resolution and one eligible untargeted discussion can each consume another draw. The delegate resolves to `Game::Instance::GetRandNum` at `0x1fe5240`. Even a singleton pool consumes one gameplay draw.
* Regular sessions retain pending or passed discussions with a live, incomplete targeted emergency. Special sessions keep the first occurrence of each target and discussion type, then request preparation. Both snapshot each alive major's favor before signaling readiness.
* The query for discussions to vote on clears the discussion list and appends to the supplied restriction reasons. Submitting a discussion vote requires the identity of an entry in the current vector. A detached copy is rejected. Signed discussion votes and nonnegative resolution votes both charge the capped magnitude. The first vote is free. A negative resolution request can consume favor while storing zero. Replacing a vote gives no immediate refund.
* Populate option and target choices separately before closing a nonzero ballot. The command layer and AI decision policy are external. For alive majors with exactly zero votes, closing sets one vote, option one and the first available target. This is consequential gameplay. There is no inferred abstention. Invalid host state such as an empty default list or a positive vote without a valid target can throw.
* All resolution winners are calculated before any application or refunds. Each option sums all 64 slots and tallies votes per target. Equal side totals compare the largest target counts and then the first voter slot. The winning player is the first voter of the selected option even if another voter chose the winning target. Target ties compare spent favor divided by a balance sum, then higher spent favor, lower balance and finally lower index. Each supporter adds the running target cost plus current favor to the balance. Both tie passes read the option-one supporter vector at `0x2c572cc` and `0x2c57932`. These details are from static inspection.
* The losing option gets a full refund, a losing target on the winning option gets half and a matching target can receive an effect-specific percentage. Regular-session discussion members with zero votes default to −1. A discussion passes only with positive total votes and positive member support. Nonpositive slots trigger rejection requests on passage. The emergency manager supplies the game-speed adjusted duration when initializing each record.

## Evidence and checks

The primary evidence is the supplied Linux build 15296837 `libGameCore_XP2.so` with SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`, the local function inventory and the two c6-re studies `docs/native-arena-congress-phase-boundary-scope.md` and `docs/native-arena-congress-pending-boundary.md`. The studies identify the turn-121 regular segment and its observed ballot. [Direct tests](../tests/congress.cpp) use synthetic definitions, previous session and seed to check those observed initial fields for resolution IDs 2 and 16, both owners' zero votes and −1 options, and winner −1. The original selection inputs, script outputs, legal choices, favor and stream state were not established by that observation. This is a field comparison, not a native replay. Remaining cases are unit tests from control flow and arithmetic. No original process was run.

Build `check_congress` with CMake checks enabled and run `cargo nextest run --locked -E 'test(=congress)'`.

## Turn integration

Set `WorldTurnManager::congress.manager` to the live session manager.
Supply player records and rule data. World upkeep refreshes the turn and
living major order. It awards favor before selecting the regular or
special phase. Segment flags, the previous segment hash and the world
gameplay random stream feed phase entry. Phase end applies the results
before the next begin signal. Bind the matching player record through
`PlayerUpkeep::congress` to report changes to victory points.

The synthetic two-player test in `tests/turn.cpp` starts on turn 121.
Three candidate draws create two resolutions. The first player enters
with 11 favor and pays 10 for two votes. Both resolutions run before
the return to the sequential phase. Other phase signal listeners are
external and their relative order is unverified.
