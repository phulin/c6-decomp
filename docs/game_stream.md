# Linux XP2 game stream

`Simulation::Initialization::GameStream` binds the [initializer](initialization.md), [turn processor](turn.md), pause state and [deals](deals.md) to the same gameplay state. Its stream operators cover the Game v22 record. `GameCore::Context::Instance` supplies the outer Context v5 record, metadata, index version and startup sequence. These are inner GameCore streams. The complete save container and the CLI snapshot format have separate owners.

## Bindings

For a game with a live map, bind `GameStream::map_stream` to a [Map stream](map_stream.md) for that same instance. Game v22 reads and writes Map immediately after keyed parameters. A missing or mismatched binding throws at the map boundary. Standalone hosts without a map can delegate the record. Game reset clears the reused river model because its reader appends each river to the existing collection.

Game v22 saves registered Religion v7 between Map and the player manager. It restores the world pantheon selector, faith threshold and ordered religions. Each religion uses the current definition repository for its type, beliefs, buildings and units. Unresolved list entries drop out on load.

Registered National Parks v1, Archaeology v2 and Fallout v4 read into the same managers used by the map and world turn. Parks restore their ordered plot indices and names and rebuild builder tile flags without designation events. Archaeology resolves both era hashes through the active definitions. Fallout restores plot order, reactor ages, accident turns and the damage override. Readers require current nested versions and finish a manager before publishing its rows. A later failure still leaves earlier Game records applied.

The [plot record checks](functions/game_plot_stream.tsv) use checkpoint 203 owner boundaries. They re-encode 423 bytes at offset 71,573,103, 4,362 at 72,485,525 and 62,980 at 73,219,919. The archive has seven parks, 136 archaeology records and 6,996 inactive fallout plots. A synthetic reload covers reactor records, active fallout and subsequent turn updates.

Game v22 writes [GlobalAi v4](functions/global_ai_stream.tsv) after the player manager and before Barbarians. Bind the active game’s GlobalAi and use a context with the same initializer and current definition repository. Without that binding, the host supplies the record and post-load hook. Reading resolves espionage and religious owners against the restored players. The player post-load step attaches managed religious contracts before control post-load. The later global hook is empty.

Registered Great People v5 follows trade and precedes quests. The past timeline preserves recruitment order. The present timeline uses Great Person class hashes to populate the slots prepared by reset. Removed classes still consume their saved entries. Rejections and guarantees follow both timelines. Neither component draws from gameplay RNG during restoration.

Game v22 writes ObjectPairing v1 before DiplomaticRelations, followed by Gossip v3 and NameManager v1. The [linked record checks](functions/game_linked_stream.tsv) exercise the registered owners. Unit destruction, upgrades, placement and upkeep query the same two pairing maps. The stream saves each direction independently, including empty child vectors. Uninitialization clears old keys before a game reload.

Gossip saves typed occurrences, visibility rows and queued copies. The reader reconnects each queued copy to the first occurrence matching its type, turn and viewed player. Unmatched copies drop out. A direct list read appends before matching. Game initialization clears the queue before each reload. The constructor supplies the 62 native factories. Per-kind signal callbacks and nonempty queue delivery remain pending. NameManager saves only the used names. Initialization builds the unit name parts from the catalog.

The current placement capture has 3,220 pairing bytes at 72,489,887, 508,653 Gossip bytes at 72,688,728 and 6,418 name bytes at 73,197,381. With the gameplay database, the archive check compares all three records, including 17,451 typed occurrences and 1,594 visibility rows. The compact check without the database compares both pairing maps, the name record and the 44,640-byte visibility and queue suffix. It reads all occurrences but lacks their definition hashes.

