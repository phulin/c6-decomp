# c6-decomp handoff

Continue in `/home/phulin/c6-decomp` on local `main`. There is no published remote for this work.

## User intent

Build a fresh, standalone C++20 simulator by reconstructing the simulation-relevant Linux Gathering Storm GameCore functions one at a time from the user-supplied material. Ignore the Rust simulator entirely. Exclude UI, graphics, and presentation. Preserve the logical data structures, ownership, numeric widths, rounding, and ordered state changes. Record native function addresses in comments. The runtime needs no matching padding, vtables or memory layouts. Add direct unit tests for each function as it lands. Compare results and changes to state against the original, including RNG consumption and rejected operations. Report the limits of the evidence.

Built-in AI decision-making is out of scope. Supply choices and orders externally for every player. Reconstruct the scheduler, action legality, state changes, and gameplay RNG effects needed to execute those orders. Leave strategy, move selection, and behavior trees to the caller.

This experimental project targets the pinned Linux XP2 build only. Do not implement backwards compatibility, older save formats or migrations. An archived comparison uses a previously recorded run of this build as test evidence. Prioritize simulation behavior, state changes and RNG.

## Where to resume

1. Start with the [in-tree scaffold](docs/stitching.md). Search for `XP2 declaration .* stock` and the matching `XP2 pending` and `XP2 test` addresses. Use `python3 tools/xp2.py 0x...` for the pinned GNU objdump listing. Use no Capstone or decompiler. Consult the [class ownership map](docs/scaffold_owners.tsv). Prefer the XP2 DWARF owner and inheritance when simulator adapters combine different native types. Move completed methods and tests out of disabled blocks and run `python3 tools/stitch_audit.py` after updating the function records.
2. Start with the [ranked callback worklist](docs/runtime_worklist.md) for the eight pending victory methods and DLC follow-ups. Choose related gameplay functions from the [inventory](docs/inventory.md) and [local worklist](target/inventory/worklist.tsv). The 1,416 confirmed XP2 entries and 8,919 candidates include partially reconstructed functions. Check the existing code and Linux research under `/home/phulin/c6-re` first. Supplement gaps with the matching executable and annotated project.
3. Extend the [sequential hotseat driver](docs/hotseat.md) in `src/hotseat.cpp`. External choices already drive two capitals through research, civics, government and policy changes, building production, worker locks, yield preferences, gold purchases and end-turn messages. Connect additional unit and world managers through their live owners. Keep unsupported commands explicit and test rejected requests.
4. Keep the two sources of test evidence separate. The six-round XP2 recordings verify 54 scheduler handoffs. The 15-turn test in `tests/game.cpp` checks computed city and player state and gameplay RNG on synthetic terrain with supplied rules. Compare gameplay against captures where the starting state and choices are known.

## Decompile one native function at a time

Give each agent a coherent area and specific Linux XP2 functions. For each original function, follow its control flow and side effects, implement a corresponding C++ function and write direct unit tests. Preserve the call boundaries when a callee is still missing. Identify any skipped branches or injected behavior explicitly.

Put a comment with the original function's module-relative address immediately above **every reconstructed C++ function definition**, including inline definitions and overloads. Use the form `// Linux XP2 RVA 0x2ba0b60` with the actual address from the pinned `libGameCore_XP2.so`. Remove the corresponding assembly listing and scaffold markers when the function is complete. Keep only the RVA as provenance above the implementation. Leave local helpers without invented addresses. Mark incomplete reconstructions as partial and describe the missing behavior. Report progress by distinct native address and separate partial implementations.

The [function records](docs/functions/) connect addresses to C++ definitions, tests and known limitations. Count an entry as implemented when its control flow is present and tested directly. A supplied callee can still have its own missing implementation. Partial entries include missing branches and functions covered only through their callers.

## What works

The production build is C++ only. CMake builds a static library and a line-oriented CLI. `Cargo.toml` and `tests/checks.rs` are dependency-free launchers for the required test runner. They have no simulator dependency.

