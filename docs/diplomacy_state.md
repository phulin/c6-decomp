# Player diplomacy state

[Function records](functions/diplomacy_state.tsv) identify 72 implemented
addresses. The research in
`c6-re/tools/linux/research_acquisition_initial.rs` and
`research_action_check.rs` identifies the technology and civic subscribers.
The branches, jump tables, constants and ordering here come from the pinned
Linux XP2 library. No new original-engine run or archived outcome comparison was made.

## Game state

The action list uses resolved civic indices and dense collection indices.

The player event manager calls diplomacy before envoy orders. Initialization
also subscribes to the existing meeting, transfer, technology, civic, trade
and activation signals. Emit `player_connected` on a network connection.

Ordinary initialization at `0x2aa0ef0` initializes the blackboard, then
calls Reset at `0x2a9db60`. Reset uninitializes and initializes it again.
Each pass draws 64 first impressions when both initialization flags are
false. Deserialization suppresses these draws. Scratch players skip
subscriptions and the initial pass. They use separate action bans, conversion
flags and occupation records. Reset clears the alliance
tourism multiplier before the blackboard pass and city losses after it. The shared relation table has its own lifetime.

The ninth of sixteen subscriptions receives the game's `nuke_used` signal.
The listener counts an event only for a valid living aggressor at war with
the listener. It ignores the location and event subtype. Reset clears all
64 counters. The player stream stores them between culture bomb counts and
conversion flags.

## Event effects

The research callback rechecks visibility on every other living major.
Each matching obsolete civic action with the no-delegation flag revokes
outgoing delegations before rechecking visibility on the affected major.
Gossip increments require a previously established player row.

Occupation writes the capture turn on every listener before testing
contact. Last-city occupation and razing write it only on the current
owner. Capture penalties use the original and current owners, war type,
current emergencies and the living majors' mean city population. The
smaller-city reduction truncates before subtraction. A cession applies
each observer's saved penalty again. A return uses the negated refund
percentage. Liberation can award Congress favor and an additional
once-per-recipient revival award.

War declarations update the two major players' turn stamps before
processing defensive pacts, statistics, grievance sharing and broken
pledges.

## Modifiers and placement

The three jump tables at `0x2f59920`, `0x2f59940` and `0x2f59960` select
the last occurrence of each event. An event must have a positive turn.
Expiry is inclusive. Yield modifiers sum stacking rows and add the
greatest nonstacking value above zero. The movement and combat tables
skip source 7, city capture. Combat filters by the exact religious flag. Player activation computes
the incoming delegation and embassy yields separately for science, gold
and culture. Both Change methods replace the rate.

A successful validation result of 2 writes the destination. Territory
expulsion records the last destination, clears operations and wakes the
unit. Tile expulsion retains the first destination and leaves operations
alone. Reasons 3, 4 and 7 bypass open borders and war gates. Reason 7
relies on placement's unit-type block when a definition is available.