GameStream serializes each registered Stats, [History](history_stream.md) and Eras component in that order. Absent components delegate their records to the host. Stats v4 uses unit and building type hashes from the current definition repository. Eras v30 uses configured era hashes and repository commemoration hashes. Its 64 player slots hold choices, three score generations, two threshold generations and per-player counters. Reload restores the era views in Great People, Techs and Culture without broadcasting a transition. These records require the current nested versions. Invalid player counts and truncated input throw and can leave partial state. The host implements `read` and `write` for each delegated `GameRecord`, using the supplied stream. These callbacks have no added length or framing. They include the campaign managers and effects. An owned game reads and writes its keyed parameters using the ordinary scalar and array variant maps. Standalone initializers delegate both keyed parameters and dynamic properties.

The registered Notification manager reads and writes the live lists between deals and Game Summary. Only games without that manager delegate notifications to the host. The `--notifications` check restores 12 prompts and matches all 4,709 re-encoded bytes in the captured interval [76,400,871, 76,405,580).

After Techs, an owned game serializes the [typed properties](typed_variant.md) used by Lua and gameplay effects. The writer uses option 1 and resolves names through the default registry shared with Lua. The reader uses option 0, clears the map and registers incoming spellings while preserving the saved numeric keys. It does not issue Lua change reports. Unsupported payloads and short reads can leave partial state. Synthetic checks cover nested Lua tables and combat strength scaling after reload.

