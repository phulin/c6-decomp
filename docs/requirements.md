# GameEffects requirements

The [function records](functions/requirements.tsv) cover the Linux XP2
`SimpleRequirement`, `SimpleRequirementSet`, `TestAll` and `TestAny` gameplay
methods. The implementation uses shared ownership for definitions, modifier
objects and individual requirements. The caller supplies a leaf's `Test`
method and any specialized initialization or progress query. A set's resolver
gets the context, subject and each requirement ID in definition order. It can
return the same initialized leaf more than once or share it across sets.

## Constant requirements

`ConstRequirement` stores its definition, context and subject before calling the initialization hook. The hook sets a state once. The inverse table at `0x2e95780` maps the five states in order to 1, 0, 3, 2 and 1. ForceState bypasses inversion. Activation and deactivation do nothing. Neither operation subscribes to gameplay events. A state write leaves the change signal silent and ignores trigger conversion. Both progress outputs are 1 for a met state and 0 otherwise.

The shared leaf registry now uses these methods for the [trade route](functions/trade_requirements.tsv) and proposed combat conditions. The attack check accepts either the attacking unit or the attacking district's owner. In the [player conditions](functions/player_requirements.tsv), the minor check falls back to the context only when the subject lacks a player interface. It excludes majors and barbarians, allowing Free Cities. Ownership compares the resolved player IDs. Team membership uses the configured team and a supplied team interface. An emergency target uses the subject's interface ID even if the live player has gone away. The caller supplies the emergency lookup.

The direct tests exercise synthetic states and the local registry. The Linux symbols and disassembly establish the semantics. There is no live comparison for these routines.

## State and dispatch

The matching Linux XP2 debug information names the five 32-bit states.
The inverse table at `0x2e957a0` and the tests at `0x233adb0` and `0x2337160`
give the following behavior.

| State | Value | IsMet | Inverse |
| --- | --- | --- | --- |
| Met | 0 | true | NotMet |
| NotMet | 1 | false | Met |
| AlwaysMet | 2 | true | NeverMet |
| NeverMet | 3 | false | AlwaysMet |
| MetOnce | 4 | false | NotMet |

A new leaf starts inactive and NotMet. Initialization stores the definition,
context and subject before calling the derived hook. Failure returns before
activation. Success activates the leaf and evaluates it silently, except that
a triggered leaf starts NotMet without testing. Invalidation does nothing
while inactive. Otherwise the result is inverted if requested, then a triggered
Met becomes MetOnce. A notifying update signals a change or a repeated MetOnce.
`ForceState` bypasses all of those checks.

Set initialization retries a missing requirement as `NEVER_MET` and skips
it if the retry fails. The literal is at `0x2e13e85`. The set attaches one
listener per retained entry, tests and stores the result silently. A listener
forwards the new state (`0x23f9980`, `0x23f9990`). The set retests before
delivery. A MetOnce input with a successful aggregate signals MetOnce even
if repeated. Listeners see IsTriggered true and IsMet false. After dispatch
the set quietly resets to Met if the state is still MetOnce. Other inputs
notify only on a change. A shared reference keeps each sender alive through
its callbacks.

## Membership and progress

| Operation | TestAll | TestAny |
| --- | --- | --- |
| Empty at entry | Met | NotMet |
| Immediate terminal result | NeverMet clears every member | AlwaysMet clears every member |
| Second pass | Remove nonpersistent AlwaysMet entries | Remove all NeverMet entries |
| Empty after pruning | AlwaysMet | NeverMet |
| Remaining members | NotMet if any NotMet, otherwise Met | Met if any Met or MetOnce, otherwise NotMet |

Both second passes retain shared references to the members being removed in
scan order. Each removal finds the first matching pointer and moves the last
member and its matching subscription into that slot. This reproduces the
ordering seen in `c6-re/evidence/linux/requirement-set-remove-child-source.json`
and its annotation plan. Clearing all members empties the set before
unsubscribing in member order and releasing members in reverse. Detach leaves
the members available for reattachment. References compares object instance
IDs and visits nested requirements, while Has compares pointer identity.

A met set reports 1/1. Otherwise an empty set reports 0/1 and a singleton
delegates to its leaf, including its success flag. For multiple members,
only successful reads with positive progress weight participate.

