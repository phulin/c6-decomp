# City AI turns and production

The [function records](functions/ai_cities.tsv) cover 51 Linux XP2 entries. The C++ checks in [tests/ai_cities.cpp](../tests/ai_cities.cpp) exercise each entry with synthetic inputs. The two partial entries are signal initialization and the city command path for food focus.

## Binding an initialized game

Construct `ai_cities::CityManager` with a `city_transfer::Roster&` and call `Initialize(control)` once. This sets the roster's AI control pointer and registers start, off-turn, activation, turn and finish listeners. Existing listeners stay in order. Keep the manager and roster alive at stable addresses while the control is in use. Activation uses the supplied gameplay RNG. The owner and human checks use the roster's processor.

Each pass resolves the player's current city IDs in roster order. The native game has a separate pool of city AI objects. Here the first visit to a new ID calls `configure` and subsequent visits reuse its AI state. Bind the city's live `CityYields`, `CityPurchase`, queue catalogs and mutable focus flags shared with the worker provider. Populate the AI definition fields in collection order. The host supplies current AI savings, balance, war footing and threat calculation. No traversal supports deleting a city or invalidating the active catalogs within a callback.

## Order and state

- Start resets the off-turn submission and evaluation flags. The first unfinished pass snapshots city yield values, a second value with the modifier clamped to zero, and radius-three plot totals. It caches the previous unit evaluations before submitting jobs. Research, policy and diplomatic analysis gate submission. Each job visits its bound plot evaluators in order. The manager takes the maximum returned status even after a stop result. The AIControl interface reduces that status to whether more processing was reported.
- The manager dispatches first activations only. At its assigned priority, initially 2, a Free City updates its threat level and returns. Other cities update the working contract, power surplus and stale tree IDs before analysis. Human cities end here. Other owners check food focus, threats, possible production, districts, improvements and wonders before filling an empty queue.
- A contract may displace a more valuable building when it meets the project threshold and comes within one Q8 point (256 raw units) of the unit score. Without a successful contract, tied values favor a building, then a unit, then a project. Failure of the chosen order goes directly to a major player's fallback unit recommendation. The order routines record the chosen value after calling Add even if its second admission check fails.
- Turn polling retries empty queues. A threatened city selects a unit before checking the owner's human flag. The efficiency scan retains the first accepted row and consumes no tie draw. Successful AI gold purchases repeat selection against the changed state. Threatened purchases debit savings in vector order. Regular purchases use the second and then the first savings category. The AI balance and the player's treasury are distinct.
- Eligible district scores tied with the current best each consume one gameplay draw with bound 2. An active reservation imposes a strict lower bound on that plot. The corresponding improvement and wonder scans exclude reserved sites outright.

## Evidence and limits

The local research in `c6-re/docs/native-arena-city-rich-score-frontier.md` and `c6-re/docs/native-arena-planning-whitelist.md` identifies the CityManager loop, priority listeners and the human purchase gate. The pinned XP2 ELF disassembly and DWARF supply the additional branches, field meanings and numeric types. The stock task bias of 80 comes from the supplied Base global parameters. The original gameplay process was not run for these checks.

Trade updates, district and terrain analysis, food curves, defender and unit scoring, job scheduling, contract-specific operations, military operations, behavior tree registration and trigger execution use host bindings. `Step` identifies the ordered analysis calls. Supply plot scores and unit efficiency rows directly when those producers are absent. The focus path directly invokes citizen reallocation and reporting without encoding a SetFocus command. Native save handles, concurrent job execution, logging and tree owner labels are outside this implementation. Production and purchases retain their existing eligibility, placement and creation limits.
