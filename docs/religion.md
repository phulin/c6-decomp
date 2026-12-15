# Player and city religion

[Function and test index](functions/religion.tsv). The reconstruction uses the Linux XP2 library from build 15296837 with SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. The call sites in `target/inventory/edges.tsv` and profile entries in `worklist.tsv` led to the player and city functions. Branches, field writes and rounding come from disassembly of the pinned library. The pressure parameters default to the ordinary values in `Base/assets/gameplay/data/globalparameters.xml` with Standard speed. Supply the active rules for other configurations.

See [religion modifiers](religion_modifiers.md) for the spread effects, founder benefits and requirements that listen for changes in these components.

## Game initialization

For the `GameReligion` factory, return a `GameReligionComponent` bound to the
live `GameCore::Game::Religion` and `WorldTurnManager::religion`. Keep both instances
alive through component shutdown. The adapter lets
`Initializer::InitializeBaseComponents` and `Game::UninitializeComponents`
operate on the same pantheon selector used during turns.

Initialization binds the world and calls reset. Reset discards all founded
religions, scales `Rules::pantheon_min_faith` with the whole
[game speed](growth.md) overload and clears the selected player. Shutdown
also clears the religions and selection, sets the threshold to `INT32_MAX`
and keeps the binding. Neither path changes individual pantheons or balances.
The [direct tests](../tests/GameCore/Player/Religion.cpp) check borrowed and owned rows and
the [component test](../tests/GameEffects/Effects/Religion.cpp) follows initialization
with a turn and an eligibility check. These are synthetic cases based on
the calls and field writes at `0x2a15fa0` through `0x2a160b6`. The two log
calls after reset and archive tracking are excluded.

## Player initialization and Great Person activations

`GameCore::Player::Religion::Initialize` at `0x2b5e830` takes the player instance, the
[religious action rules](religious_actions.md), an activation signal, the
player's wall attack counters and the promotion class count. It borrows
the religion manager and shared faith balances from the rules' world.
The archive ID has player component type 31 and instance zero. The current
religion hash collection determines the size of the strength vector.
Initialization clears that vector, subscribes to game signal offset
`0x7c8` and calls `Reset`.

A standalone reset preserves religion strength. It clears the player's
faith, rate, pantheon, holy city, founder, belief rows, worship modifiers
and counters in the order recovered at `0x2b5eaa0`. It reads the current
adjacent city distance, clears the two same-religion wall attack fields
on the player religion component and sizes the class vector to the supplied definition
count. No faith or pantheon reports fire. The callback and player remain
bound. Keep the component at a stable address until `Uninitialize`, which
disconnects it and invalidates the parent, manager and archive ID.

The host schedules these lifecycle calls, supplies initialized definitions
and forwards the `GreatActivation::activated` callback to
`GreatPersonActivated::Emit(&unit, individual)`. A valid individual and a
placed unit belonging to this player are required. Positive pressure uses
the player's founded religion, falling back to the majority of owned
cities only for type −1. The existing combat spread path receives the
victory radius, losing religion −1 and loss −256 in Q8. This can change
nearby city followers synchronously. The founding-unit query instead
scans the supplied `FoundReligion` flags in unit definition order and
looks up live type counts in the player's bound roster.

The [direct checks](../tests/GameEffects/Effects/Religion.cpp) cover reset versus
initialization, replaced subscriptions, activation rejections and
positive pressure across a wrapped edge. The field labels and writes
come from the pinned constructor at `0x2b5d9b0` and reset instructions.
The version-20 stream inventory in `c6-re/evidence/linux/player-religion.json`
provides serialization context. Constructor and destructor bookkeeping,
archive change tracking and save loading remain external.

## Player activation

The player turn manager calls `DoReligion` at `0x2ba0c01` between culture and Great People. An `ActivationEffects::Run` implementation can call `player.DoReligion(game, inputs, effects)` for `ActivationStep::religion`. Use `FaithInputs{world.religion}` with the same `Simulation::World::Religion` that [selects the pantheon player](turn.md). This keeps one balance and pantheon per player. The caller supplies current human and anarchy flags, notification acceptance, city faith in owned city order, diplomacy results for living majors, definitions and external yield terms. All borrowed views must remain valid throughout the call.