| Files under include/c6, src and tests | Scope and evidence |
|---|---|
| random | Random and ScopedRandom, counters, lock behavior, seed-only equality, copy vs assignment, normal 18-byte serialization. Live native comparisons cover Random operations and the normal wire format. Direct tests cover ScopedRandom and reading historical vectors. The loader discards their elements and leaves the next record aligned. |
| [geometry](docs/geometry.md) | Live distance and adjacency checks on 44×26 and 84×54 horizontal cylinders. Commit 094b184 corrected the subtraction order for 103 edge cases. Dense plot lookup, directions, neighbors and ring traversal have direct unit tests. |
| [combat](docs/combat.md) | Non-air melee strength, damage and retaliation, health changes, death requests and healing. Damage checks include recorded RNG states. Tests for the full exchange and health effects use synthetic inputs. Attack legality and destruction remain external. |
| [growth](docs/growth.md) | City owns population and food in signed Q8 units. Housing and amenities include checks against the Granary and Tobacco fixtures. DoCityGrowth applies resolved food, housing, amenities, loyalty and modifiers. Citizen assignment and religious pressure can run during growth. Other subscribers are external. |
| [initialization](docs/initialization.md) | Script map setup, roster, starting position selection, teams and initial turn state. The [starting grants](docs/starting_grants.md) create units and formations. Map generation, placement queries and scripts require external state. |
| [player bonuses](docs/player_bonuses.md) | Districts, pillage, healing, first settlements, levies and age changes. The host supplies event dispatch and grant callbacks. |
| [player requirements](docs/player_requirements.md) | Research progress, project completions, governments, ages, human control and city ownership events. The caller binds live components and signals. |
| [governors](docs/governors.md) | Appointment, promotion, assignment, establishment and selected effects. Player activation advances site time before city upkeep. |
| [identity](docs/identity.md) | City loyalty, pressure, forecasts and transfer selection. The [transfer manager](docs/city_transfer.md) performs deferred ownership changes and refreshes roster views. |
| [Great People](docs/great_people.md) | Global timeline and gameplay RNG, player points, faith, recruitment and era costs. The [grant manager](docs/great_grants.md) places units and processes guarantees before lapsed claims. |
| [district adjacency](docs/district_adjacency.md) | Plot and district bonuses and penalties use the initialized map and rule data. |
| [eras](docs/eras.md) | Era changes, golden and dark ages, commemorations, player era progression and pressure ranking. A four-turn test connects a golden age, Congress and a city-state trade quest. |
| [score](docs/score.md) | Score by category, era changes and per-turn caching. The activation test uses live buildings and population. |
| [city yields](docs/city_yield.md) | Worked plots, population, buildings, districts, production kind, power and modifiers. Some map and route queries remain external. |
| [plot yields](docs/plot_yield.md) | Terrain, resources, districts, improvements and adjacency feed worker scoring and food. The caller supplies initialized map and definition state. |
| [city activation](docs/city_turn.md) | Queue progress, growth, borders, citizen assignment, district restoration, project and power updates. The Granary test includes two rounds, tax, workers, pressure and a synthetic transfer. |
| [religion](docs/religion.md) | Faith accrual, pantheons, city pressure, followers, majority and forecasts. The caller supplies purchasing queries and belief choices. |
| [founding](docs/found_city.md) | The Settler operation creates the city, claims initial territory and removes the unit from the map. The lifetime manager applies delayed cleanup when invoked. |
| [NPC turns](docs/npc.md) | AI priority polling, job boundaries, controller cleanup, Barbarian camps and Free Cities activation. Scheduler uses the world RNG. Strategy and behavior tree listeners remain external. |
| [espionage](docs/espionage.md) | Source expiry, returning spies, promotions and notification requests. The host supplies placement and notification delivery. |
| [quests](docs/quests.md) | City-state quests, cancellation, rewards and world cleanup. The host provides player contacts and gameplay events. |
| [Climate](docs/climate.md) | Fuel consumption, forest loss, forecasts and sea-level effects. The shared climate and Congress managers feed emissions into favor. |
| [Map turns](docs/map_turn.md) and [random events](docs/random_events.md) | River and volcano histories, event selection, floods, eruptions and fertility. Bind damage and weather managers for damage effects and continuation. |
| [Fallout](docs/fallout.md) and [heroes](docs/heroes.md) | Plot timers, reactor age, unit exposure, hero loyalty, strength and fortification at turn end. Supply event properties and city views. |
| [Relations](docs/relations.md) and [emergencies](docs/emergency.md) | Alliance points and expiry, grievance decay, membership, scoring, resolution and first-activation reports. Emergency modifiers need external handlers. |
| [Monopolies](docs/monopolies.md) | Controlled resources, monopoly transitions, industries, tourism and trade bonuses. Supply map resource totals and capability allowances. |
| [AI cities](docs/ai_cities.md) | Turn listeners, citizen priorities, production choices and purchases. The caller supplies the decisions. |
| [Congress](docs/congress.md) | Favor, voting, refunds, emergencies and phase signals. All 16 resolution target kinds support validation, voting and modifier arguments. Stock validation is opt-in. The scheduler test uses synthetic rules. |
| [diplomacy](docs/diplomacy.md) | Pending sessions, actions and deals, weariness, war flags and denouncement expiry. The scheduler validates pending sessions before NPC deactivation and closes them at turn end. |
| [continental requirements](docs/continent_requirements.md) | City locations, shared continents, emergency plots and war history. |
| [resource requirements](docs/resource_requirements.md) | Visibility, ownership, improved local resources and desired luxuries use stock and plot state. |
| [city-state requirements](docs/envoy_requirements.md) | Received tokens, shared suzerainty, inherited leader types and observed wars. |
| [diplomatic requirements](docs/relation_requirements.md) | Contact duration, war history, peace, active alliance levels and emergency targets use the relation table and live player events. |
| [deals](docs/deals.md) | Seven deal types, active assignment, cancellation, expiry and streams. City summaries, spy placement and Great Work lists require host inputs. |
| [luxury](docs/luxury.md) | Resource access, era happiness and amenity assignments across owned cities. Selected assignments and amenity totals match the Cotton and Plantation fixtures. Event reporting remains external. |
| [messages](docs/messages.md) | Queue and replay external orders. Dispatch player and game turn completion, unready, pause, retirement, game updates, unit and city commands and operations. Other receivers need bindings. |
| [turn](docs/turn.md) | Processor handles sequential hotseat and ordered multi-phase activation. Simultaneous and dynamic phases have synthetic tests. World and player managers run ordered activation, deactivation, end work and completion messages. PlayerUpkeep binds research, tax, deals, culture, faith, influence and resources. Unit automation can reactivate a human for interrupted orders. The scheduler can update one inactive player and yield for pending diplomacy. AI decisions and numerous individual calls still use supplied effects. |
| [blocking](docs/blocking.md) | Per-player notifications and end-turn blocker selection. TurnEffects can bind the manager for phase timing, unit readiness and activation. The caller supplies decision inputs. |
| [victory](docs/victory.md) | Victory registration, saved progress, callbacks and stock player defeat checks. Shared [requirement sets](docs/requirements.md) evaluate multiple leaves. The [elimination manager](docs/elimination.md) handles stock defeat and revival, including the active player handoff. Many specific conditions still require external inputs. |
| [trade](docs/trade.md) | Trader activation, capacity, world preview cleanup, route lifecycle and city yields. Cold and cached path searches match the archived five-node trip on synthetic land. Map and rule inputs remain external. |
| [unit lifetime](docs/unit_lifetime.md) | Delayed death, removal, roster IDs and formations. Archived second-city roster checks cover both Settlers. Supply the cleanup boundary. |
| [stats](docs/stats.md) | Player activation updates favor, yield and strength caches, and science victory progress. Some history and event producers remain external. |
| [unit sight](docs/unit_sight.md) | Placement can update the sight cache and open contact from a Scout move. |
| [improvement entry](docs/improvement_entry.md) | Activation, dispersal, damage, clan and village hooks and the end-turn healing check. |
| [terrain](docs/terrain.md) | Feature eligibility, layouts, terrain changes, rivers, cliffs and volcano registration. |
| [unit pillage](docs/unit_pillage.md) | Pillage and repair update districts, buildings, routes and plunder. Archived Farm comparisons check selected unit fields and RNG. |
| [rest and repair](docs/rest_repair.md) | Healing, sleep, alerts and fortification can use queued operations. |
| [unit activation](docs/unit_activation.md) | Unit maintenance, shortages, climate consumption, operation checks and promotion notifications. Supply definitions, operation managers and visibility. |
| [capabilities](docs/capabilities.md) | Participant allowances use an engine callback. World Congress and random events read the loaded capability set. |
| [relics](docs/relics.md) | Natural wonder discovery can award relics to the nearest vacant building slots, using gameplay RNG. |
| [contact](docs/contact.md) | Plot and unit sightings can produce mutual contact and the opening diplomatic statement. |
| [harvest](docs/harvest.md) | Resource harvest and feature removal, charges and delayed death. Terrain cleanup remains partial. |
| [builder](docs/builder.md) | Build requests, charges, resource access and boosts. Archived Tobacco and Iron Mine checks cover production effects and resource accumulation. |
| [improvement capture](docs/improvement_capture.md) | Enemy occupation, object pairing, forced rebase from districts and improvements and paired builder changes before city upkeep. The host supplies rebase outcomes and map subscribers. |
| [movement](docs/movement.md) | Directed movement costs, formation and unit accounting, path validation, node caching and preview costs. Requires resolved world queries. Move To executes a supplied route with ordinary adjacent land placement. Two-layer formation path search is connected. Stacking, border and shore rules use supplied map, occupancy and visibility queries. Exceptional placement effects remain external. |
| [skip_turn](docs/skip_turn.md) | Skip Turn validation, queue replacement, activation and path clearing. Message execution, queue changes and Move To continuation include one recorded step. The caller resolves world queries. |
| [fortify](docs/fortify.md) | Fortify eligibility, shared fortification counter and transition to Sentry. The caller manages the queue and scheduling. |
| [research](docs/research.md) | Technology eligibility, costs, queues, progress, overflow and Eureka grants with explicit gameplay RNG. Science uses supplied city and player sources. Team acquisition can trigger boosts in player order. Supply the initialized graph. |
| [civics](docs/civics.md) | Civic eligibility, costs, queues, culture progress, overflow, inspirations and random grants. The full culture path applies yields, optional tourism, government restoration and policy obsolescence. Supply the graph and relevant manager inputs. |
| [policies](docs/policies.md) | Government changes, policy eligibility and slot assignment. Archived checks cover selected Chiefdom, Autocracy and Enlightenment fields. Policy signals and some government effects are external. |
| [influence](docs/influence.md) | Influence accrual, government changes and envoy awards. Archived checks cover 24 rounds and a government transition. |
| [purchase](docs/purchase.md) | City purchases with gold and faith. Archived Scout and Monument cases check gold prices and resulting balances. Plot purchases use live borders and worker reassignment. Purchase and training can use the same unit placement manager. Some eligibility checks remain external. |
| [production](docs/production.md) | CityBuildQueue handles request admission, queue insertion, progress, estimates, modifiers, overflow and salvage. Ordinary building completion updates placement, era and statistics. Unit training charges resources, checks upgrades and applies completion effects. District and project completion include repair and project costs. Some placement effects remain open. |
| [training](docs/training.md) | Scout training and purchase checks match unit ID, formation, plot, remaining movement and RNG. Religious units retain their strength and charges. |
| [district placement](docs/district_placement.md) | Production checks population, rivers, canals and placement costs. Creation still needs host inputs. |
| [resources](docs/resource_reveal.md) | Research, plot yields and visibility share per-player resource layers. The Horse and Iron archives check all 1,144 entries for player zero. |
| [shared sight](docs/sight_sharing.md) | Permanent alliances can grant map sight. Existing sight and blocker changes feed discovery. [Movement](docs/discovery.md) can open diplomacy and add clan targets. |
| [visibility](docs/visibility.md) | The new-game path allocates player sight and discovery from map geometry. Sight sharing, hidden layers and [plot discovery](docs/discovery.md) have direct tests. |
| [religion founding](docs/found_religion.md) | The unit operation reads the granted individual and class, sets a holy city and removes the founder. Separate player operations choose the religion and add beliefs. |
| [religious units](docs/religious_units.md) | Spread Religion, Remove Heresy, charges and initiation yields. Some observers remain external. |
| [disaster damage](docs/disaster_damage.md) | The event manager dispatches damage to live cities, units, districts and tiles with ordered per-player results. Some destruction and modifier effects are external. |
| [pillage](docs/pillage.md) | Buildings and districts track damage, repair, production and bridge effects. |
| [wonders](docs/wonders.md) | Construction checks, placement, clearing and completion use live plots and city queues. |
| [research initialization](docs/research_init.md) | The archived graph comparison matches costs, prerequisites, activity and iteration for both graphs with an inferred RNG entry point. |
| [weather](docs/weather.md) | Storm movement, drought expiry and recurring effects run before event selection. Grouped notices follow selection. Names and visibility use callbacks. |
| [autoplay](docs/autoplay.md) | Post-initialization and turn updates transfer player control and restore the selected observer. Scripts and visibility changes use hooks. |
| calendar | Standard calendar and speed, Ancient start. Live checks include all schedule transitions, inverse queries and extrapolation. |
| [treasury](docs/treasury.md) | Tax collection, deal payments, maintenance, siphon losses and bankruptcy. Disbanding units requires a callback. |
| [stockpile](docs/stockpile.md) | Strategic resource extraction, building maintenance, reservations and caps. The Iron Mine test matches the next round's two Iron. Unit upkeep binds to the same stockpile. [Power generation](docs/power.md) and building maintenance share the stockpile and emissions records. |
| game | External commands, three independently seeded Random objects, sorted city IDs, versioned snapshots, replay and rejection checks. This is a partial driver. Setup and snapshots are local conventions. It cannot run a match. |