* TestAll (`0x2337720`) divides in double precision, multiplies by 100 and
  truncates each percentage before weighting. The denominator accumulates
  100 times the weights. No contributors gives 0/0. Invalid conversions use
  the signed 32-bit minimum, matching CVTTSD2SI. Products and sums wrap.
* TestAny (`0x2337a20`) keeps the original pair for the first highest ratio
  with positive denominator. The initial best is −1 and the default is 0/1.
  The magnitude of a positive weight has no effect. The two floating-point
  constants are at `0x2e957b8` and `0x2e957c0`.

## Verification and limits

These observations come from static inspection of the pinned Linux XP2
library in the [handoff](../HANDOFF.md). The [direct tests](../tests/GameEffects/Requirements/SimpleRequirement.cpp)
use synthetic definitions, shared members and signal listeners. The
[victory checks](../tests/GameCore/Game/VictoryManager.cpp) exercise stock player defeat, a
multi-member team victory, a transient trigger and saved progress. There
is no live or recorded outcome comparison for this component. No direct RNG
draw was found in these methods. A supplied leaf or listener can have effects.

The host provides initialized rule data, modifier object IDs, requirement
lookup or the system below, and game-specific tests. Object-pool allocation, the
broader message system, save loading, type registration and text are outside
this component. The local signal adapter delivers synchronously in subscription
order and permits removal during delivery. Behavior under arbitrary nested
signal traffic has no native comparison.

## Definition lookup and object lifetime

[RequirementSystem](functions/requirement_system.tsv) can supply the
resolver for [dynamic modifiers](modifiers.md). Keep it alive while a
bound modifier can resolve a new subject. The caller registers leaf and
set factories by type, then inserts named definitions. The first definition
with each ID wins. A leaf factory's registration hook runs only on insertion.
The factories supply new instances for the existing initialization paths.

XP2 checks the subject's cache before consulting definitions. The key
combines the context instance ID and the exact definition name. The
original also stores a hash of the name. The C++ map uses the full name
directly. A live cache hit survives a definition clear. The cache on
another subject is separate, even if both objects carry the same instance
ID. Each successfully initialized leaf or set takes the next ID from a
single sequence starting at 1. This assigns smaller IDs to a new set's
newly created children. A reused member consumes no ID.

Both the subject cache and the system's creation lists hold weak references.
Temporary leaves stay alive until explicitly released in reverse order.
Ownership queries compare context object pointers. Reference queries use
the existing recursive ID comparisons. The [direct tests](../tests/GameEffects/RequirementSystem.cpp)
also drive a modifier from rejected owner through subject eligibility to
deactivation, checking that the subject and its listeners are released.

Evidence comes from Linux XP2 lookup at `0x2336a40` and `0x23326e0`,
object caching at `0x2335d50` through `0x233610f`, system methods at
`0x2337d00` through `0x2338c5f` and weak-list pruning at `0x241dd20`
and `0x241dd50`. These tests use synthetic registrations and objects.
No live game comparison ran. Factory-specific failure diagnostics, loaded
rule data and the wider game event bus remain external.

## Collection requirements

`CollectionRules` registers two constant leaves and five collection tests
with the requirement system. The caller supplies the available collection
factories, object bindings and resolved arguments. Each factory receives
the subject. The subject then becomes the context for a child set on
each returned object. Shared ownership keeps the callbacks linked.

At `0x2339bc0`, an unsuccessful enumeration retains the previous list.
Successful enumeration consumes one matching object pointer for each old
entry, retains those entries in order, and appends new ones in enumeration
order. An unresolved named set omits the item. An empty set name keeps
the item without a child. These items qualify for any and count tests.
The all test skips them when checking its unsigned minimum.

For progress, all accumulates into the supplied total and resets current.
Any selects the first highest fraction with a positive denominator. Both
report 1/1 for an empty list. XP2 dereferences a child set in the any
progress loop. The adapter skips missing sets there. The [function
records](functions/collection_requirements.tsv) link the disassembly to
direct tests with synthetic lists and the live requirement cache.

`RequirementSetIsMet` uses the original context and subject when resolving
the named set. A missing set fails initialization. The state callback
refreshes on a different state or a repeated trigger. The refresh reads
the set's current state even when it has changed since the notification.
