# City-state requirements

These [native routines](functions/envoy_requirements.tsv) use the player interfaces and diplomatic events described in [diplomatic requirements](relation_requirements.md). The [tests](../tests/GameEffects/Requirements/Envoy.cpp) use synthetic envoy players, relations, leader definitions and observed war counts. The supplied Linux XP2 symbol tables locate the entry points and pinned disassembly supplies the conditions and signal arguments. No new engine comparison was run.

* The token check compares the context city's received count for the subject with a signed minimum. Received tokens include virtual contributions. A grant by a different sender can still trigger a refresh for the same recipient.
* A non-major subject can never be suzerain. A missing suzerain on a valid city-state returns the ordinary unmet state. Two players can share suzerainty through a symmetric relationship. The relationship records the turn on each write, even if its value stays the same.
* The leader-type check considers living minors whose direct suzerain is the subject. It uses the inherited leader reference and tests the threshold inside that branch. Even a zero threshold needs a qualifying minor.
* The unique bonus check reads the current disable count. A change to another player's count is ignored.
* The protector check uses the context player's observed wars for the subject, rejects self, and supports independently disabled inclusive bounds.

Bind player statistics, the live minor roster and the lookup from configured leader hash to inherited leader index. Forward the game-level envoy and unique-bonus signals after the relevant writes. Alliance signals use the same shared event source as other diplomatic leaves. Logging for changes to shared suzerainty is omitted.

## Competition and involvement

The competing check skips the context's own row and compares the subject's tokens in each living minor against the context's nonzero count times `PercentCompeting`, divided by 100. It uses the signed whole part of the Q8 argument, wraps the product to 32 bits and requires a strict excess. The noncompeting check instead scans all living players except majors and barbarians, including Free Cities. Any nonzero context count paired with a positive subject count fails it. Both checks refresh only when the subject sends the tokens.

The two involvement checks test war, captured cities, then suzerainty. War counts on either side, excluding majors, barbarians and Free Cities. For captured cities, bind the subject's live city collection and roster through `DiplomaticRelations::sources`. Keep the original owner's civilization kind even for eliminated players. A city with a different original owner counts unless that owner is major or barbarian. The suzerain scan excludes those same two kinds among living players. Either party to a war or peace event can trigger a refresh. Only the sender matters for envoy events.

The fixture uses `EnvoyOrders::alive` in player order and the minor subset in that same order. Supply valid context and subject objects and current relation, envoy and city records. An absent city collection represents an empty empire.