1. Compute one signed Q8 yield. Anarchy returns zero. Otherwise add the city sum, beliefs, influence from tokens and tributaries, whole delegation and embassy income, whole peaceful founder income, the rate change, alliance income and unused Great People points. Add the tributary and Great People percentage modifiers together. The change is the widened base times that Q8 percentage divided by 25600 toward zero (`0x1fe53a0`, `0x1fe7310`). Sum and rate operations wrap. Balance operations saturate to signed 32 bits (`0x294ae50`).
2. When the manager accepts notifications, project the balance and visit units with positive religious strength or enabled by religion, then buildings enabled by religion. Query cities until each definition's first cost crossing. The whole cost must exceed the old balance shifted right by eight and fit the shifted projection. `CanTrain` uses the purchase flag, no result map, formation zero and two false flags. `CanConstruct` uses fresh results and five false flags. Send a purchase notification request per crossing. The final signal at game signals offset `0x618` carries projected then current Q8 values, even if no definition qualifies. The eligibility and gold queries, notification backend and signal consumers are supplied by `FaithEffects`.
3. Apply the saved delta to the live balance after the purchase callbacks. A changed balance is stored before the signal at `0x600` and the balance report. An eligible nonhuman without a pantheon sets a pending flag. The later AI activation at `0x2173990` consumes the flag and selects a belief. That activation remains outside this component.
4. If the player has a founded type other than −1, visit every city of every ever-alive player. Each matching majority spreads to other locations in that order. This path uses the founder's range and the source city's pressure. Positive pressure uses reason 2 and responsible player −1, then dirties the target forecast even if follower counts did not change. A city converted before its visit can spread immediately. Refresh forecasts for living players even if the active player had no religion.
5. Request Choose Pantheon under `CAPABILITY_FOUND_PANTHEONS` and then Choose Religion and Choose Belief under `CAPABILITY_FOUND_RELIGIONS`. These calls do not check affordability or whether the player is human. Notification filtering, blockers and dismissal remain with the caller.

### Belief yields and pantheons

The six entries at `0x2f6664c` select cities, followers including minorities, foreign cities, foreign followers, districts and cities with a wonder. Counts use the founded type. If absent, a positive religion must hold a strict majority of owned cities, counting every city in the denominator. The statistics also expose the founded-only queries. Supply valid religion IDs, district counts with both query flags true, and wonder presence. Each positive divisor contributes its own signed Q8 quotient after multiplying count by amount. The peaceful founder bonus checks living majors who are self or met and at peace with all majors. A nonpositive bonus rate returns directly.

`CanCreatePantheon` requires the capability, no pantheon, no positive founded religion and the world selector matching the player. The optional faith comparison includes equality. The ordinary starting threshold is 25 whole faith. For a resumed game, supply the current threshold. Supply the active yield definition index in either case. The defaults use the base global parameters and stock XP2 yields.

`GameCore::Game::Religion::FoundPantheon` takes a separate decision and the belief hashes in collection order. The unsigned input is an index if in range. Otherwise only values above 2047 qualify for hash lookup (`0x270bb90`). Reject a missing player or belief, a belief held by any ever-alive player, or an existing pantheon. This lower-level call does not repeat the eligibility check. Write the belief, signal its addition for religion zero, charge the current threshold, signal each owned city, report and signal founding, then report each owned city with religion argument zero. Supply the ever-alive player list even when some players have no cities. Modifier attachment, history, gossip, scripts and other subscriber behavior are external. No reconstructed player path draws RNG directly.

### Archived player checks

The prior analysis in `c6-re/evidence/linux/plantation-source/faith-annotations.json` identifies the purchase and balance signals. The original setup recipes are in `c6-re/tools/linux/small_fixture_pantheon.py` and `small_fixture_npc_pantheon.py`. The writer at `0x2b5d1a0` emits version 20, Q8 balance, Q8 rate change and pantheon hash first. The table shows the unique matching records in the original `action/before-player-*-0.bin` and `after-player-*-0.bin` streams under `c6-re/artifacts`. Offsets are decimal bytes to the version. The rate is zero throughout.

| Archive | Player | Before / after offsets | Balance Q8 | Pantheon |
|---|---:|---|---|---|
| native-small-pantheon-1 | 0 | 35887 / 35887 | 6400 → 0 | −1 → hash 2186833651 |
| native-major-npc-pantheon-3 | 1 | 36246 / 36246 | 6400 → 0 | −1 → hash 2186833651 |
| linux-plantation-luxury/native-1 | 0 | 35927 / 54993 | 0 → 256 | −1 → −1 |

`pantheon_eligibility` checks the NPC setup in `action/setup/faith.json` and the player zero setup and repeat rejection in `action/pantheon-{setup,result}.json`. `found_pantheon` checks the player zero transition using the recorded Initiation Rites hash and index 15. It uses synthetic city callbacks. The NPC's later decision was external in that capture. `tobacco_faith` supplies one whole faith from worked Tobacco and compares the balance, rate and pantheon across the six-round interval. The intermediate city yields, exact earning turn and subscriber order are unverified by these streams. Other player checks use synthetic inputs and disassembly. No live engine run was performed.

## City integration

