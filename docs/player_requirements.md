# Player requirements

## Research

Civic acquisition can subscribe using an interface ID alone. Progress uses the cached owner and walks prerequisite references from the definition collection even if the current game shuffled the tree. A visited set counts each node once. The routine adds the whole progress of each node separately and uses the player's current cost for that node.

The research differential counts completed technologies and civics without repeats. Two empty trees fail even at a zero threshold. A positive threshold requires the subject to lead the context player by at least that many completions. A negative threshold requires the context player to lead by its magnitude. At zero the context player may tie or lead.

## Event filters

* A project completion must match both the cached player and project. Missing project definitions yield `NeverMet`.
* The city count uses context statistics. Founding refreshes for the context owner, destruction for the subject owner. Both occupation signals require the context to match the player argument and the subject to match either that argument or the city's owner.
* Building completion checks the low byte of the integer argument before forwarding the event. The owner alone then determines whether the leaf refreshes. District counts exclude incomplete and pillaged districts.
* Either player's age change can refresh the subject's age. Government changes use the two interface IDs. An unset government on both sides compares equal. The human check is ephemeral and reads configuration again on a matching connection change.

## Evidence

No automatic global dispatch or stock argument loader is implied.

## Game and configuration checks

Each callback
invalidates only on a qualifying destination, so a later nonqualifying
transition can leave a cached success even when a fresh test would fail.

The level check hashes the two arguments independently. An empty
argument leaves that side unrestricted. Map feature presence is captured at
initialization, including the final plot in the map.

At `0x2380340` both trait collection return values are discarded and the
player test returns NotMet. The game test at `0x23b5630` accepts the first
match on a living major. Both initializers retain a pointer into temporary
string storage in XP2.