A smoke example after building is available through the CLI.

```sh
printf '%s\n' 'setup 11 22 33' 'city 9 1 3839' 'growth 9 768' 'snapshot' | target/cpp/c6-decomp game
```

The setup seeds are gameplay, map and policy. Growth should print `2 767`. See [README.md](README.md) for command formats and `tests/game.cpp` for examples.

## Reproduce verification

```sh
cd /home/phulin/c6-decomp
git status --short --branch
cmake -S . -B target/cpp -G Ninja -DCMAKE_BUILD_TYPE=Release -DC6_CHECKS=ON
cmake --build target/cpp -j 8
cargo nextest run --locked
# After committing the exact tested paths and confirming a clean checkout
cargo nextest run --locked --run-ignored all --success-output immediate
```

Rebuild C++ after edits. Cargo only runs the existing binaries. Native comparisons require a clean committed checkout and the local assets, sysroot and fixture catalogs. Only one original-engine runner may be active. Keep the generated files under `target/`.

At `b5302ef`, the live suite matched **175,895 rows**. These include 133,393 random and geometry cases, 1,006 turn to month and year queries, 25,044 inverse calendar dates, 15,000 population and surplus combinations, and 1,452 production estimates. The new rules fixture reads an initialized Standard game before PostInitialize. It checks arithmetic and definition lookups only.

