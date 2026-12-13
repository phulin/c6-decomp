# Dynamic gameplay modifiers

The [function records](functions/modifiers.tsv) cover initialized XP2
modifiers. A modifier has a definition, an owner, an optional collection
and a concrete effect. Assign its instance ID before activation. Bind
[requirement sets](requirements.md) for the owner and for individual
subjects. The same canonical object must identify a subject in the
collection and in its requirement set. Override the object's Less method
for native ordering by type and component. The local default orders by ID.

## Membership and delivery

Activation checks the owner's requirement, marks the modifier active,
calls the activation callback and then wraps a collection refresh in the
effect's before and after callbacks. The first activation of a new-only
modifier remembers existing items as ignored. With no collection the owner
is the only item. A streaming collection sends individual changes. A
snapshot collection sorts its items, drops absent eligible entries and
checks every returned item in order. Each nested refresh queues another
pass. A failed enumeration leaves membership unchanged.

Tracked objects include subjects that may qualify later. A missing
required set or a NeverMet state makes an entry ignored. A subject that
becomes ineligible normally loses its effect. A MetOnce signal from
either set allows another application. Repeatable effects leave the
per-entry applied flag clear, even though the subject is in the sorted
list of recipients. Deactivation retains ignored entries and any applied
permanent entries. For nonpermanent effects it empties the recipient list
before dispatching removals.

## Stacking

Apply records the instance on the subject before checking the limit.
Remove clears that ID first. With a limit of one, the first application
delivers the effect and the last removal reverses it. A false result from
the effect does not undo the bookkeeping. A zero limit permits all stacks.
The object stores each name's instances newest first and lists names in
lexical order. Owned modifier IDs are unique and sorted numerically.

## Evidence and boundaries

The pinned Linux XP2 instructions at `0x2332b90` through `0x2334ff5`,
the object methods at `0x2335920` through `0x2335d45` and the matching
debug interfaces provide the control flow. The [tests](../tests/modifiers.cpp)
use synthetic objects and events. They send two modifier instances through
the real city science yield adjustment documented in
`c6-re/docs/linux-governor-base-effects.md`. The stack limit in that
test is synthetic. The stock Librarian bonuses have no limit.

SimpleCollection clears the output before enumeration and clears it again
on failure. The Owner collection appends its owner. AddItem and RemoveItem
emit events. Run-once modifiers do not subscribe to either collection
signal. Tracked objects subscribe to destruction, and the owner can ask
the host to clear the modifier by ID. The destructor disconnects signals,
deactivates, clears tracked subjects and releases a nonzero ID from the
owner. Keep effect targets alive through that cleanup.

The caller supplies registered definitions, initialized effect callbacks,
object lifetime notifications, collection producers, modifier removal
by ID and requirement lookup. Archive metadata,
desync tracking, logging and arbitrary reentrancy during removal are outside
the tested behavior. No original engine comparison ran for this component.
