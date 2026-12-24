# Modifier collections for players and their objects

The [function records](functions/roster_collections.tsv) cover the Linux XP2 type names, item queries, initialization and event handlers. The disassembly distinguishes initial enumeration from item events. Each roster keeps the order of the native player and object containers.

* Global and player unit queries omit units in delayed death. Their creation and destruction events still forward those units. A change of suzerain enumerates the minor's surviving units in order. The fourth influence token argument carries the previous suzerain.
* Player cities omit cities in delayed death on creation. The global event forwards every created city. The capital collection requests a new snapshot after a matching capital change or a city loss outside a transfer.
* District snapshots and construction events require completion and reject pending deletion. Removal checks the owning player or full city key even when the district is already marked for deletion.
* The owner city retains the resolved wrapper. The city training stream resolves the city again and compares the instance pointer. The player training stream checks the source city's owner.

## Victory collections

* `MajorTeams` adds a pooled team object for every living major, sorts
  the entire output and removes duplicates. The native insertion sort
  at `0x245e9d0` compares stored pointers, so the order depends on allocation.
  Only major player events invalidate the snapshot.
* `TeamPlayers` resolves the owner's team interface at each query and
  appends living members, including minors. A missing interface adds
  nothing. Every player event invalidates the snapshot.
* `MajorOpposingPlayers` requires a team interface during initialization
  and caches the returned team ID. Its snapshot checks current life.
  Its item events check major status and team even when a player is dead.

Culture and religion test whether any teammate
passes a requirement over all opposing major players. Technology also
queries team members.

## Live team and capture collections

* `AllTeams` walks living players in manager order. XP2 calls unique without
  sorting, so a team can appear again after an intervening team.
* `MajorOpposingTeams` caches the owner's team, sorts and deduplicates the
  entire output, and invalidates only for major opponents.
* `AllCapturedCities` streams every conquest. `PlayerCapturedCities` filters
  by current owner and excludes Free Cities as the prior owner. Occupation
  and last occupation remove the same subject under those filters.
* `TeamCapturedCities` checks the current owner's team against **zero** even
  for a nonzero collection owner. The factory at `0x2465dd0` calls
  `allocate_shared` at `0x2466110`. Its zero store at `0x246617e` covers
  the team field at object offset `0x58` after the control block. Neither
  the constructor nor initialization writes the field. The player stream
  likewise starts at zero and updates its ID only with a player interface.

Run `python3 tools/team_collection_assembly.py` after configuring CMake to
check the pinned DWARF, factory and lifetime instructions, destructor slots
and Clang callers.
The roster factory creates fresh collections and does not model XP2's weak
collection cache. They establish event delivery through the transfer
path, without a native outcome comparison or evidence of active stock rules
selecting the team capture collection.
