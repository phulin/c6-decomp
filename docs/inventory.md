# Linux Gathering Storm gameplay worklist

Start with **1,167 confirmed function entries**. Another **9,038 candidates** bring
the [full worklist](../target/inventory/worklist.tsv) to **10,205 distinct XP2
RVAs**. Each row gives the complete symbol, subsystem, evidence and an available
caller or root. The confirmed subset includes functions already partly
implemented. Track implementation status separately in the [function index](functions/README.md).

A confirmed entry has an identified gameplay role from the mechanic notes,
a required game interface, a checked call site, a selected handler or the
existing Linux research. For a candidate, check its state reads and writes,
conditional availability and RNG before porting it. A registration can point
at a fallback, a getter can collapse into field access, and multiple native
predicates can belong in one simulation method.

## Which functions to connect first

| Group | XP2 entry RVAs and dependencies |
|---|---|
| Start and advance a round | `Initializer::InitializeNewGame` `0x29f6380`, `Game::Processor::Update` `0x2a0cb70`, `BeginTurn` `0x2a0c460`, XP2 `DoBeginTurn` `0x2d77fa0` via site `0x2a0c6d3`, `EndTurn` `0x2a0c750`. The XP2 override dispatches map, trade, Great People, fallout, relations, eras, emergency, Congress and economy work. |
| Run a player activation | `Player::Processor::DoTurnActivate` `0x2b5ac00` calls `TurnManager::DoTurnActivate` `0x2ba0b60`. Its calls include score `0x2b7bf10`, research `0x2b8a950`, treasury `0x2b99d30`, deals `0x2c75470`, culture `0x2a71e10`, religion `0x2b5f430`, units `0x2ba7360` and each city's activation `0x28c8f50`. See the ordered sites in `edges.tsv` for the other branches. |
| Finish a building and grow the city | City activation calls `BuildQueue::DoTurnActivate` `0x285e1b0` before `Growth::DoCityGrowth` `0x288a2b0`. Follow `DoBuilds` `0x284dea0`, `CheckIfBuildingFinished` `0x2858e80` and `PostCreateBuilding` `0x2859570` into location `0x2864270` and yield grants `0x2b31b00`. Resolve `CalculateYield` `0x2894ea0` and `0x2894ee0`, consumption `0x2be3380`, `AddGrowth` `0x288a900`, population `0x2894cf0`, citizen count `0x286fb30` and religion `0x28c3590`. |
| Expose player decisions | City decisions `0x2a5b290`, update blockers `0x2b5bd70`, notification update `0x2d2f360`, select blocker `0x2d31060`. For research, query progress `0x2b8b080` and calculate turns `0x2d57990`. |
| Validate and execute movement | `Manager::CanStart` `0x2da20f0` dispatches at `0x2da2305` to Move To `0x2da4a50` or Skip Turn `0x2dac950`. Message dispatch at `0x2d24679` selects `UnitOperation::Execute` `0x2d28a00`. Follow Add `0x2da1a20`, InsertAtEnd `0x2da25e0`, Activate `0x2da2790`, Continue `0x2da1d70`, then Move To Update `0x2da4380` via site `0x2da1ffe`. Include `Movement::PathValid` `0x2946a80` and failure paths. |
| Resolve world actions | Barbarian and Free Cities activation start at `0x282f980` and `0x294e1f0`. Combat results `0x28cf960`, unit damage calculation `0x2bd8b80`, parameterized damage `0x2bd8980`, damage changes `0x2c27630` and death requests `0x26aeff0` are separate contracts. |
| End the game | `VictoryManager::InitializePlayer` `0x2a32420` installs callbacks `0x2a34540` and `0x2a34650` for team victory `0x2a337c0` and player defeat `0x2a32df0`. Check default defeat `0x237d810`, invalidation `0x233a290` and requirement-set changes `0x2337510`. |

The call sites show possible order. Conditions, early returns and asynchronous
callbacks still need individual checks. The Granary test supplies plot food,
worker choices and production rates. The damage formula alone cannot resolve
an attack. Preserve state and RNG on both accepted and rejected actions.

## Function counts

Each RVA has one primary subsystem. Sampled entries are a subset of the total.

| Subsystem | Confirmed | Candidate | Total | Sampled |
|---|---:|---:|---:|---:|
| NPCs | 9 | 122 | 131 | 28 |
| cities and districts | 22 | 467 | 489 | 186 |
| city growth and economy | 64 | 200 | 264 | 96 |
| climate and events | 4 | 192 | 196 | 40 |
| combat | 22 | 372 | 394 | 27 |
| commands | 280 | 78 | 358 | 45 |
| diplomacy and congress | 58 | 934 | 992 | 149 |
| effects and requirements | 13 | 3,263 | 3,276 | 119 |
| map and geometry | 61 | 882 | 943 | 187 |
| movement and sight | 74 | 247 | 321 | 131 |
| players and governors | 16 | 489 | 505 | 123 |
| production | 70 | 111 | 181 | 34 |
| religion | 3 | 180 | 183 | 27 |
| research and civics | 137 | 247 | 384 | 114 |
| setup and randomness | 29 | 43 | 72 | 8 |
| treasury and trade | 62 | 338 | 400 | 80 |
| turns and decisions | 124 | 54 | 178 | 88 |
| units | 60 | 411 | 471 | 123 |
| victory | 36 | 46 | 82 | 18 |
| world and rules | 23 | 362 | 385 | 78 |
| **Total** | **1,167** | **9,038** | **10,205** | **1,701** |

