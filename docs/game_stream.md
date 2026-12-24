# Linux XP2 game stream

## Game state

Game v22 reads and writes Map immediately after keyed parameters. Game reset clears the reused river model because its reader appends each river to the existing collection.

Game v22 saves registered Religion v7 between Map and the player manager. It restores the world pantheon selector, faith threshold and ordered religions. Each religion uses the current definition repository for its type, beliefs, buildings and units. Unresolved list entries drop out on load.

Registered National Parks v1, Archaeology v2 and Fallout v4 read into the same managers used by the map and world turn. Parks restore their ordered plot indices and names and rebuild builder tile flags without designation events. Archaeology resolves both era hashes through the active definitions. Fallout restores plot order, reactor ages, accident turns and the damage override. Readers require current nested versions and finish a manager before publishing its rows.

The [plot record checks](functions/game_plot_stream.tsv) use checkpoint 203 owner boundaries. They re-encode 423 bytes at offset 71,573,103, 4,362 at 72,485,525 and 62,980 at 73,219,919. The archive has seven parks, 136 archaeology records and 6,996 inactive fallout plots.

Game v22 writes [GlobalAi v4](functions/global_ai_stream.tsv) after the player manager and before Barbarians. Reading resolves espionage and religious owners against the restored players. The player post-load step attaches managed religious contracts before control post-load.

Registered Great People v5 follows trade and precedes quests. The past timeline preserves recruitment order. The present timeline uses Great Person class hashes to populate the slots prepared by reset. Removed classes still consume their saved entries. Rejections and guarantees follow both timelines. Neither component draws from gameplay RNG during restoration.

Game v22 writes ObjectPairing v1 before DiplomaticRelations, followed by Gossip v3 and NameManager v1. The [linked record checks](functions/game_linked_stream.tsv) exercise the registered owners. Unit destruction, upgrades, placement and upkeep query the same two pairing maps. The stream saves each direction independently, including empty child vectors. Uninitialization clears old keys before a game reload.

Gossip saves typed occurrences, visibility rows and queued copies. The reader reconnects each queued copy to the first occurrence matching its type, turn and viewed player. Unmatched copies drop out. A direct list read appends before matching. Game initialization clears the queue before each reload. NameManager saves only the used names. Initialization builds the unit name parts from the catalog.

The current placement capture has 3,220 pairing bytes at 72,489,887, 508,653 Gossip bytes at 72,688,728 and 6,418 name bytes at 73,197,381. The compact check without the database compares both pairing maps, the name record and the 44,640-byte visibility and queue suffix. It reads all occurrences but lacks their definition hashes.

Stats v4 uses unit and building type hashes from the current definition repository. Eras v30 uses configured era hashes and repository commemoration hashes. Its 64 player slots hold choices, three score generations, two threshold generations and per-player counters. Reload restores the era views in Great People, Techs and Culture without broadcasting a transition. These records require the current nested versions. Invalid player counts and truncated input throw and can leave partial state. An owned game reads and writes its keyed parameters using the ordinary scalar and array variant maps.

The registered Notification manager reads and writes the live lists between deals and Game Summary.

After Techs, an owned game serializes the [typed properties](typed_variant.md) used by Lua and gameplay effects. The writer uses option 1 and resolves names through the default registry shared with Lua. The reader uses option 0, clears the map and registers incoming spellings while preserving the saved numeric keys. It does not issue Lua change reports. Unsupported payloads and short reads can leave partial state.

