# City-state requirements

These [native routines](functions/envoy_requirements.tsv) use the player interfaces and diplomatic events described in [diplomatic requirements](relation_requirements.md). The [tests](../tests/envoy_requirements.cpp) use synthetic envoy players, relations, leader definitions and observed war counts. The supplied Linux XP2 symbol tables locate the entry points and pinned disassembly supplies the conditions and signal arguments. No new engine comparison was run.

* The token check compares the context city's received count for the subject with a signed minimum. Received tokens include virtual contributions. A grant by a different sender can still trigger a refresh for the same recipient.
* A non-major subject can never be suzerain. A missing suzerain on a valid city-state returns the ordinary unmet state. Two players can share suzerainty through a symmetric relationship. The relationship records the turn on each write, even if its value stays the same.
* The leader-type check considers living minors whose direct suzerain is the subject. It uses the inherited leader reference and tests the threshold inside that branch. Even a zero threshold needs a qualifying minor.
* The unique bonus check reads the current disable count. A change to another player's count is ignored.
* The protector check uses the context player's observed wars for the subject, rejects self, and supports independently disabled inclusive bounds.

Bind player statistics, the live minor roster and the lookup from configured leader hash to inherited leader index. Forward the game-level envoy and unique-bonus signals after the relevant writes. Alliance signals use the same shared event source as other diplomatic leaves. Logging for changes to shared suzerainty is omitted.
