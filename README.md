# c6-decomp

A standalone C++20 simulation library for selected Gathering Storm mechanics.
It can run individual calculations and replay small command sequences. The
[handoff](HANDOFF.md) describes the reconstructed systems and their limits.
A complete match still requires additional gameplay systems and integration.

## Build and run

```sh
cmake -S . -B target/cpp -G Ninja -DCMAKE_BUILD_TYPE=Release -DC6_CHECKS=ON
cmake --build target/cpp -j 8
printf '%s\n' 'setup 11 22 33' 'city 9 1 3839' 'growth 9 768' 'snapshot' | target/cpp/c6-decomp game
```

The growth response is `2 767`. The city gains one citizen and keeps 767
ticks of food. Quantities marked `q8` have 256 ticks per whole unit.

The library and executable have no game or Rust dependency. Run
`cargo nextest run --locked` after rebuilding to launch the C++ unit tests.
The ignored tests require the local research materials described in the handoff.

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
