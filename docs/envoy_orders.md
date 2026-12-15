# Envoy orders and city-state control

Use `Simulation::Influence::EnvoyOrders` with the existing [sender](influence.md) and [player operations](player_operations.md). See the [function records](functions/envoy_orders.tsv) for the XP2 entries and the [order checks](../tests/GameCore/Player/Influence/EnvoyOrders.cpp) and [effect checks](../tests/GameEffects/Effects/EnvoyOrders.cpp).

## Binding a game

Supply a valid slot map, ordered live and ever-alive IDs, player diplomacy and the current turn. See [component lifetime](influence.md) for initialization and reuse. Each `EnvoyPlayer` borrows the player's influence balance and [levy state](dismissal_commands.md). The levy record holds the shared civilization level, suzerain and levy counter. Set `minimum` from `INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN`. The test uses three. Bind `EnvoyOrders::Bind` once per acting player manager. This installs the paid send callback and, when needed, a validity check using the slot map. The game and bound components must outlive these callbacks.

The XP2 dispatcher reads key `0x0483191c` at `0x2b58784`, checks the target slot and calls `GiveTokenToPlayer` at `0x2b587bd`. The common operation report and blocking update still run if the player has no envoys, has no contact or is blocked. The trade check at `0x2c0b710` tests both directions, starting with routes from the sender.

Bind policies, trade, religion, the recipient capital and current Congress records where applicable. An absent manager represents no government, route or religion for that query. Supply the sender's favor table in minor bonus index order. The sender's founded religion holds the whole [envoy pressure](religion_modifiers.md) counter. The recipient's faith, Congress minor, deal and trade views reflect control changes when bound. Other read models, including per-turn tributary lists, remain caller inputs.

## Receipt and consequences

The positive percentage bonus on a displayed total is `(real + virtual) * percent / 100`. It counts as virtual. The historical maximum applies the current bonus to the highest raw real count alone. All operations wrap at 32 bits and signed division truncates toward zero.

The real and virtual setters use `(requested - raw) * (1 + percent / 100)` for the signal delta. At 150 percent, adding two real envoys to an empty account produces a total of five and a signal delta of four. A zero delta skips the write and signals. Real receipts still compare the requested value to the historical maximum after all callbacks. A modifier change recomputes control even when its change to the displayed virtual count rounds to zero.

Each nonzero real change stores the new count and updates control. Even a loss can add one positive religious pressure award to the capital. A positive delta for a minor with a defined bonus changes the sender's favor by the table amount times delta, with reason 1. Virtual grants and modifier changes omit pressure and favor. All three paths send the game signal, sender signal, recipient signal and report `0x65c1d0a2` in order. The game signal carries the prior suzerain and prior levy flag.

### Control changes

A unique high total among live IDs must reach the threshold. A tie clears control. A dead owner loses control, while a live ineligible owner keeps the current value. Invalid prior or prospective controller slots abort the transfer.

1. For a previous controller, request peace with the city-state's enemies except the former controller, major aggressors, Barbarians and Free Cities. Clear each affected war turn after the peace call. Withdraw outgoing sight and decrement open borders, return any active levy, then notify the previous controller.
2. Store the new ID and increment the change count. Have the city-state follow its new controller's wars using type `0x5064ce64` with all flags clear. Grant sight and increment open borders.
3. Visit the supplied non-null resource definition indices in order. Skip accumulating resources. End the old import and start the new import, each time reading the city-state's positive owned amount after reservations. The [deals](deals.md) context supplies live stocks and consumption rows.

War and peace execution use synchronous hooks. Bind the visibility manager or a visibility hook on the diplomatic relations effects. Bind the levy manager or a return hook if an active levy can end. Loss notification delivery, logging and other subscribers remain external.

### Game listeners