Archived comparisons separately matched 32,444 damage cases, 54 scheduling boundaries over six rounds, 7,461 movement queries with nine intermediate states each and seven fields of one unit restoration. Keep live, recorded and unit-only evidence separate. Slot agents run their own tests before returning work. Integration can rely on those results without rerunning the same tests.

## Local evidence and working rules

- The user supplied the research workspace in `/home/phulin/c6-re` at `cd6565e7e76cabbff0ec59181887d14b00794e95`. The annotated Linux Ghidra database is in `../c6-ghidra/projects/c6-linux.gpr`. See `../c6-ghidra/DB-IDENTITIES.json`. Use isolated temporary copies for concurrent investigations. Leave shared projects untouched.
- Linux XP2 is Steam build 15296837, Aspyr 1.0.12.9, changelist 363760. `../c6-assets-linux/libGameCore_XP2.so` SHA-256 is `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. The test runner verifies the matching host, nine asset hashes and 29 dependencies. Do not use the historical Windows build.
- For the inventory see `../c6-native-arena/artifacts/accepted-inline-stack-perf-100r/perf-script.txt` and `../c6-re/docs/native-arena-current-stack-perf.md`. For turn fixtures see `../c6-re/evidence/linux/small-player-turn-31769.json` and `../c6-re/artifacts/linux-plantation-luxury/native-1/action/round-1-owner1/turn-readiness.jsonl`. For growth see `../c6-re/docs/linux-granary-growth.md`. Some required local catalogs are ignored by Git.
- Each agent may investigate the supplied material, implement the observed behavior and write direct tests in the same assignment. Record evidence, references and uncertainty. Keep game code, binaries, captures and decompiler output out of source control. Production must remain independent. The user explicitly wants a fresh effort with no Rust simulator reference.
- Root coordinates integration and publication. Use fresh `gpt-6.3-astra` agents at medium effort with `fork_turns: "none"` for scoped tasks. The five reusable slots are `/home/phulin/.codex/worktrees/xp2-wave-{1..5}/c6-decomp` on branches `codex/xp2-wave-{1..5}`. Check status before reusing a slot, preserve concurrent edits and retain its build directory. Rebase completed branches onto local `main` and fast-forward to keep history linear. Use only explicit paths for Git staging and `git commit --only -m "..." -- paths...`. Use 300-second or longer waits and output limits of 10,000 tokens.
