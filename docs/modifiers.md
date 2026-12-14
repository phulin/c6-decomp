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
debug interfaces provide the control flow. The [tests](../tests/GameEffects/Modifiers/DynamicModifier.cpp)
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

## Attaching by definition

[ModifierSystem](functions/modifier_system.tsv) owns active and inactive
modifier instances. Populate its library with the game-specific collection
and effect factories and the default owner collection type. The definition
registration hook can supply default arguments before insertion. The first
definition with a given name wins.

The two attach calls at `0x232f2d0` and `0x232f380` return these codes.

| Code | Condition |
| --- | --- |
| 0 | Registered, with optional immediate activation |
| 1 | Missing definition by name or unregistered factory |
| 2 | Invalid owner or empty name on the name path, or failed factory creation with validation result 2 |
| 3 | Missing owner or definition on the definition path, or other creation failure |
| 4 | Owner limit already reached |

A successful factory uses the owner's primary object as the collection and
effect context. The modifier itself keeps the original owner. The manager
checks the definition name and owner equality for stacking, including
inactive instances. A valid new modifier receives an ID and enters the
instance map before activation. The initial ID is 1. If restoring a sequence
manually, supply an unused next ID.

The [tests](../tests/GameEffects/ModifierSystem.cpp) use a synthetic governor with a
city as primary object. Removing a modifier from the system drops the
registry reference. An outstanding result or query can retain it, deferring
cleanup until the last reference goes away. While retained, its affected
object can list an ID absent from the registry. Lookup by affected object
preserves the empty slot. Lookup by owner skips it. Object destruction
clears owned modifiers before broadcasting the event to remaining listeners.

Evidence comes from the pinned XP2 factory at `0x2327e00`, attachment calls
above, dispatch through `0x2330750` and removal and query paths at
`0x2330fd0` through `0x233158b`. The original library setup,
archive loading and precise release order within an
entire detached map remain separate. Effect state and the requirement
resolver must live as long as any modifier using them.

## Nested modifiers and arguments

The generic attachment effect forwards every argument except the exact key
`ModifierId`. The player, promotion class and city-state variants attach
the named definition without overrides. Removal clears the first matching
modifier owned by each subject. The city-state loop visits all matching
ever-alive minors, including eliminated players, and continues after failure.

For nonempty overrides, the constructor at `0x233b240` removes every base
argument with a matching name and appends the overrides in order, including
duplicates. Lookup takes the first match. The copy resets the repeatable bit.
The getter at `0x233b550` requires both the permanent and repeatable bits.

The argument processor uses the first byte for booleans and recognizes a
case-insensitive `NULL` prefix. A lone minus passes the lexical check and
throws during float conversion. Fixed-point conversion uses the floor and
the fractional byte, including for negative values. Numeric functions receive
a zero-initialized result and fall back to the input on failure. List readers
stop at 32 successful conversions to avoid writing past the destination.

The earlier Linux city production comparison in
`c6-re/tools/linux/city_production_compare.rs` identifies the argument name
and value columns. The [address records](functions/attachment_effects.tsv)
link the pinned Linux XP2 paths to synthetic tests. The host supplies stable
object wrappers, numeric function registrations and promotion class resolution.

## World effects

The [world effect tests](../tests/GameEffects/Effects/World.cpp) use the terrain fixture
and the effect factory. The host maps modifier objects to live player, game
and plot state. The original game dispatch accepts exactly
`GenerateLandAntiquities` and `GenerateSeaAntiquities`. The exploration
effect returns false after revealing the map. Carbon applies the signed
integer part of the Q8 amount, with major-player filtering inside climate.

The cliff effect at `0x236f9f0` searches all six directions. The first land
plot must have a crossing facing the origin and there must be land within
the same radius on the opposite side. The terrain setter at `0x2d16fc0`
selects the opposite neighbor for directions 0, 4 and 5. The test checks
which edges change across the map seam and in which order. Even a missing
plot interface returns success. The [records](functions/world_effects.tsv)
reflect disassembly and synthetic tests, without a new native comparison.

## Effect owners and movement listeners

The [object pool](functions/game_effect_events.tsv) shares live objects by
type and equality. Temporary IDs count down from −1. Permanent IDs count up
from 1. Destruction scans use the permanent list. Both indexes hold weak
references and preserve their counters through a clear. Restore the next
positive ID above all existing IDs to keep the search index sorted.

[Gameplay owners](functions/effect_owners.tsv) keep component IDs and look
up the associated live entities on demand. A policy and government with
the same hash have distinct subtypes. Promotions and abilities both use
unit subtype 1. The game state holds player, city and unit primary objects. The
binding requires a live district lookup.
It must outlive objects referring to it. The host supplies definition hashes
and stable component IDs.

The two movement callbacks identified by the earlier Linux
`unit_moved_signal_snapshot.py` research dispatch to the unit key and then
the player. Bind the existing plot requirement movement signal once using
`BindMovement`. The local signal takes live unit references. It cannot
deliver a null unit. The tests use synthetic records and movement events.

## Gameplay event handlers

The [event handlers](functions/gameplay_events.tsv) take loaded rule rows
and resolve their modifier definitions before activation. They apply rows in
modifier ID order and continue after a failed attachment. The building
callbacks at `0x23e03f0` and `0x23e0940` check the run-once flag through
the same virtual call. New construction permits those modifiers. Repair
and reconstruction skip them.

Pillaging clears the direct owner's modifiers. Destruction additionally
notifies listeners. The city and unit handlers scan a snapshot of permanent
objects by component ID. District destruction compares primary objects,
which includes the buildings attached to that district. Removing an
improvement uses its previous owner even if the plot has changed hands.

`GameplayEvents::BindPlots` subscribes to movement, district and improvement
changes. Other event producers call the named handlers directly. Provide
definition hashes, loaded modifier names and component resolution for any
extra object interfaces. The [tests](../tests/GameEffects/GameEventHandler.cpp) exercise
the modifier system with synthetic entities. They do not cover database
loading or all native event subscriptions.

## Registration and cleanup

`ModifierSystem::Initialize` builds factories from the loaded collection,
effect and dynamic modifier rows. Each row takes the first matching factory.
The owner collection needs no collection factory. A missing dependency skips
the row and a duplicate type keeps its first registration. The requirement
system reserves space for 500 definition rows of each kind and 10,000 weak
references of each kind.

`GetModifierDefinitions` enumerates the XP2 hash table in bucket encounter
order. The pinned library uses 32-bit FNV-1a at `0x20ea2f0`. The insertion
path at `0x24416d0` puts collisions first within a bucket. Growth at
`0x2441a40` and reinsertion at `0x2441c20` preserve the previous traversal
as the next insertion order. The simulator reproduces that order when
enumerating. Definition IDs must stay fixed after registration.

Bulk plot cleanup detaches the entire old collection before dispatching
object destruction. A subscriber may add a new effect while an old one is
being removed. The new entry survives and its ID continues the sequence.
The [function records](functions/modifier_registration.tsv) link to tests
for these paths, including collisions, growth and callback order.
