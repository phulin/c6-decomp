# Unit operation registration and requests

[Function records](functions/unit_operations.tsv) cover the shared part of
the Linux XP2 operation manager and the path to [queue execution](skip_turn.md).
The registry owns one handler per loaded definition slot. The unit owns
its queue and retains shared parameter objects across request copies.

## Connecting a game

1. Reset
   does nothing. Resize appends null slots and preserves existing entries.
2. Move To,
   [Embark and Disembark](movement_operations.md), Skip Turn and Sleep need
   no additional worlds. Route To and Retrain also register and reject admission.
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

## XP2 registration order

The 70 calls between `0x2d77db8` and `0x2d77f11` cover 66 hashes.
The later Remove Feature, Coastal Raid, Pillage and Spread Religion
registrations replace earlier handlers in that order. A factory receives
the hash and a flag for these four replacement calls. It runs before
definition lookup, while the old handler is still owned by the registry.
A mismatched hash is an error. Registration failure for a missing definition
leaves subsequent registrations in place.

Bind `Worlds::disasters` to the [Apocalypse operations](functions/apocalypse.tsv)
with the damage and volcano managers for the same map and the XP2 unit
and operation rows. The stock mode starts Sacrifice Unit disabled.

A null factory result during XP2 startup installs a handler
that retains the ID, rejects requests and throws on parameter creation.

The call count agrees with `c6-re/docs/linux-operation-registry.md`.

## Behavior

* Missing definitions destroy the incoming handler. The shared lookup is at `0x2da1720`.
* Definition lookup tests the unsigned value against the collection count
  before searching a hash-sorted index. Handler lookup instead treats values
  below 2048 as indices. The local loader limits the collection to 2048 rows. Out-of-range handler indices return null
  where native lookup is unchecked. GetHandlerHash passes hash values through,
  returns zero for out-of-bounds indices and throws on empty in-range slots
  where XP2 dereferences null.
* MakeRequest writes the resolved ID even on failure. A missing hash yields
  -1 and leaves the rest of the output unchanged.
  Arguments contain already-converted 32-bit scalar values. Missing either
  coordinate invalidates both. The improvement key resolves through the
  plot-yield definition collection separately from the modifier bits.
* Preview accepts owners 0 through 63, looks up the live actor, makes a
  request and forwards a resolved plot or null for the current plot.
  Request independently checks the cached active turn and broadcasts only
  after successful conversion. It performs no unit or legality lookup.
  Both request flags default to false. Delivery uses the existing Add path,
  followed by pending diplomacy and blocking even on rejected activation.
* GetTargetPlot scans the queue backwards for the first resolved target and
  falls back to the unit plot. HoldCycling walks registered handlers in slot
  order and stops on the first enabled hold definition whose parameter-free
  CanStart succeeds. Each attempt passes a fresh empty results map, no plot
  and visibility false. The manager checks interruption, disabled operations and
  scripts before resolving the current plot.

Make Trade Route reads the query mode from
the scalar map. Automate Explore writes the first failure reason with any
improvement argument. Queue activation passes null. The map supports these
decoded values only.

The registry does not initialize game components automatically, load data
files or implement all operation classes. Handler and script effects
can consume RNG.

## Operation messages and saved queues

The 32-bit message type
precedes the unit component ID, runtime slot, directive, flags, optional
parameter body and insertion mode. The append and from-user flags stay local.

Each entry starts with a
handler hash. Version 2 nodes include directive, flags, push turn,
saved activity and saved automation. Older nodes omit the two saved
enums. A parameterless node writes a zero word.

A missing handler on write leaves
the count intact but emits no entry. On read the native branch consumes
only the hash, which can misalign the next read. These low-level methods
assume trusted, compatible inputs. Short reads and unsupported parameter
classes throw. The implemented parameters cover locations, unit targets,
build and adjacent improvements, routes, pillage, repair and trade routes.
Definition references travel as hashes.

The 28-byte Skip Turn test vector hashes to
`5c262073a0b62b252c10ca562ca765faff535bc0e6bdf78c4f41f331498f288a`,
matching both recorded packets in `evidence/linux/core-component-execute-3.json`.

## Evidence

I checked the pinned Linux XP2 module, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`,
including initialization calls at `0x2d77db8` through `0x2d77f11`, the
unsigned definition comparisons and the request, factory and cache methods.
The cache passes the results pointer at both dispatch sites, `0x280611c`
and `0x280614f`. The export at `0x2c94340` clears the plot argument.
Cycling constructs its map at `0x2da2c1a` and destroys it at `0x2da2c5f`. On exception the cache unwinds the request at
`0x2806184` without the normal release. The loaded reference recorded 63
active slots in one configuration.
