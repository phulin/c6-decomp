# c6-decomp

This project reconstructs the simulation code from the pinned Linux
Gathering Storm XP2 build. The native library uses C++17, Clang 6 and libc++ 6.
Its class declarations and namespace functions come from the original DWARF.
Implementations live in `native/src` and focused checks in `native/tests`.

Follow [native build and migration](tools/reconstruction/README.md) to generate
the headers. With the prerequisites installed and headers generated, build
`target/cpp/reconstruction/libxp2.a` with
`cmake --build target/cpp --target xp2`. Use the `check_xp2` target to run
the native checks. The archive still has unresolved dependencies.

## Existing simulator

The separate simulator and CLI still use C++20 during migration.
Headers, implementations and tests use matching paths under `include`, `src`
and `tests`. Modules follow native ownership under `GameCore`, `GameEffects`,
`Hex` and related directories. The hotseat driver lives under `Simulation`.
Use the [current worklist](docs/runtime_worklist.md) to locate pending functions by
address and the [implementation guide](docs/stitching.md) for the reconstruction
procedure. [Function records](docs/functions/) describe implemented behavior
and limits. Calling a pending body prints its original address and aborts.
[Address accounting](docs/classification.md) separates pending code from
unplaced symbols and recorded implementations.

The simulation includes [barbarian and city-state decisions](docs/npc.md#autonomous-barbarians-and-city-states).
Major civilizations receive external choices and orders.

## Build and run

The [research catalog loader](docs/research_init.md) uses SQLite 3.18.0, the
version statically linked into the Civ6 executable. CMake downloads and
hash-checks the amalgamation; for offline builds set
`FETCHCONTENT_SOURCE_DIR_SQLITE3` to an unpacked `sqlite-amalgamation-3180000`.

Keep one persistent Ninja build in `target/cpp` per checkout. Configure it
in place on first use or when settings need to change. Reuse it without
cleaning. All test builds must be incremental and unoptimized. Do not use
Release or other optimized builds for testing. Production build options
remain unchanged.

```sh
cmake -S . -B target/cpp -G Ninja -DCMAKE_BUILD_TYPE=Debug -DC6_CHECKS=ON \
  -DCMAKE_CXX_FLAGS_DEBUG="-O0 -g0" -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF
```

Before handing off, each worker must build the affected targets incrementally
in their own worktree and run the focused tests there. Report the targets and
results. During integration, reuse passing results unless integration changes
warrant a rerun. Optional `-O0 -fsyntax-only` checks with local headers
supplement the required build and tests.

```sh
cmake --build target/cpp -j 8 --target check_formation_commands
cargo nextest run --locked -E 'test(=formation_commands)'
```

For the full incremental build and a CLI example, run

```sh
cmake --build target/cpp -j 8
printf '%s\n' 'setup 11 22 33' 'city 9 1 3839' 'growth 9 768' 'snapshot' | target/cpp/c6-decomp game
```

The growth response is `2 767`. The city gains one citizen and keeps 767
ticks of food. Quantities marked `q8` have 256 ticks per whole unit.

The library and executable have no game or Rust dependency. Run
`cargo nextest run --locked` after rebuilding to launch the C++ unit tests.
If CMake found Lua 5.1 or LuaJIT at configuration time, also run
`ctest --test-dir target/cpp --output-on-failure -R '^lua_' --no-tests=error`
to exercise the Lua bindings. Cargo groups these checks under the ignored
`lua_templates` test. Other ignored tests require the local research
materials described in the [handoff](HANDOFF.md).

CMake fetches pinned EASTL and EABase sources. For an offline build, pass
`-DFETCHCONTENT_SOURCE_DIR_EASTL=/path/to/EASTL` and
`-DFETCHCONTENT_SOURCE_DIR_EABASE=/path/to/EABase` with the unpacked revisions
from [EASTL.cmake](cmake/EASTL.cmake). If `C6_BUILD` is set, point it at
this checkout's `target/cpp`. Keep code generation tools that require
optimization separate from routine tests. The ignored `allocator_assembly`
probe uses `-O3 -DNDEBUG` and `factory_assembly` uses `-O2`. The
[handoff](HANDOFF.md#build-and-verification) shows how to exclude both.

The pending `DatabaseLoader` and `UTF8TextReader` modules declare external
dependencies on `Database::QueryCache`, `Database::XMLSerializer` and
`Platform::MemoryBuffer`. CMake keeps them in separate archive members so
standalone simulation callers can link independently. Using these readers
requires compatible Database and Platform implementations and completion
of their native layouts. SQLite alone does not provide those C++ symbols.

## Command format

Choose a mode as the executable's only argument. Send one whitespace-separated
request per line. Numbers are decimal except for serialized random bytes.
An error ends the process with a diagnostic and a nonzero exit status.

### Game

| Request | Result |
|---|---|
| `setup gameplay_seed map_seed policy_seed` | Initialize the three independent streams once. |
| `city id population food_q8` | Register a city with a unique unsigned ID. |
| `draw stream bound` | Draw from `gameplay`, `map` or `policy` with a 16-bit bound. |
| `growth id delta_q8` | Apply an already modified food delta on Standard speed and return population and stored food. |
| `combat` followed by the twelve fields below | Calculate damage using the gameplay stream. |
| `snapshot` | Emit a local snapshot containing the three streams and cities in ID order. |
| `restore` followed by a snapshot | Replace the state, including when no setup has run. |

The setup, city and restore commands return `ok`. The driver exposes a subset
of the library. Its snapshot format covers only the state used by these commands.

### Sequential hotseat in game mode

After setup, register exactly two cities with one or two starting citizens
each. Pass their IDs to `hotseat` in player order. This starts a small
[synthetic scenario](docs/hotseat.md) with live city and player upkeep.
Players 0 and 1 take external orders. Slots 62 and 63 run on `step`.
The local snapshot and calculation
commands are unavailable once hotseat starts.

```sh
printf '%s\n' 'setup 11 22 33' 'city 9 1 3839' 'city 6 1 0' 'hotseat 9 6' \
  step step 'research 0 0' 'civic 0 0' 'build 0 9 0' 'end 0' step 'end 1' \
  step step step step step 'inspect 0' | target/cpp/c6-decomp game
```

| Request | Effect |
|---|---|
| `hotseat first_id second_id` | Create players 0 and 1 and cityless slots 62 and 63. |
| `hotseat-rules first_id second_id path` | Start with the pinned XP2 [research graphs](docs/hotseat.md#xp2-research) from a trusted gameplay.sqlite file. |
| `hotseat-camps first_id second_id terrain handicap [units defender_tech interval]` | Use the short graphs and [barbarian camp scenario](docs/hotseat.md#barbarian-camps). Try `hotseat-camps 9 6 1 3 units -1 2` for a defender and scout. |
| `camp-units` | With the optional unit rules, read player 63’s count followed by ID, type name, tribe index, AI role and plot index per unit. |
| `camps` | Read the current camp count followed by the plot indices in tribe order. |
| `technologies player` or `civics player` | List eligible choices as a count followed by index, type name and whole cost for each. |
| `builders` | Before the first `step`, place one [Builder](docs/hotseat.md#builder-orders) at each capital. |
| `unit player` | Read the Builder’s ID, formation ID, plot index, layer, unit and formation movement Q8, charges, formation moved flag and queue size. |
| `improve player unit_id index` | Spend a charge on a Farm (0) or Mine (1) at the Builder’s location. Mines require Mining (technology 0 in the short scenario). |
| `move player unit_id plot_index` | Send the ready human’s Builder to a legal destination reachable this turn. |
| `status` | Read turn, phase, active player, human readiness and pending message flag. |
| `step` | Deliver a pending completion or perform one game update. Stops at a decision. |
| `research player index` or `civic player index` | Queue a choice for the ready human. In each short graph, 0 unlocks 1. |
| `government player index` | Adopt Chiefdom (0) or Autocracy (1). Political Philosophy (short civic 1) unlocks Autocracy. |
| `consider-government player` | Mark the government choice considered. |
| `policy player index slot` | Place a starter card after Code of Laws (short civic 0). Slot numbers start at zero. |
| `clear-policy player slot` | Remove a slotted card. |
| `unlock-policies player` | Pay the current gold cost to reopen policy changes. |
| `policies player` | Read [government, influence, slots and switch costs](docs/hotseat_policies.md). |
| `build player city_id index` | Submit Monument (0) or Granary (2). Granary requires Pottery (short technology 0). |
| `land player` | Read the number of purchasable plots followed by map index and whole gold price for each. Quotes include unaffordable plots. |
| `buy-plot player city_id plot_index` | Pay gold and annex a plot listed by `land`. |
| `buy-building player city_id index` | Buy a Monument (0) for 240 gold or a Granary (2) for 260 gold after Pottery (short technology 0). |
| `plots player` | Read the plot count followed by groups of four values for map index, workers, capacity and forced workers in city order. |
| `citizen player city_id plot_index` | Toggle a worker lock on a plot with capacity. Use a map index from `plots`. |
| `focus player city_id yield mode enabled` | Set favored (mode 0) or disfavored (mode 1) to 0 or 1. Yield indices 0–5 are food, production, gold, science, culture and faith. |
| `end player` | Submit completion for the ready human. |
| `force player` | Force human completion, clearing idle production overflow. |
| `inspect player` | Read city ID, population, food Q8, current building, production Q8, gold Q8 and gameplay draw count, followed by research and civic queues, each prefixed with its length. |

All hotseat commands except `inspect`, `land`, `policies` and `plots` return the same five fields as
`status`. A missing phase, player or building is −1. The sample ends on
turn two with `9 2 1023 0 2304 2560 3 0 1 0`.

### Calculation modes

| Mode | Request |
|---|---|
| `calendar` | `month turn`, `year turn` or `turn year month` for a Standard calendar and speed with an Ancient start. |
| `growth` | `population food_q8 speed_percent delta_q8` with a speed multiplier of 50, 67, 100, 150 or 300. |
| `geometry` | `0 width wrap_x x1 y1 x2 y2` checks the first coordinate. Use opcode 1 for distance. |
| `geometry` | `2 width height wrap_x wrap_y x y direction` returns a neighbor. Wrap flags are 0 or 1. Directions range from 0 to 5, with −1 for the origin. |
| `combat` | `attacker_q8 defender_q8 max_hp outer_damage outer_max_hp defense_hash scaling_q8 min_damage base_damage power_dampener max_extra_damage bypass`. Use 0 or 1 for bypass. Append `seed calls` for randomized damage and updated stream state. Otherwise the result uses average damage. |
| `random` | `op stream argument seed calls resets locks sync`. Stream indexes range from 0 to 3. Operations 0–6 draw, reset, initialize, lock, unlock, write and read. Operations 10–14 reuse saved state for operations 0–4. |

For a random read, set the argument to the byte count and append the hex
bytes. A random response contains the result, updated seed, call count, reset
count, lock count, sync byte, byte count and any serialized hex output.