A bound [VictoryManager](victory.md#game-v22-victory-record) reads and writes
the final Game v22 record after Summary. Supply matching victory definitions
in the current context. Without a bound manager the host owns that record.

Bind `GameStream::players` to a [PlayerManagerStream](../include/Serialization/PlayerManagerStream.hpp) with the same configuration as the game. The manager handles allocation order and player IDs. Each initialized slot supplies live formations, village counts, bonuses and registered Congress. The host binds additional [PlayerRecords](../include/Serialization/PlayerStream.hpp) on each visit, including city and unit rosters for historical players. Its remaining callbacks handle individual `PlayerPart` records. A standalone initializer without a registered player manager needs a bonus owner for each player.

Supply a shared `Step::deals` initialization hook and bind message receivers after message initialization. The game stream handles active deal records itself. The host owns script startup and the remaining lifecycle hooks in `RestoreStep`. Bind the external leader lookup for each living player and an elimination world if a leader can be missing.

## Climate and random events

Game v22 writes the registered Climate and RandomEvents components after Emergencies and before National Parks. A missing component leaves that section with the host. The [stream functions](functions/climate_stream.tsv) use the active definition repository for resource, deforestation, random event, named river, named volcano and feature hashes. Supply the matching gameplay rules and bind the weather context to both managers for continuation.

Climate v28 restores resource and sequestration rows, climate counters, two 64-player emissions vectors and ordered weather histories. PostUnserialize rebuilds active lists and drought yield indices at the loaded game turn and clears the four usage totals. RandomEvents v8 reads eight raw fixed-point values, the v4 event history, four more fixed-point values and the signed realism override. The reader recompiles the live choices with the raw override, including -1. The climate model uses effective realism. Recompilation replaces the saved chance counters without drawing from the gameplay RNG. The stream rejects other record versions and mismatched emissions vector lengths. Short input can leave partial mutations.

The optional current capture check below also compares 43,074 bytes from offset 71,530,029 through the end of RandomEvents at 71,573,103. The boundary was located using the climate version, nested resource rows, emission counts and following National Parks version. The compact test catalog resolves the observed hashes for 20 resource rows, 95 storms and 329 historical events. This comparison checks isolated records. The registered game roundtrip, droughts, one-offs, carbon sequestration, malformed records and resumed turn use synthetic inputs.

## Diplomatic relations

[DiplomaticRelations v16](functions/game_diplomatic_relations_stream.tsv) follows ObjectPairing and precedes Gossip. ObjectPairing owns separate component parent and child maps. The diplomacy record restores fourteen reverse triangular vectors, the allied visibility option and the grievance log. Each pair retains both words, including the independent grievance-holder turn and the amount stored in the alliance modifier's turn field. Technology and alliance hashes resolve to collection indices. War hashes resolve to the matching definition's hash. Missing definitions yield -1.

Bind the active definition repository and the player diplomacy views before loading. The reader replaces the game tables after validating their shapes and reading the log, then refreshes contact, war and alliance flags on bound players without firing diplomacy events. Synthetic checks include repeated and malformed loads, reordered and missing definitions, and peace with a city-state after its suzerain makes peace.

## Secret Societies and Heroes

Registered Secret Societies v1 and Heroes v3 follow Fallout and precede Economy. Each society stores a type hash, level, founding turn and plot, then separate ordered lists of members and aware players. Duplicate entries survive reload. Heroes stores claimant IDs and validity flags in two arrays keyed by hero class hash. Reset sizes the arrays before reading. An unknown hash consumes its value without updating a destination. Post-load rebuilds validity before validating player discovery orders. The manager records leave player-owned discoveries and personal claim histories to the player stream.

Game v22 follows Heroes with [Economy v2](functions/economic_stream.tsv), [Culture v6](functions/research_stream.tsv) and [Techs v3](functions/technology.tsv). Economy saves counts and summaries in resource order. Industry and corporation types use the builder’s resource hashes. The map cache supplies resource totals separately. Registered graphs take precedence over standalone research bindings. Culture reads Great Works into the shared store using the current context’s definition repository. Post-load rebuilds a graph if its nodes or iteration list are empty, checking Techs before Culture.

The ignored `captured_game_economy_graphs` check uses the gameplay database and both checkpoint-203 traces. Their 31,346 bytes from 73,282,919 to 73,314,265 are identical. They contain an inactive economy, 61 civic nodes, 228 Great Works, 75 technology nodes, an empty four-byte property map and a zero pause byte. The GameEffects v4 marker follows. The check compares re-encoded bytes on repeated reads and checks the graph post-load calls for gameplay draws. Registered reload, active business records, remapping, continued use and missing-graph draws have separate synthetic checks.

## Restore order

Context rejects an outer version above 5, a newer major or a mismatched nonempty GUID with result 2 before resetting gameplay. The typed map reader consumes unrelated entries and uses the existing variant conversions for version fields. The Linux host parser at `0x3c3c3fb` accepts spaces, opening braces and hyphens between GUID fields. Its wrapper at `0x3c3c68f` returns the empty GUID on failure. Interrupted reads retain the loading flag and prior mutations.

`ContextTrailers` reads the tutorial flag and version 17 achievements directly. The two string markers surround player vectors, discovery flags, Dido continents, district pillage counts, and two final counters. The reader consumes both marker strings without checking their contents.

The Game reader requires signed version 22 before resetting gameplay. The native reader resets first at `0x2d7aab7` and reads the version at `0x2d7aac4`. The simulator checks the header first so unsupported or truncated headers leave the active game intact. Failures after reset may leave partial state. Reset tears down the previous game when initialized and calls ordinary game initialization. The [owned game](game_components.md) sets the auto-player flag in its constructor and during shutdown. A standalone initializer sets the flag during initialization as well. This leaves the initial inactive-player pass suppressed until a completed turn clears it. New-game research generation and seed selection are separate paths.

Rules and processor state precede the game turn, limit and saved local player. The reader installs this local ID before reading the map and players, then recalculates outgoing visibility. The gameplay random record follows Free Cities and precedes trade. It preserves the destination lock count. The game pause byte is assigned without a change report. The reader waits for external jobs before game effects.

The second local-player selection sees the restored roster. Working plots regain yield effects before valid domains, canals and bridges. Research checks technologies before civics. Missing graphs can draw from the restored gameplay stream. Historical players restore their unit and city state before rules, barbarians and victory registration. Missing leaders cause city removal and defeat. Global AI lifecycle and processor reconciliation finish the Game record. Context then reads the trailers, starts existing-game services and resets the index version.

## Verification

The pinned Linux module supplied the function bodies, virtual targets, class members and constants. The local research notes `linux-context-versions.md`, `linux-game-header-versions.md` and `linux-game-random-wire.md` identify the record boundaries. [Function records](functions/game_stream.tsv) separate reconstructed calls from missing behavior.

The optional offline check takes two local saves. Supply the last two arguments to check Gossip and diplomacy with a full gameplay catalog and diplomacy with a second capture. The prefix check stops at keyed parameters, with the seven turn segment hashes supplied by the fixture. An independent check reads the current capture from offset 80,653,730 to EOF and matches all 3,732 re-encoded tutorial and achievement bytes.

```sh
target/cpp/check_game_stream \
  /home/phulin/c6-re/artifacts/linux-placement-metadata/native-1/before.bin \
  /home/phulin/c6-re/artifacts/saves/xp2-gamecore-stream.bin \
  /home/phulin/c6-re/artifacts/linux-international-trade-completion/native-1/rules/gameplay.sqlite \
  /home/phulin/c6-re/artifacts/linux-trade-war/native-1/action
```

The Context 5, Game 22 archive beginning with SHA-256 `ff31f4c543e0` matched all 1,876 re-encoded prefix bytes. The second archive (`a66736f0423e`) supplies only an isolated VictoryManager v3 record for this command. Its Game 19 envelope is unsupported.

The [map archive check](map_stream.md) with `--game-check` matched the first 4,695,864 bytes of the current capture through the last map component. It uses the registered map and the observed definition hashes. The separate synthetic Context reload reads the same map twice into one game. It checks plot and unit lookups, river count and next ID, shared visibility, both RNG states and the next gameplay draw. A registered feature roundtrip checks the volcano and ice records consumed by random events and climate.

With `--game-check`, [the archive test](../tests/map_stream.py) also reads both checkpoint-203 captures through pause in one Context. Each prefix spans 73,314,265 bytes and stops on the first GameEffects access. The test uses the benchmark configuration and matching gameplay database. All 43 players initialize in saved order, including eight eliminated players. The test compares IDs, alive and ever-alive flags, 245 cities and 1,262 units against the owner trace. Both writes precede a separate player AI fixup check. The full game post-load sequence remains untested on these prefixes.

Player zero has 35 formations, 11 cities and 36 units. The test checks two [inventory entries](player_quests_stream.md), 157 improved plots, seven governors, cultural identity and inactive Heroes. [Control](functions/control_stream.tsv) restores 39 controllers and 59 contracts. [InfluenceMap and Planning](functions/planner_movement.tsv) follow, with 6,996 signed influence cells and an empty religious layer. Each [city AI](functions/city_ai_stream.tsv) borrows its live reservation and evaluation rows. City-state post-load resolves player 21's working and queued handles to request 55710. With an independent seed of 1, the computed Neighborhood choice for player 19 uses one tie draw while player 21 uses none. These probes exercise restored scores without issuing orders.

The reader restores GlobalAi, 197 barbarian tribes and 55 Free Cities records before the synchronized random state at offset 71,027,778. The two NPC owners share unit views with their AI controllers. The check follows a Free Cities retaliation tree and verifies the live trade graph and recruitment timeline. After writing, the computed next step of route 1859 reaches plot 5670. The next draw with bound 1000 returns 548 and advances the saved seed from 872261551 to 2356275132 at call 922993. The map generator stays unchanged. These continuations are computed checks, without an original-engine turn comparison.

After Great People the stream uses all 20 registered managers from Quests through Techs, then reads the empty Game property map and pause byte. The Quest manager registers its parameter readers in active catalog order. Congress retains all 44 emergencies. The check compares 14 invitee flags for emergency 40 against the original nonzero test, including ten values above one. Other checks include 10,439 historic moments, 17,451 gossip items and 228 Great Works. The research graphs contain 61 civics and 75 technologies while the derived Analysis graphs remain empty.

The isolated AI fixup replays saved active strategies. The test uses the gameplay catalog to independently compute the Q8 additions to GrandStrategic’s pseudo-yield priority boosts. Those additions account for 254 bytes across 17 players. The test checks the values before replay and compares another write after replay against the stock player records. The fixups preserve everything from Trade through pause and both RNGs.

Alongside the invitee flags, the comparison with the native reload (`85d8`) normalizes 1,067 noncanonical `HasDistrict` bytes and 60 noncanonical `m_evaluateWonders` bytes on unmapped plots. The check derives offsets 58 and 16 from all 9,065 traced 69-byte CityPlotEvaluation records and requires each value above 1 to become 1. The two input prefixes differ only in the traversal order of the Trade hash tables at [71,027,796, 71,497,442). For the second write the test compares all 1,571 serialized edges by ID after decoding the graph again. All bytes outside Trade match the first write.

XP2 writes one byte per bool. Its constructors at `0x1fd5890` and `0x1fd58e0` skip those fields at object offsets `0x51` and `0x6c`. The C++ reader converts unsigned bytes to valid bool values. Plot execution recomputes district presence at `0x1fd4043` or `0x1fd404b` before using it. Unmapped plot rows do not evaluate wonders. The tested district decisions use the restored score and reservation rows.

The [Religion and Great People checks](functions/game_people_religion_stream.tsv) compare the 497 bytes at offset 4,695,864 and the 4,761 bytes at offset 71,497,442. They use observed hashes with synthetic scalar indices and the captured class order. The records contain seven religions, 159 past recruits and nine empty present slots. A separate synthetic reload exercises claims, rejections, guarantees, pantheon selection and a replacement draw.

The GlobalAi check reads and re-encodes 368,461 bytes at offset 70,566,134. It supplies player slots and definition hashes from the capture, with 43 owners in each manager and 59 belief entries per religious AI. It checks both NPC lookups, yield statistics, mayhem, the next contract ID and player 34’s managed handle against a supplied request. A synthetic Game reload checks reversed yield keys, repeated restoration and the next gameplay draw.

The current capture also checks the 1,840 Stats bytes at offset 71,573,526 and 46,358 Eras bytes at offset 72,439,167 on either side of History. The fixture takes unit and building definition order from the archived keys and supplies the observed era and commemoration hashes. It checks selected building counts, scores and thresholds independently of re-encoding. See the [function records](functions/game_stats_eras_stream.tsv).

The diplomacy check uses owner trace call 175316 at offset 72,493,107. It compares 195,621 bytes and checks individual wars, alliances, changed turns, shared suzerainty, grievances and tension. The trade-war check loads 195,621 bytes from offset 1,123,765 before the declaration, 195,685 bytes from offset 1,123,719 afterwards and the earlier record again. It checks both player views and the 150-point grievance against the captured records. The two trade-war offsets follow empty ObjectPairing maps and end at Gossip v3. The compact check uses observed definition keys when the database is omitted.

The [Secret Societies and Heroes checks](functions/game_heroes_societies_stream.tsv) compare 8 and 12 bytes respectively at offset 73,282,899 in the current archive. Both managers have empty collections in that capture. Synthetic checks cover populated rows, shifted definition indices, repeated loads, truncated payloads, claim tracking and the next society discovery roll.

Both archives contain a 16-byte VictoryManager v3 record with no winner and no saved progress. The offline check reads and re-encodes these bytes at offsets 80,653,714 and 76,554,507 respectively.

The remaining checks are synthetic. They exercise Context versions 1 through 5 and the Game v22 layout with one-byte markers for external sections and a v47 player stream with markers for delegated player components. They check rejection of unsupported Game headers before reset, pause rejection, the next hotseat handoff and subsequent draw, graph rebuilding, city destruction, domain repair, teardown and partial reads. This evidence does not establish a full archived load, live engine agreement or compatibility of historical subsystem records.
