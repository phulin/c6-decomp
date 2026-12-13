# Trade route modifier collections

The [collection records](functions/trade_collections.tsv) cover the alliance and emergency handlers. The [trade records](functions/trade.tsv) include the route accessors and the city, graph and manager iterators used by the snapshots.

Both collections visit active outgoing routes before potential routes. Alliance snapshots require both partners to be alive and use the order of the alliance reference. Emergency snapshots require a target ID and visit the target before members. Both filter temporary routes by origin. The emergency callbacks for additions and removals also accept a matching destination. Clearing potential routes invalidates the entire collection.

The host provides the object registry and forwards the trade manager's started, ended, preview and finalizing callbacks to the corresponding roster signals with origin and destination keys. Forward the global clear event separately. Active snapshots resolve a route object by reference. Event handlers resolve wrappers from the two city keys, so a removal can still resolve an object after its graph edge was deactivated.

The tests use the simulator's trade graph, temporary route list, diplomatic roster and emergency store with synthetic inputs. City adjacency follows the supplied edge order. The original hash map's bucket order is unverified. The graph models only city vertices. No engine comparison was run.