## Scope and gaps

* The stock XP2 rules fixture maps 870 of 871 referenced effect, requirement
  and collection types to native classes. They account for 3,133 worklist
  entries, including callbacks. The exception is
  `REQUIREMENT_PLAYER_HAS_AT_LEAST_DIPLO_VIS_LEVEL`. Configuration does not
  establish that a rule runs in every game.
* The prior native registry resolves 63 active unit operation types. Their
  five checked slots share implementations, giving 172 confirmed targets
  and four unresolved script targets. Other conditional handlers and
  virtual methods without resolved callers remain candidates or unresolved.
* External inputs supply major-player choices. Include relevant NPC behavior,
  state changes surrounding policy decisions, and notifications that affect
  legality or turn completion. Leave UI, transport, scoring of external
  policy choices and generic infrastructure outside the worklist. Keep
  shared Q8 arithmetic semantics wherever callers depend on them.
* Of 4,319 XP2 entries in the two stack samples, 1,701 appear in the worklist.
  Those include 181 candidates missing from the static paths. Another 7,851
  worklist entries have a static path only, and 653 have neither a path nor
  a sample. Those include prior evidence, configured callbacks and overrides.
  Sampling cannot prove absence. Script coverage includes the supplied XP2
  Pangaea, Continents and World Congress paths. Other maps, additional
  modes, indirect calls and multiplayer behavior may change the set.
* The wider [classification](../target/inventory/functions.tsv) retains
  3,855 unresolved entries, 37,507 shared entries, 479 exclusions and
  127 presentation entries. Shared code can contain required behavior.
  Unresolved sites in the wider graph include 8,641 indirect calls and
  1,088 indirect jumps. Neither figure counts distinct missing functions.

The inventory checks every `docs/functions/*.tsv` RVA against the XP2
symbol table. The `implementation-index` tag keeps those entries visible in
`functions.tsv` independently of their scope and implementation status.
For example, the geometry, stockpile and policy notes establish the queries
at `0x2d613f0`, `0x2b6d0f0` and `0x2a74490`. The blocking notes cover
`ChooseCityProduction::IsDuplicate` at `0x2d297f0` inside the documented
`0x2d297a0–0x2d29870` range. The victory manager destructor at `0x2a31af0`
is classified as shared lifetime management.

## Reproduce and inspect

Use Python 3.11 or later and GNU binutils from the project root. On a new
checkout first regenerate the optional annotation index for the counts above.
This reads an isolated temporary copy of the supplied Linux project.

```sh
GHIDRA_INSTALL_DIR=/home/phulin/c6/.tools/ghidra_12.2_PUBLIC \
  /home/phulin/c6/.tools/ghidra-venv/bin/python tools/inventory_annotations.py
python3 tools/inventory.py
cd target/inventory
awk -F '\t' '$2=="confirmed" && $12=="production" {print $1,$15}' worklist.tsv
awk -F '\t' '$5!="" && $8+$9==0 {print $1,$6,$7,$15}' worklist.tsv
awk -F '\t' '$5=="" && $8+$9>0 {print $1,$15}' worklist.tsv
awk -F '\t' '$1=="0x2ba0b60"' edges.tsv
```

The last three queries show static paths without samples, samples without
static paths and calls from player activation. Follow `parent` and `site`
in `functions.tsv` for a shortest static path. `samples-*.tsv` gives example
XP2 stack paths. The frame totals count stack appearances, not invocations.
`dispatch.tsv` lists resolved slots and operation IDs. `lua.tsv` and
`scripts.tsv` distinguish emitters, registrations and script references.

The supplied `c6-re` revision and XP2 image are pinned in [HANDOFF](../HANDOFF.md).
The Linux evidence under `c6-re/evidence/linux` and the annotation index
identify 7,388 prior entries, 2,022 on the worklist. See `prior.tsv` for
individual matches. `audited` means a byte-range hash matched, `referenced`
means a named XP2 report supplied a note or decompilation reference, and
`annotated` uses a long non-symbol comment inside the entry. These tags alone
do not establish a gameplay role. The operation registry, legality and
aftermath, RNG inventory, phase-one dispatch, local reporting and archive
reviews, Lua callback inventory and runtime trace supply additional checks.
The stock SQLite fixture is under
`c6-re/artifacts/linux-rules/mod-activation-xp2-constructor-final-1`.
The two stack inputs are under `c6-native-arena/artifacts` in
`accepted-inline-stack-perf-100r` and `current-stack-perf-record-95r-seed1`.
Generated tables and the input hashes in `summary.json` stay under `target/`.
