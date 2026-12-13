# Modifier collections for players and their objects

The [function records](functions/roster_collections.tsv) cover the Linux XP2 type names, item queries, initialization and event handlers. The disassembly distinguishes initial enumeration from item events. Each roster keeps the order of the native player and object containers. The caller resolves player and city interfaces, supplies modifier registry wrappers for live objects and forwards events synchronously. `Roster::Factory` connects a resolved collection name and type hash to the existing modifier factory. Keep the roster and its views alive while a collection is subscribed.

* Global and player unit queries omit units in delayed death. Their creation and destruction events still forward those units. A change of suzerain enumerates the minor's surviving units in order. The fourth influence token argument carries the previous suzerain.
* Player cities omit cities in delayed death on creation. The global event forwards every created city. The capital collection requests a new snapshot after a matching capital change or a city loss outside a transfer.
* District snapshots and construction events require completion and reject pending deletion. Removal checks the owning player or full city key even when the district is already marked for deletion.
* The owner city retains the resolved wrapper. The city training stream resolves the city again and compares the instance pointer. The player training stream checks the source city's owner. Neither training stream nor the built-city stream supplies a snapshot.

The tests use synthetic ordered rosters and signal delivery. No engine comparison was run. Invalid handles and absent object interfaces are tested separately. For a built-city stream constructed without a player interface, the host starts the cached player ID at -1. The native initialization path leaves that field unchanged. Reinitializing a collection disconnects its previous signal handlers.

For `COLLECTION_UNIT_NEAREST_OWNER_CITY`, bind `nearest_owner_city` to the
[existing village query](functions/village.tsv) and resolve its result to the
city wrapper. Both city creation and destruction cause a fresh lookup for
the owning player. The village test exercises unit location changes and an
invalid plot through the same collection instance.
