# Diplomatic action availability and promises

The [function records](functions/diplomacy_actions.tsv) cover Linux XP2
action eligibility, effects, promise lifetimes and Casus Belli notices.
The original delegation fixture in `c6-re/native/linux/small_fixture_delegation.h`
calls the ordinary validator with flags true, false, false, a null reason map
and notifications enabled. Its archived
`artifacts/linux-diplomatic-delegation/native-accept-2/action/delegation-setup.json`
records action index 6, a cost of 25 and a change from unavailable at 2,560
Q8 gold to available at 12,800. The companion result records an accepted
delegation. `DelegationFixture` checks these values and outcomes with
constructed rule and diplomatic state inputs. It does not replay the
native session or verify the complete snapshot. Other tests use synthetic
state and the control flow of the pinned library. No live engine run was made.

## Binding the rules

Construct `DiplomaticActions{sessions, proposals}` over the shared
[proposal handlers](diplomacy_messages.md) and [war context](war_declaration.md).
Populate `world.rules` by diplomatic action hash with unique collection
indices, loaded costs, resolved references and base, XP1 and XP2 conditions.
Use -1 for absent civic, technology, alliance and commemoration indices.
Use an empty favor cost for an absent XP2 row. Set the purchase divisor
and the game speed on the shared relations. Supply treasury and Congress
components through the deals players and bind the same Congress players
to proposals. The validator uses the relation sources for research,
occupation and cities. Supply `civics` and `culture` for civic checks.

The external `state` callback returns the current diplomatic state index
for the ordered pair. Load its action references into `valid_actions` in
definition order. The caller still provides every choice, controller type,
pause state and the definitions used by the proposal handlers. Keep
`game.turn` current and each player's living major list in manager order.

Call `Bind()` after populating these fields and the relation player pointers.
It installs the war and proposal handlers, binds their validation callbacks
and the player Casus Belli updates, and initializes delegation, embassy and
open borders prices for loaded rows. Rebind if the definitions or speed
change. Keep the binding object and all referenced managers stationary and
alive. Call `GameCore::Player::Diplomacy::IsDiplomaticActionValid` to check an order
before sending it. Message delivery retains each subclass's own validation.

* The first boolean is unused at `0x2aa7970`. The second skips denouncement
  for the declaration check. The third allows an action absent from the
  current state's list. A negative state still fails. A team-only row
  requires a permanent alliance. Mixed major and nonmajor pairs also pass
  an unmatched list. The final boolean controls both human pause rejection
  and pending notification checks.
* A failed initiator prerequisite may use the corresponding field of the
  first matching override. Target prerequisites and obsolescence stand
  independently. Outgoing open borders read the target's count from the
  initiator. Alliance renewal permits five or fewer turns remaining.
* The treasury comparison shifts Q8 gold right by eight. Action cost
  adjusts for speed, then subtracts the signed remainder modulo the purchase
  divisor. War legality precedes the state check. Both peace hashes return
  the treaty result immediately after the alliance slot checks. A rejection
  that adds a reason uses key `0xbd03bdd8` and stores a hash of the template.
  Localization and rendered arguments are outside the simulation.
* Four warning types need a strictly later incursion. The current promise
  turn wins over history, with -1 as the final fallback. XP2's separate
  required-promise branch at `0x2aa85fb` tests the two false-initialized
  output flags only after a miss, which leaves them unchanged.
* The Casus Belli scan visits met living majors and updates nine booleans
  for each. New true results send `0xa31e220b` before the write. Every cause
  except reconquest has a second wartime guard on that notice. The stored
  bit always follows validation. The notice subscriber receives the cause
  hash instead of localized text.

## Effects

The effect initializers take the argument processor's resolved values.
`DiplomaticAction` defaults to 0 for the permanent prerequisite override.
`CivicType` and `TechnologyType` default to -1. The ban effects instead read
`DiplomaticActionType` and optionally `CivilizationType`, both defaulting
to -1. Supply valid indices and size each `WarPlayer::banned` to the action
collection before applying effects. `Banned` defaults to false. The signed
count can become negative. A specific ban appends one pair and removal
discards every identical pair. Effect dispatch and subject selection are
external.

## Promise lifetime

The player owns current and last promise records separately. Recording the
last turn preserves that record's flags. Updating a current promise replaces
the turn and refusal, preserving the previous breach status. An active
refusal still counts as a current promise. A refused history row is excluded.
[Spy missions](spy_operations.md) write to the same incursion vectors.
Other producers supply incidents and call `UpdatePromise` for each relevant
event. The five-turn compliance allowance applies only to pledge
`0x9c55a0d8`. Even with a zero allowance the turn must have advanced.

Set `ProposalEffects::broken_promise_multiplier` to the loaded percentage
and supply each ordered promise row's grievances per incursion. A refusal
charges that amount directly. Otherwise each component is multiplied in
32 bits and divided separately by 100 toward zero. The first breach alone
includes the refusal amount. A zero charge can still record a breach.

At the first player activation, a bound upkeep diplomacy component with
`manager->wars` runs `OnPlayerTurnStart` after the external begin signal
and before scoring. The sampled stack in
`samples-accepted-inline-stack-perf-100r.tsv` includes `0x2ba0b60`,
`0x2aa1db0` and `0x2aadb50`. Ordering against other external subscribers
is supplied. First breaches increment the owner's count and set the
retribution turn before notice delivery. Kept promises increment after
both notices. Pledge notifications have separate IDs and skip the common
signal and log. Repeated conduct emits the broken signal without changing
the count. Each player's completed records are removed after that player's
scan. The five named promise types last 30 turns, others seven. Expiry of
incursions follows the promise pass and retains age 50 and all incidents
of type `0x84c5abf2`. Supply notification, log and signal callbacks without
invalidating scanned records. No direct gameplay RNG draw was identified.
