# Resource requirements

The [direct tests](../tests/GameEffects/Requirements/Resource.cpp) use synthetic stocks and real plot, growth and visibility routines. The [address records](functions/resource_requirements.tsv) follow the supplied Linux symbol tables and pinned XP2 disassembly. There was no new original-engine comparison.

Bind the player interfaces, ordered city areas, stock and plot definitions. Forward changes after updating the underlying state. The signal adapters omit unused payloads such as the improvement initialization arguments and deal item contents.

* Ownership uses the context player's owned amount after reservations. Imports do not count.
* Visibility reads the context player's unlocks and the resource visibility rules.
* Improvement scans each context city for a working plot with a visible resource and an unpillaged improvement. It does not require a positive stock balance.
* A desired luxury has exactly zero available copies for the context player and a positive amount for the subject. Availability includes imports and subtracts reservations. A negative context balance fails.

Stock and visibility changes must match the player object and resource type. The luxury check instead listens to improvement construction, destruction, pillage, repair, conquest and deal changes. It refreshes for either player. The conquest handler reads the center plot's owner.