A bound [VictoryManager](victory.md#game-v22-victory-record) reads and writes
the final Game v22 record after Summary.

## Climate and random events

Game v22 writes the registered Climate and RandomEvents components after Emergencies and before National Parks. The [stream functions](functions/climate_stream.tsv) use the active definition repository for resource, deforestation, random event, named river, named volcano and feature hashes.

Climate v28 restores resource and sequestration rows, climate counters, two 64-player emissions vectors and ordered weather histories. PostUnserialize rebuilds active lists and drought yield indices at the loaded game turn and clears the four usage totals. RandomEvents v8 reads eight raw fixed-point values, the v4 event history, four more fixed-point values and the signed realism override. The reader recompiles the live choices with the raw override, including -1. The climate model uses effective realism. Recompilation replaces the saved chance counters without drawing from the gameplay RNG. The stream rejects other record versions and mismatched emissions vector lengths. Short input can leave partial mutations.

The boundary was located using the climate version, nested resource rows, emission counts and following National Parks version.

## Diplomatic relations

[DiplomaticRelations v16](functions/game_diplomatic_relations_stream.tsv) follows ObjectPairing and precedes Gossip. ObjectPairing owns separate component parent and child maps. The diplomacy record restores fourteen reverse triangular vectors, the allied visibility option and the grievance log. Each pair retains both words, including the independent grievance-holder turn and the amount stored in the alliance modifier's turn field. Technology and alliance hashes resolve to collection indices. War hashes resolve to the matching definition's hash. Missing definitions yield -1.

## Secret Societies and Heroes

Registered Secret Societies v1 and Heroes v3 follow Fallout and precede Economy. Each society stores a type hash, level, founding turn and plot, then separate ordered lists of members and aware players. Duplicate entries survive reload. Heroes stores claimant IDs and validity flags in two arrays keyed by hero class hash. Reset sizes the arrays before reading. An unknown hash consumes its value without updating a destination. Post-load rebuilds validity before validating player discovery orders. The manager records leave player-owned discoveries and personal claim histories to the player stream.

Game v22 follows Heroes with [Economy v2](functions/economic_stream.tsv), [Culture v6](functions/research_stream.tsv) and [Techs v3](functions/technology.tsv). Economy saves counts and summaries in resource order. Industry and corporation types use the builder’s resource hashes. Culture reads Great Works into the shared store using the current context’s definition repository. Post-load rebuilds a graph if its nodes or iteration list are empty, checking Techs before Culture.

The GameEffects v4 marker follows.

## Restore order

Context rejects an outer version above 5, a newer major or a mismatched nonempty GUID with result 2 before resetting gameplay. The typed map reader consumes unrelated entries and uses the existing variant conversions for version fields. The Linux host parser at `0x3c3c3fb` accepts spaces, opening braces and hyphens between GUID fields. Its wrapper at `0x3c3c68f` returns the empty GUID on failure. Interrupted reads retain the loading flag and prior mutations.

The reader consumes both marker strings without checking their contents.

The Game reader requires signed version 22 before resetting gameplay. The native reader resets first at `0x2d7aab7` and reads the version at `0x2d7aac4`. Failures after reset may leave partial state. Reset tears down the previous game when initialized and calls ordinary game initialization. The [owned game](game_components.md) sets the auto-player flag in its constructor and during shutdown. New-game research generation and seed selection are separate paths.

Rules and processor state precede the game turn, limit and saved local player. The reader installs this local ID before reading the map and players, then recalculates outgoing visibility. The gameplay random record follows Free Cities and precedes trade. It preserves the destination lock count. The game pause byte is assigned without a change report. The reader waits for external jobs before game effects.

The second local-player selection sees the restored roster. Working plots regain yield effects before valid domains, canals and bridges. Research checks technologies before civics. Missing graphs can draw from the restored gameplay stream. Historical players restore their unit and city state before rules, barbarians and victory registration. Missing leaders cause city removal and defeat. Global AI lifecycle and processor reconciliation finish the Game record. Context then reads the trailers, starts existing-game services and resets the index version.

## Evidence

The local research notes `linux-context-versions.md`, `linux-game-header-versions.md` and `linux-game-random-wire.md` identify the record boundaries. [Function records](functions/game_stream.tsv) separate reconstructed calls from missing behavior.

The Context 5, Game 22 archive beginning with SHA-256 `ff31f4c543e0` matched all 1,876 re-encoded prefix bytes.

A registered feature roundtrip checks the volcano and ice records consumed by random events and climate.

Player zero has 35 formations, 11 cities and 36 units. [Control](functions/control_stream.tsv) restores 39 controllers and 59 contracts. [InfluenceMap and Planning](functions/planner_movement.tsv) follow, with 6,996 signed influence cells and an empty religious layer. City-state post-load resolves player 21's working and queued handles to request 55710. With an independent seed of 1, the computed Neighborhood choice for player 19 uses one tie draw while player 21 uses none. These probes exercise restored scores without issuing orders.

The reader restores GlobalAi, 197 barbarian tribes and 55 Free Cities records before the synchronized random state at offset 71,027,778. The two NPC owners share unit views with their AI controllers. After writing, the computed next step of route 1859 reaches plot 5670. The map generator stays unchanged.

After Great People the stream uses all 20 registered managers from Quests through Techs, then reads the empty Game property map and pause byte. The Quest manager registers its parameter readers in active catalog order. Congress retains all 44 emergencies. The research graphs contain 61 civics and 75 technologies while the derived Analysis graphs remain empty.

The isolated AI fixup replays saved active strategies. The fixups preserve everything from Trade through pause and both RNGs.

Alongside the invitee flags, the comparison with the native reload (`85d8`) normalizes 1,067 noncanonical `HasDistrict` bytes and 60 noncanonical `m_evaluateWonders` bytes on unmapped plots. All bytes outside Trade match the first write.

XP2 writes one byte per bool. Its constructors at `0x1fd5890` and `0x1fd58e0` skip those fields at object offsets `0x51` and `0x6c`. The C++ reader converts unsigned bytes to valid bool values. Plot execution recomputes district presence at `0x1fd4043` or `0x1fd404b` before using it. Unmapped plot rows do not evaluate wonders.

The [Religion and Great People checks](functions/game_people_religion_stream.tsv) compare the 497 bytes at offset 4,695,864 and the 4,761 bytes at offset 71,497,442. The records contain seven religions, 159 past recruits and nine empty present slots.

The current capture also checks the 1,840 Stats bytes at offset 71,573,526 and 46,358 Eras bytes at offset 72,439,167 on either side of History. See the [function records](functions/game_stats_eras_stream.tsv).

The [Secret Societies and Heroes checks](functions/game_heroes_societies_stream.tsv) compare 8 and 12 bytes respectively at offset 73,282,899 in the current archive. Both managers have empty collections in that capture.

Both archives contain a 16-byte VictoryManager v3 record with no winner and no saved progress.
