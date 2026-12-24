# Envoy orders and city-state control

The village envoy grant reads `Amount` at `0x236ba50`.

## Game state

The XP2 dispatcher reads key `0x0483191c` at `0x2b58784`, checks the target slot and calls `GiveTokenToPlayer` at `0x2b587bd`. The common operation report and blocking update still run if the player has no envoys, has no contact or is blocked. The trade check at `0x2c0b710` tests both directions, starting with routes from the sender.

## Receipt and consequences

The positive percentage bonus on a displayed total is `(real + virtual) * percent / 100`. It counts as virtual. The historical maximum applies the current bonus to the highest raw real count alone. All operations wrap at 32 bits and signed division truncates toward zero.

The real and virtual setters use `(requested - raw) * (1 + percent / 100)` for the signal delta. At 150 percent, adding two real envoys to an empty account produces a total of five and a signal delta of four. A zero delta skips the write and signals. Real receipts still compare the requested value to the historical maximum after all callbacks. A modifier change recomputes control even when its change to the displayed virtual count rounds to zero.

Each nonzero real change stores the new count and updates control. Even a loss can add one positive religious pressure award to the capital. A positive delta for a minor with a defined bonus changes the sender's favor by the table amount times delta, with reason 1. Virtual grants and modifier changes omit pressure and favor. All three paths send the game signal, sender signal, recipient signal and report `0x65c1d0a2` in order. The game signal carries the prior suzerain and prior levy flag.

### Control changes

A unique high total among live IDs must reach the threshold. A tie clears control. A dead owner loses control, while a live ineligible owner keeps the current value. Invalid prior or prospective controller slots abort the transfer.

1. For a previous controller, request peace with the city-state's enemies except the former controller, major aggressors, Barbarians and Free Cities. Clear each affected war turn after the peace call. Withdraw outgoing sight and decrement open borders, return any active levy, then notify the previous controller.
2. Have the city-state follow its new controller's wars using type `0x5064ce64` with all flags clear. Grant sight and increment open borders.
3. Skip accumulating resources. End the old import and start the new import, each time reading the city-state's positive owned amount after reservations.

### Game listeners

The separate `signals.game` callback remains available for external subscribers. The city listener at `0x28996a0` checks recipient ownership and runs culture before religion. It refreshes the [city world's](found_city.md) token views for annexation and reads the current suzerain for religious adoption. The history listener at `0x29e24a0` requests moments for the first suzerain, breaking a rival's levy and displacing a wartime opponent. The latter two can occur on a tie.

## Contact, trade and control events

The city-state cases extend the major-to-major analysis in `c6-re/docs/linux-first-contact-consumers.md`.

- At `0x2b238e0`, either participant can receive the meeting signal. A valid giver with available envoys gets a consideration update and notification request. The visibility manager reveals radius one around the recipient capital with zero sight change. The ever-alive scan excludes the giver and requires a currently eligible rival who has met the recipient. Without one, a zero effective balance qualifies for the first-contact award.
- XP2 adds the listener's bonus and saves the sum before attempting that many free grants. A positive sum requests notification `0x651da64a` even if those attempts fail. The recipient then follows its current suzerain's war against the giver. The trade listener at `0x2b24160` runs for the origin owner and reads the current route bonus after every grant.
- War and peace listeners skip participants and Free Cities conflicts. They reread control between the two possible responses. The unique bonus disable count is signed. Every nonzero delta requests the current disabled state from a present game's signal.
- Destruction outside teardown removes a destroyed player's real envoys. For the destroyed listener itself it clears all other historical players' real envoys in order. Liberation of the original capital under its original owner performs the clear before checking award eligibility, then sets the liberator's era award directly and requests peace. A missing era has no award.
- `GrantPlayerSuzerainship` requests forced peace first. An eligible recipient and a sender that can give to any player qualify. The actual real grant is the minimum or one above the best effective count. `RemoveNonSuzerainTokens` saves the initial suzerain across all callbacks. Both clearing paths preserve virtual counts and historical maxima.

## Resource copies and yields

A suzerain gets signed import changes for nonaccumulating resources. For accumulating resources a positive change credits the suzerain, then debits the city-state. This nested negative change gives no further stock.

Strategic copies apply only to positive accumulating deltas. Luxury copies track signed import changes and also start or end imports for existing positive net stocks when the copy counter crosses zero. Copies visit recipient slots in numeric order after suzerain work. Multiple positive counts still yield one copy per recipient.

The per-token and per-tributary getters use signed Q8 rates and return zero for missing yield indices. A positive rate and a positive count are required. Convert the effective token count or live tributary count to Q8 before multiplying.

## Modifier effects

Numeric `Amount` defaults to zero and floors to whole units by arithmetic shift (`0x1fccdb0`). The yield effects use index zero for an unresolved `YieldType`. Rate and yield effects promote the whole amount back to Q8 before changing state. Removing an earning restriction writes the inverse of its `Disable` value.

All six bonus setters require an eligible giver and clamp at zero after signed addition wraps. The effect handlers for the first duplicate, first meeting and trade start return false for an ineligible player. The government, trade route and religion duplicate handlers report success even when their setter does nothing.

The [levy](dismissal_commands.md) effect at `0x234f360` reads `Percent` with the same signed Q8 conversion. Each application appends to the buyer's ordered discounts. Removal deletes the first equal entry and succeeds even if none matched.

The effect retains the modifier owner. On both application and removal it queries that owner's alliance interface. A missing interface succeeds without a write. With a pair, the relation records the new shared state and current turn. Each application increments the signed count, and each removal decrements it even at zero.

## Evidence

The eligibility notes in `c6-re/docs/linux-first-contact-consumers.md` and `c6-re/docs/declare-war-report-boundary.md` guided the trace. Control flow, field names around `0x2f62070` and signal arguments come from disassembly of the [pinned Linux XP2 library](../HANDOFF.md). The local inventory's `edges.tsv` shows the culture and religion calls at `0x28996eb` and `0x2899715`.

The send and control functions make no direct random draw. Negative changes leave that count unchanged. Other subscribers can affect RNG and state. The change wrappers reject invalid senders outside 0–63, where XP2 explicitly checks only −1 before an unchecked array read.
