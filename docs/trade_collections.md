# Trade route modifier collections

The [collection records](functions/trade_collections.tsv) cover the alliance and emergency handlers. The [trade records](functions/trade.tsv) include the route accessors and the city, graph and manager iterators used by the snapshots.

Both collections visit active outgoing routes before potential routes. Alliance snapshots require both partners to be alive and use the order of the alliance reference. Emergency snapshots require a target ID and visit the target before members. Both filter temporary routes by origin. Clearing potential routes invalidates the entire collection.

Active snapshots resolve a route object by reference. Event handlers resolve wrappers from the two city keys, so a removal can still resolve an object after its graph edge was deactivated.