Use `BindGame` to deliver changes to live city listeners in subscription order. The separate `signals.game` callback remains available for external subscribers. The city listener at `0x28996a0` checks recipient ownership and runs culture before religion. It refreshes the [city world's](found_city.md) token views for annexation and reads the current suzerain for religious adoption. Supply initialized city religion and the same owner faith record. The history listener at `0x29e24a0` requests moments for the first suzerain, breaking a rival's levy and displacing a wartime opponent. The latter two can occur on a tie. The caller handles moment storage and scoring.

## Contact, trade and control events

Invoke each listener in game subscription order, passing the listener owner separately from the event participants. The city-state cases extend the major-to-major analysis in `c6-re/docs/linux-first-contact-consumers.md`.

- At `0x2b238e0`, either participant can receive the meeting signal. A valid giver with available envoys gets a consideration update and notification request. The visibility manager reveals radius one around the recipient capital with zero sight change. The ever-alive scan excludes the giver and requires a currently eligible rival who has met the recipient. Without one, a zero effective balance qualifies for the first-contact award.
- Set `free_first_meet` from `INFLUENCE_TOKENS_FREE_FOR_FIRST_PLAYER_MEET`. XP2 adds the listener's bonus and saves the sum before attempting that many free grants. A positive sum requests notification `0x651da64a` even if those attempts fail. The recipient then follows its current suzerain's war against the giver. The trade listener at `0x2b24160` runs for the origin owner and reads the current route bonus after every grant.
- War and peace listeners skip participants and Free Cities conflicts. They reread control between the two possible responses. The unique bonus disable count is signed. Every nonzero delta requests the current disabled state from a present game's signal.
- Destruction outside teardown removes a destroyed player's real envoys. For the destroyed listener itself it clears all other historical players' real envoys in order. Liberation of the original capital under its original owner performs the clear before checking award eligibility, then sets the liberator's era award directly and requests peace. Supply the current era's `LiberatedEnvoys` through the callback. A missing era has no award.
- `GrantPlayerSuzerainship` requests forced peace first. An eligible recipient and a sender that can give to any player qualify. The actual real grant is the minimum or one above the best effective count. `RemoveNonSuzerainTokens` saves the initial suzerain across all callbacks. Both clearing paths preserve virtual counts and historical maxima.

## Resource copies and yields

Use `deals->definitions` with resource class names and the same indexed consumption rules as the stockpiles. Bind `OnPlayerResourcesChanged` to the stockpile's amount change callback. It accepts nonzero owned deltas for the listener itself. A suzerain gets signed import changes for nonaccumulating resources. For accumulating resources a positive change credits the suzerain, then debits the city-state. This nested negative change gives no further stock.

Strategic copies apply only to positive accumulating deltas. Luxury copies track signed import changes and also start or end imports for existing positive net stocks when the copy counter crosses zero. Copies visit recipient slots in numeric order after suzerain work. Multiple positive counts still yield one copy per recipient.

The per-token and per-tributary getters use signed Q8 rates and return zero for missing yield indices. A positive rate and a positive count are required. Convert the effective token count or live tributary count to Q8 before multiplying. Bind the resulting additive yields and percentage modifier to the external player yield calculation.

## Modifier effects

The effect classes in [EnvoyOrders.hpp](../include/GameEffects/Effects/EnvoyOrders.hpp) accept resolved arguments. Numeric `Amount` defaults to zero and floors to whole units by arithmetic shift (`0x1fccdb0`). The yield effects use index zero for an unresolved `YieldType`. Rate and yield effects promote the whole amount back to Q8 before changing state. Open borders require a player interface. Removing an earning restriction writes the inverse of its `Disable` value.

All six bonus setters require an eligible giver and clamp at zero after signed addition wraps. The effect handlers for the first duplicate, first meeting and trade start return false for an ineligible player. The government, trade route and religion duplicate handlers report success even when their setter does nothing.

The [village envoy grant](../src/GameEffects/Effects/GoodyHut.cpp) reads `Amount` at `0x236ba50`. It changes the bound player's available tokens and returns false. Both removal and removal support return false. The [levy](dismissal_commands.md) effect at `0x234f360` reads `Percent` with the same signed Q8 conversion. Each application appends to the buyer's ordered discounts. Removal deletes the first equal entry and succeeds even if none matched.

For shared suzerainty, bind `DiplomaticRoster::alliance` and the same relation table as `EnvoyOrders`. The effect retains the modifier owner. On both application and removal it queries that owner's alliance interface. A missing interface succeeds without a write. The adapter expects a stable player pair across the two native participant reads. With a pair, the relation records the new shared state and current turn. Supply the usual alliance events to refresh cached [requirements](envoy_requirements.md). To observe the unique bonus disable effect, forward `signals.unique_bonus` to `EnvoyQueries::disabled`. Each application increments the signed count, and each removal decrements it even at zero.

## Evidence and limits

The eligibility notes in `c6-re/docs/linux-first-contact-consumers.md` and `c6-re/docs/declare-war-report-boundary.md` guided the trace. Control flow, field names around `0x2f62070` and signal arguments come from disassembly of the [pinned Linux XP2 library](../HANDOFF.md). The local inventory's `edges.tsv` shows the culture and religion calls at `0x28996eb` and `0x2899715`. The tests use synthetic state. No native engine comparison was run.

The send and control functions make no direct random draw. The city listener test starts gameplay RNG at zero and verifies three singleton border draws ending at `0xa70427df`. Negative changes leave that count unchanged. The same test checks that sight flows from the city-state to its suzerain and that losing control preserves discovery. Other subscribers can affect RNG and state. Signal registration, optional game modes, modifier selection and argument resolution, location and text for notifications, and free envoy callbacks from conversions remain external. The change wrappers reject invalid senders outside 0–63, where XP2 explicitly checks only −1 before an unchecked array read.