Keep one `GameCore::City::Religion` per city. Its parent view borrows the same `Simulation::City` that owns population and growth. The parent view and referenced data must remain valid through callbacks. `GameCore::City::Religion` owns an ordered list with a signed religion ID, whole followers, signed Q8 pressure and remainder, and an initiation flag for each row. An unaffiliated row has ID −1. The cached majority also uses −1 when no religion qualifies. An assignment saves the outgoing majority whenever it differs from −1, even on an assignment of the same value.

`GetCity` dereferences the current parent and `GetPlayer` follows its live
owner religion binding. Refresh the view on conquest. City initialization
clears the rows and leaves counters intact. City shutdown is an empty return.
The two initiation predicates at `0x28c5170` and `0x28c5180` match the first
row of the requested type for lookup and update respectively.

The caller at `0x2894cf0` changes population, calls the citizen manager and then calls `DoPopulationChange` at `0x2894d3d`. Supply the delta after those first two steps. Population growth adds the atheism parameter per new person to the current majority, including an unaffiliated majority. Loss keeps all pressure and recalculates followers. Zero delta has no effect. This component is standalone. The scheduler and growth driver do not invoke it automatically.

## Followers and majority

* Both paths divide total pressure by population in Q8 and then divide each pressure by the resulting quota. The division at `0x1fe55e0` truncates a signed widened quotient. `AsInt` at `0x1fccdb0` shifts arithmetically by eight. The product at `0x1fceb20` shifts a widened product before narrowing. If a divisor becomes zero we throw a domain error in place of the native divide fault.
* Each remaining person goes to the last row tied for the largest positive remainder. That row's remainder is cleared. Truncation can also leave a negative number of remaining people, in which case there is no correction. The live path replaces a nonpositive total with one unaffiliated row carrying a single allotment of pressure. A preview leaves the supplied rows unchanged in this case.
* A candidate replaces the leader only when both its follower count and pressure meet or exceed the leader's. Exactly half of all followers suffices. Adoption of a suzerain's founded religion overrides this scan, even if there is no matching local row. A founded type must be positive for this override.
* A change to either majority or the compared follower count triggers synchronous effects. Before the city signal, an uninitiated religion with an envoy award in a minor city (level `0xc2577075`) requests a free envoy from its founder. After the signal the first matching row is marked initiated. The religion report and player signal precede the conditional foreign-conversion diplomacy call. Nearby forecast invalidation precedes the last report. None of these reconstructed methods draws random numbers directly.

## Pressure and forecasts

Supply valid map coordinates and ordered views of cities of alive and ever-alive players. Forecast invalidation visits alive players' cities strictly within twice the global adjacent city distance, including the changed city. Forecasting visits ever-alive players' cities, skips equal locations and sums only positive net pressure for the queried religion. A founder alliance can block pressure. A target ignoring pressure can still receive its owner's religion, or any religion if there is no founder record. An in-range source can contribute pressure from holy city, holy site, player, city and ongoing project modifiers. Trade can still contribute beyond the source owner's spread range. Speed scaling uses the clamped inverse percentage path at `0x2be5a30`.

Both forecast fields must be −1 to recompute. With no predicted conversion the result is −1 and zero turns. Otherwise, for a different religion with more than half of incoming pressure, divide its existing pressure deficit from half the total by its gain over half the incoming total. Shift the Q8 quotient to an integer and add one. The temporary native array is reduced to the one entry read after the scan.

## Archived city check and limits

The Granary example uses `c6-re/docs/linux-granary-growth.md`, `evidence/linux/granary-growth-native-1.json` and the original streams in `c6-re/artifacts/linux-granary-growth/native-1/action`. The writers at `0x28c28e0` and `0x28c2810` put the version, majority, row count and row version before the row fields below. The remainder is transient. Each listed row is the unique matching tuple in that stream. Offsets are decimal bytes to the row's religion ID.

| Player 0 stream | Offset | Majority | Religion | Followers | Pressure Q8 | Initiated | Next | Turns |
|---|---:|---:|---:|---:|---:|---|---:|---:|
| before-player-0-0.bin | 6522 | −1 | −1 | 1 | 12800 | true | −1 | 0 |
| granary-round-1/after-player-0-0.bin | 6466 | −1 | −1 | 2 | 25600 | true | −1 | −1 |
| after-player-0-0.bin | 6466 | −1 | −1 | 2 | 25600 | true | −1 | 0 |

`granary_and_population` checks the first transition and calls the no-religion forecast explicitly to check the final fields. These are selected archived state comparisons. They do not establish event order or which caller refreshed the cache. Other checks use synthetic inputs derived from instructions. No engine run was performed.

External inputs cover level and ownership, suzerainty, technology possession, district and building presence, project rows, alliance lookup and directed trade pressures. The caller implements envoy, signal, diplomacy and report consumers through `Effects`. The native follower-change reason is unused in recalculation. In pressure addition reason 8 gates localized floating text, which is outside simulation. The preview list calculation ignores its unused native arguments. City creation, subscriber side effects and their RNG remain external.
