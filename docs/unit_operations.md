# Unit operation registration and requests

[Function records](functions/unit_operations.tsv) cover the shared part of
the Linux XP2 operation manager and the path to [queue execution](skip_turn.md).
The registry owns one handler per loaded definition slot. The unit owns
its queue and retains shared parameter objects across request copies.

## Connecting a game

1. Construct `unit_operations::Definitions` with the loaded operation hashes
   and hold-cycling bits in **collection order**. The loader supplies this
   order. Keep the definitions alive through registry use.
2. Construct a `Registry` from the definitions and call `Initialize`. Reset
   does nothing. Resize appends null slots and preserves existing entries.
   Use `Uninitialize` for ordered destruction followed by clearing both tables.
3. Set `Initializer::operations` and `Initializer::operation_worlds` before
   component registration or call `RegisterAvailable` directly with the
   borrowed gameplay worlds. Move To,
   [Embark and Disembark](movement_operations.md), Skip Turn and Sleep need
   no additional worlds. Route To and Retrain also register and reject admission.
   Bind `movement` for Move To Unit, Wait For and Swap Units.
   [Automate Explore](movement_operations.md#automate-explore) requires
   `exploration` with externally supplied destinations and influence.
   Other implemented choices include [Fortify, Rest Repair, Heal and Alert](rest_repair.md),
   [Found City](found_city.md), [Found Religion](found_religion.md),
   [Spread Religion and Remove Heresy](religious_units.md),
   [apostle operations](apostle_operations.md), [Extract Artifact](archaeology.md), [Upgrade](unit_upgrade.md),
   [Build Improvement](builder.md), [forests, routes and adjacent improvements](builder_operations.md),
   [Harvest Resource and Remove Feature](harvest.md),
   [Clear Contamination](cleanup_orders.md),
   [Pillage and Repair including routes](unit_pillage.md),
   [Range Attack](ranged_operations.md), [Air Attack](air_operations.md), [Coastal Raid](coastal_raid.md),
   [Deploy](deploy_operations.md), [Re-Base and teleport](teleport_operations.md),
   [Make Trade Route](trade_operations.md), [parks and concerts](culture_operations.md),
   [spy operations](spy_operations.md) and [Religious Heal](religious_actions.md).
   The helper installs the available final implementations in the relative
   order of the initializer, including the base and XP2 Spread Religion
   registrations. XP2 installs Breach Dam after Tourism Bomb when the spy
   world is bound. It omits unimplemented handlers and earlier versions
   of Remove Feature and Pillage. Use `Register` for individual handlers.
4. Call `Bind` on each actor's `skip_turn::Context` after registration.
   The context borrows the registry and a view for older handler helpers.
   Keep registrations and referenced worlds stable through use. Rebind after
   changes. Without a registry, the explicit context IDs and handler map still work.
   Assign a per-unit `Disabled` list through `disabled_operations` to use the
   live indexed values in CanStart. Otherwise the supplied disabled flags apply.
5. Supply `Cache` with the registry, cached turn query, message broadcast and
   live actor lookup. Keep preview and delivery on the same registry.
   The optional `game_core_lock` callback takes true for acquisition before
   lookup and false for release after request destruction on normal returns.
   The default single-threaded setup has no engine lock. Supply a callback
   to model host synchronization. Script-side unlocking and reacquisition
   belong to the script provider.
   For deferred delivery, copy the broadcast message and later invoke
   `UnitOperation::Execute` with player validity and live unit lookup.
   Transport, scheduling, scripts, pending diplomacy and blocking updates
   remain host responsibilities.

## Behavior

* Register looks up the definition, grows the vector if needed, destroys the
  old handler, stores its replacement, updates the hash map and writes the
  runtime ID. Missing definitions destroy the incoming handler. The shared
  lookup at `0x2da1720` now serves the existing context adapter too.
* Definition lookup tests the unsigned value against the collection count
  before searching a hash-sorted index. Handler lookup instead treats values
  below 2048 as indices. The local loader limits the collection to 2048 rows.
  Use unique stock-style hashes. Out-of-range handler indices return null
  where native lookup is unchecked. GetHandlerHash passes hash values through,
  returns zero for out-of-bounds indices and throws on empty in-range slots
  where XP2 dereferences null.
* MakeRequest writes the resolved ID even on failure. A missing hash yields
  -1 and leaves the rest of the output unchanged. The base handler replaces
  parameters first, conditionally assigns flags and directive, then reads
  modifiers and invokes the parameter reader if a factory supplied an object.
  Arguments contain already-converted 32-bit scalar values. Missing either
  coordinate invalidates both. The improvement key resolves through the
  plot-yield definition collection separately from the modifier bits.
* Preview accepts owners 0 through 63, looks up the live actor, makes a
  request and forwards a resolved plot or null for the current plot.
  The public wrapper always passes null for the plot. Both paths preserve
  the optional `unit_operations::Results*` through the manager checks.
  Neither wrapper clears the map, even on rejection.
  Request independently checks the cached active turn and broadcasts only
  after successful conversion. It performs no unit or legality lookup.
  Both request flags default to false. Delivery uses the existing Add path,
  followed by pending diplomacy and blocking even on rejected activation.
* GetTargetPlot scans the queue backwards for the first resolved target and
  falls back to the unit plot. HoldCycling walks registered handlers in slot
  order and stops on the first enabled hold definition whose parameter-free
  CanStart succeeds. Each attempt passes a fresh empty results map, no plot
  and visibility false. The manager checks interruption, disabled operations and
  scripts before resolving the current plot. An explicit operation cycling
  callback takes precedence.

Pass results per call to retrieve unsigned plot arrays for Teleport To City,
Re-Base, Deploy, Range Attack and Air Attack. The two attacks also return
the parallel legality markers. Make Trade Route reads the query mode from
the scalar map. Automate Explore writes the first failure reason with any
improvement argument. Queue activation passes null. The map supports these
decoded values only. Other operation-specific reporting, including the
separate Tourism Bomb preview, and localization remain outside this path.

The registry does not initialize game components automatically, load data
files or implement all operation classes. Archive tracking and logging are
omitted. These functions make no direct RNG draws. Handler and script effects
can consume RNG.

## Operation messages and saved queues

Use `message_stream::PutInBuffer` and `SetFromBuffer` with a
`unit_operations::Codec` and a `skip_turn::UnitOperation`. The caller
selects the message class before decoding. The 32-bit message type
precedes the unit component ID, runtime slot, directive, flags, optional
parameter body and insertion mode. A request with no parameters has no
placeholder. The append and from-user flags stay local.

`WriteQueue` writes version 1 and the count. Each entry starts with a
handler hash. Version 2 nodes include directive, flags, push turn,
saved activity and saved automation. Older nodes omit the two saved
enums. A parameterless node writes a zero word. `ReadQueue` resolves
each hash against the receiving registry and appends completed entries.
Clear the destination before loading a replacement queue.

Use matching handlers for all entries. A missing handler on write leaves
the count intact but emits no entry. On read the native branch consumes
only the hash, which can misalign the next read. These low-level methods
assume trusted, compatible inputs. Short reads and unsupported parameter
classes throw. The implemented parameters cover locations, unit targets,
build and adjacent improvements, routes, pillage, repair and trade routes.
Definition references travel as hashes. Script variants remain external.

The 28-byte Skip Turn test vector hashes to
`5c262073a0b62b252c10ca562ca765faff535bc0e6bdf78c4f41f331498f288a`,
matching both recorded packets in `evidence/linux/core-component-execute-3.json`.
The test restores a locally encoded Move To queue, decodes Skip Turn and
executes the resulting order. The other stream tests use synthetic data
and the layouts in `linux-unit-wire-operations.md` and
`linux-move-to-native-contract.md`.

## Evidence and checks

The supplied c6-re notes `linux-operation-registry.md`,
`linux-unit-operation-manager.md`, `linux-actions.md` and
`evidence/linux/operation-registry-native-1.json` informed the investigation.
I checked the pinned Linux XP2 module, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`,
including initialization calls at `0x2d77db8` through `0x2d77f11`, the
unsigned definition comparisons and the request, factory and cache methods.
The preview checks use `linux-hold-cycling-scan.md`,
`linux-unit-operation-manager.md` and `linux-script-can-start-boundary.md`.
The cache passes the results pointer at both dispatch sites, `0x280611c`
and `0x280614f`. The export at `0x2c94340` clears the plot argument.
Cycling constructs its map at `0x2da2c1a` and destroys it at `0x2da2c5f`.
Tests of the locking callback, result forwarding and per-slot lifetime
use synthetic providers. On exception the cache unwinds the request at
`0x2806184` without the normal release. The loaded reference recorded 63
active slots in one configuration. These tests cover selected slots.

The archived `skip-turn-state-execute-3.json` capture, SHA-256
`fc6f88d9f33173fdc738dba53423dfe0957dffdfc8c6292c64caa54bda98492f`,
supplies a Move To replacement. The test sets the two observed definition
positions, registers the handlers in reverse order and sends Skip Turn by
hash. The resulting numeric IDs 19 and 36, request flags, nine ordered unit
reports, final activity, automation, timer, movement, formation ID, queue
size, path length and cache location match the archive. Remaining definition
hashes, path contents, turn permission, placement and subscriber inputs are
synthetic. This check covers neither actual network delivery nor notifications,
full state or RNG parity. No original engine ran.

Synthetic tests also exercise rejected requests, ordered destruction,
registration overrides, disabled slots, queue targets and a registered Farm
Pillage. The latter spends movement and updates the map and score while
preserving the supplied gameplay seed and call count. After building the
checks, run `cargo nextest run --locked -E 'test(=unit_operations) | test(=unit_pillage) | test(=builder) | test(=skip_turn)'`.
