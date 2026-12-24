# Archaeological sites and artifact extraction

The [site and extraction records](functions/archaeology.tsv) and [unit records](functions/archaeology_home.tsv) cover 76 implemented addresses. Evidence comes from the pinned Linux XP2 build 15296837 disassembly and local inventory. The Linux research in `c6-re/docs/linux-unit-wire-contracts.md` identifies unit archaeology version 4. I found no matching action capture.

## Site placement

Tracking allocates 64 counters and zeroes them each pass. Initialization and shutdown reset the records and generation flags only. `DoTurn` at `0x295f010` returns immediately. Each multiplies its configured sites per civilization by the number of ever-alive majors. `GenerateAntiquitySites` at `0x295f060` marks each domain generated once, even if its resource definition is missing. `Reset` clears the records and those flags. It leaves existing map deposits alone.

* Land uses four moment types and sea uses one. An eligible action plot gets 100 times the normal priority. Otherwise the manager checks all six neighbors in direction order at 50 times priority. Every candidate excludes itself and its neighbors for the rest of that pass.
* If the history pass falls short, the manager scans the whole map in plot order. Base priority adds terrain, feature and plot index modulo ten. A missing route doubles the value. Unowned land or water triples it, major ownership doubles it, and an empty plot doubles it again. A missing terrain yields zero.
* The manager counts historical participants among selected candidates before assigning fallback participants. Both loops test the limit after the first entry, so a zero limit can still produce one historical site. `GetBestFakePlayer` minimizes distance from the starting plot plus twice that player's usage, in ever-alive roster order. The second selection excludes the first player. Each fallback requires two participants and a positive chronology for the first player. For chronology N, `GetRandomEra` samples one entry from an array containing N + 1 copies of zero down to two copies of N − 1. Both participants use this same draw. An empty era pool raises an error because XP2 reads an unchecked element there.
* `RecordSite` caps both era indices, appends the record and sets one unit of the resource. Historical sites consume no placement RNG. `CreateCustomAntiquitySite` at `0x295f680` uses the supplied player's current era and chooses the resource by water status. It bypasses ordinary candidate screening and leaves the second participant unset.

## Home buildings and activation plots

When the game has a registered unit manager, training subscribes each archaeologist to the shared building destruction signal. The manager must outlive the subscription. Reset and roster release disconnect it.

Removing a building through `GameCore::City::Buildings::RemoveBuilding` emits `building_destroyed` before clearing its location. The listener at `0x2c120f0` compares the current owner, full home city ID and building type. On a match, the [unit manager](unit_lifetime.md) unlinks the unit and requests delayed destruction. The final two event arguments have no effect.

`GetActivationPlots` at `0x2c121d0` searches revealed plots in map order for range −1 or from the center out in rings for a local range. The search needs the owner's visibility and placement queries. `GetExtractArtifact` checks placement before the extraction flag and site resource. It allows a pending choice, which the operation handler checks separately.

## Operation

When the unit registry receives a harvest world with a game registry, it resolves the registered archaeology component. The handler uses hash `0x5c533acc` and the definition's collection index. The [unit registry](unit_operations.md) builds the request through the inherited argument reader. Flags and directive survive, with no parameter object or target.

At `0x2d9d8b0` both visibility modes check the unit definition's extraction flag and require a negative artifact record index. Only a Shipwreck needs the unit's sea flag. The effect reads the resolved boolean `Extract`, defaulting to false. Removing the effect writes its inverse. Movement, available museum slots and the choosing flag are absent from this handler's admission checks.

Execution at `0x2d9d990` uses the unit's current plot. An owner observer or observer 1000 receives the coordinate report before the start event. If the local player can see the unit, event `0x981a9186` with subtype `0x438e7ea2` follows. The handler then calls [resource removal](harvest.md), stores the first matching record index, marks the unit as choosing and sends notification `0x6819cf98`. It then selects a Great Work type and creates a work credited to the record's first player. In another player's territory, peace triggers an incursion followed by a promise update for `0x1347b09f`. The unit change event precedes the extraction signal and movement exhaustion. The queue removes the node and leaves the action flag untouched.

A missing record or eligible type still consumes the deposit and leaves the choice pending. No work is created and no extraction signal fires. A missing work index cannot address the Great Work list.

## Selection and player choice

`AssignArtifactType` at `0x295f870` requires a record before reading plot property `0x311d2410`. An override resolving by index or hash bypasses filtering and RNG. Otherwise the earlier chronology wins, with the second era winning ties. An unavailable era uses the era count minus one for comparison. The chosen era ID then filters artifact definitions with a resolved era. The game counts existing copies globally and draws uniformly from the least frequent types in collection order. The candidate count narrows to 16 bits. A single candidate still consumes one gameplay draw. An empty list consumes none.

Bind `World::work_definitions` to a stable Great Work catalog with its sorted hash view to use the XP2 object hash converter and live era references. The work's creation turn comes from the running game.

Each starting unit owns its archaeology component. Initialization resets the home, pending artifact and work IDs to their sentinels, clears both flags and detaches the home callback. [Training](training.md) sets the home fields on that same component. Both choice and retirement scan the current player roster in recycled slot order. The external choice changes the first choosing unit's work provenance, then the existing player operation places the work, clears the pending indices and checks for retirement when the home building fills.

The resource, visibility, movement and lifetime paths inherit their existing limitations.
