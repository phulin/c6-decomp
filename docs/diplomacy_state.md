# Player diplomacy state

[Function records](functions/diplomacy_state.tsv) identify 72 implemented
addresses. The research in
`c6-re/tools/linux/research_acquisition_initial.rs` and
`research_action_check.rs` identifies the technology and civic subscribers.
The branches, jump tables, constants and ordering here come from the pinned
Linux XP2 library. The checks in `tests/GameCore/Player/Diplomacy.cpp` use synthetic
state. They include a comparison with an independently advanced simulator
RNG. No new original-engine run or archived outcome comparison was made.

## Binding a game

Build one `DiplomacyState` with the [contact manager](contact.md) and the
[proposal handlers](diplomacy_messages.md). Use the same players, relation
table and current turn across the contact, deal and treaty managers.
Supply the loaded unit and yield counts, yield indices, diplomatic actions
including capture and raze percentages, and the global rates in the state.
The action list uses resolved civic indices and dense collection indices.
The simulation takes externally supplied player decisions.

Call `Bind` once before player initialization. It installs the lifecycle
binding, war signal relay, and expulsion handlers on treaties, relations and
the optional city transfer world. The default declaration callback emits
the game signal. A custom declaration callback must emit it itself. The
player event manager calls diplomacy before envoy orders. Initialization
also subscribes to the existing meeting, transfer, technology, civic, trade
and activation signals. Emit `player_connected` on a network connection.
Keep the game, players and shared bindings at stable addresses through
player teardown. Attach upkeep to the same diplomacy instance if the
activation roster is built later.

Ordinary initialization at `0x2aa0ef0` initializes the blackboard, then
calls Reset at `0x2a9db60`. Reset uninitializes and initializes it again.
Each pass draws 64 first impressions when both initialization flags are
false. Deserialization suppresses these draws. Scratch players skip
subscriptions and the initial pass. They use separate action bans, conversion
flags and occupation records. Reset clears the discussion flags for each of
64 players using the supplied discussion count. Bind the player's
`city_weariness` and `tourism` entries to the same city losses and tourism
records used during upkeep and serialization. Reset clears the alliance
tourism multiplier before the blackboard pass and city losses after it.
Archive diagnostics remain external. The shared relation table has its own lifetime.

The ninth of sixteen subscriptions receives the game's `nuke_used` signal.
The listener counts an event only for a valid living aggressor at war with
the listener. It ignores the location and event subtype. Reset clears all
64 counters. The player stream stores them between culture bomb counts and
conversion flags. The host supplies the event. Direct tests cover subscription
replacement, teardown, signed rollover and the last counter's wire offset.

## Event effects

The research callback rechecks visibility on every other living major.
Each matching obsolete civic action with the no-delegation flag revokes
outgoing delegations before rechecking visibility on the affected major.
Gossip increments require a previously established player row.

Provide live city stores, stats and Congress accounts. A bound transfer
world supplies the city manager and stores. For founding incursions the
host supplies the listener's primary regions, a region lookup and the
global distance. The simulation checks city ownership, occupation, founding
turn, war, alliance and wrapped plot distance. One qualifying city suffices.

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
pledges. Supply envoy orders or the deal player's suzerain and a token
lookup, plus names and report sinks when needed.

## Modifiers and placement

The three jump tables at `0x2f59920`, `0x2f59940` and `0x2f59960` select
the last occurrence of each event. An event must have a positive turn.
Expiry is inclusive. Yield modifiers sum stacking rows and add the
greatest nonstacking value above zero. The movement and combat tables
skip source 7, city capture. Combat filters by the exact religious flag.
Use `BindCombat` on the melee context. New cities and roster units use
the live player through the lifecycle binding. Player activation computes
the incoming delegation and embassy yields separately for science, gold
and culture. Both Change methods replace the rate.

For expulsion, bind each owner's ordered unit IDs, movement player,
locations, plot lookup, formation validator, placement write and operation
manager. Use `BindPlacement` on a placement context to read player entry
blocks and border flags. Supply the tile occupant snapshot in map order.
A successful validation result of 2 writes the destination. Territory
expulsion records the last destination, clears operations and wakes the
unit. Tile expulsion retains the first destination and leaves operations
alone. Reasons 3, 4 and 7 bypass open borders and war gates. Reason 7
relies on placement's unit-type block when a definition is available.
