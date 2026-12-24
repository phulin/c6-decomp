# City-state requirements

These [native routines](functions/envoy_requirements.tsv) use the player interfaces and diplomatic events described in [diplomatic requirements](relation_requirements.md).

* Received tokens include virtual contributions. A grant by a different sender can still trigger a refresh for the same recipient.
* A non-major subject can never be suzerain. A missing suzerain on a valid city-state returns the ordinary unmet state. Two players can share suzerainty through a symmetric relationship. The relationship records the turn on each write, even if its value stays the same.
* The leader-type check considers living minors whose direct suzerain is the subject. It uses the inherited leader reference and tests the threshold inside that branch. Even a zero threshold needs a qualifying minor.
* A change to another player's count is ignored.

## Competition and involvement

The noncompeting check instead scans all living players except majors and barbarians, including Free Cities. Any nonzero context count paired with a positive subject count fails it. Both checks refresh only when the subject sends the tokens.

War counts on either side, excluding majors, barbarians and Free Cities. A city with a different original owner counts unless that owner is major or barbarian. The suzerain scan excludes those same two kinds among living players. Either party to a war or peace event can trigger a refresh. Only the sender matters for envoy events.
