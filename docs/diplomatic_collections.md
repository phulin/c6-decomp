# Alliance and emergency modifier collections

The [function records](functions/diplomatic_collections.tsv) cover eleven collection types and alliance reference construction. These use the [roster](roster_collections.md) for live player and object views. The caller resolves alliance wrappers and emergency keys and provides the registry's alliance object factory. Forward `RelationEffects::signal` to `DiplomaticRoster::OnRelationSignal` to update player alliances when the diplomacy state changes.

An alliance reference retains the order of the two players. Player alliance snapshots put the owner first and visit the alive major roster in order. Event references keep the order supplied by the signal. The declaration handler ignores type -1. The end handler forwards it.

Alliance cities and players accept either surviving partner. Alliance units require both player lookups to succeed before enumerating either partner's surviving units. Districts check completion and deletion without a player life check. The training stream captures the original pair and listens to unit creation. Most other alliance collections resolve the current pair when they refresh. The unit collection requests a fresh snapshot for every creation and destruction.

Emergency keys contain the target, type and start turn. Emergency snapshots visit the target first, then the stored member list. Only the unit collection filters dead players. The capital collection takes the first capital flag in city order. City transfers bypass both city callbacks. City and district removals retain their membership checks even after the object is marked for deletion.

Tests use synthetic players, ordered containers, live diplomatic relation changes and the emergency store. No engine comparison was run. Some native calls assume valid player, district owner and emergency handles. The host skips missing records on those invalid paths. An unbound training stream starts with both player IDs set to -1.
