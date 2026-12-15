# Government and policy choices in sequential hotseat

Both human players in the [hotseat scenario](hotseat.md) start in Chiefdom.
Each player has a separate government, treasury, influence balance and set
of cards. The commands use decimal definition indexes or unsigned type hashes
for governments and cards. Slot numbers are zero based.

| Order | Result |
|---|---|
| `policy 0 0 0` | Player 0 places Discipline in the military slot. |
| `policy 0 3 1` | Player 0 places Urban Planning in the economic slot. |
| `government 0 1` | Player 0 adopts Autocracy once civic 1 is complete. |
| `consider-government 0` | Acknowledge the choice and refresh blocking. |
| `clear-policy 1 1` | Player 1 removes the card in slot 1. |
| `unlock-policies 1` | Pay gold to reopen changes for player 1. |
| `policies 1` | Read the state of player 1, even during another player's turn. |

The inspection line gives the current government, pending government,
anarchy end turn, price to reopen changes in whole gold, influence earned
and influence rate in Q8, then the slot count. Each slot is a pair of
slot type and card. The last two fields are the anarchy durations for
switching to Chiefdom and Autocracy respectively. A missing value or an
unavailable switch uses −1. The durations describe government eligibility
independent of whose turn it is. During anarchy editing is disabled.

## Inputs and execution

Civic 0 unlocks four starter cards. Military (type 1) takes Discipline (0)
or Survey (1). Economic (type 0) takes God King (2) or Urban Planning (3).
Chiefdom (0) has one military and one economic slot in that order.
Autocracy (1) adds two wildcards (type 4). Both owners use the archived
diplomatic slot replacement. The scenario maps Political Philosophy to its
second civic and omits intermediate prerequisites.

The driver requires a ready human with strategic commands. Government
changes check eligibility and the adoption turn. Card placement checks
availability, obsolescence and the requested slot. A clear requires an
occupied slot. The driver checks the unlock price before editing cards
and checks affordability before accepting payment. These local admission
checks keep invalid orders away from the more permissive
[XP2 receiver](civics_commands.md). Neither blocking notification vetoes
a raw end order.

* Government changes, enactment and removal go through the active cache,
  encoded CivicsCommand, queue, live receiver and human player update.
  Acknowledgement uses the cache's direct consideration setter.
* A paid unlock goes through the player operation request and message
  manager. The binding recalculates the cost at delivery. The operation
  spends gold before calling SetCivicCompletedThisTurn. An open slot or
  completion this turn gives free changes. For the short scenario, the
  speed row supplies 25 maximum, 5 minimum and 5 reduction per turn.
  Escalation is 100 percent. The driver rejects redundant zero-cost payments.
* Government signals reach the player event managers and
  [influence](influence.md). Chiefdom gives one point per activation,
  Autocracy gives three. Both award one envoy per hundred points.
* The [gameplay event handlers](functions/gameplay_events.tsv) attach and retract
  city modifiers. God King gives +1 gold and +1 faith in the capital.
  Urban Planning gives +1 production. Autocracy gives +1 to each of the
  six yields from the Palace. The scenario supplies the Palace condition,
  collection views, modifier rows and six yield definitions in archive order.
  The [native yield factories](functions/yield_effects.tsv) resolve the
  textual amounts and yield names and dispatch through city interfaces.
  Unit, wonder and government plaza building effects are outside this binding.
* Reuse starts three turns of anarchy. Research and tax run before
  culture checks for expiry. On the restoration turn, culture, faith and
  influence already see the new government. Research and tax resume on
  the following activation.

## Evidence

The supplied Linux XP2 library and
`c6-re/native/linux/small_fixture_government_setup.h` establish the
recipient, eligibility calls and packet order. The catalog rows come
from `c6-re/artifacts/linux-village-research-boost/native-3/rules/gameplay.sqlite`
opened read-only. The [command records](functions/civics_commands.tsv) and
[influence records](functions/influence.tsv) index the live cache queries,
anarchy end turn, price inputs and government definition accessors.
The session bindings, command syntax and reduced rules are local.

The archived `linux-small-city-government/frozen-5e6b0ca9/source/artifacts/native-small-city-government-1/action`
player 0 stream contains the fourth [city yield array](city_stream.md)
at byte 1180. The count is six, followed by six yield hashes paired with
signed whole changes. The archived fields in order are food, production,
gold, science, culture and faith.

| Checkpoint | Whole changes | Influence earned Q8 | Base rate Q8 |
|---|---|---:|---:|
| before | 0 0 0 0 0 0 | 768 | 256 |
| government-discipline | 0 0 0 0 0 0 | 768 | 256 |
| government-urban-planning | 0 1 0 0 0 0 | 768 | 256 |
| government-autocracy | 1 1 1 1 1 1 | 768 | 768 |

All four archived random streams have the same digest. The Autocracy
checkpoint retains both policy flags and both cards in the original slots.
The production change of one agrees with the dispatch sequence. At
`0x2a746a0` clearing retracts the cards. At `0x2a74500` and `0x2a74960`
restoration sets the active flag and fills slots without the policy
enactment dispatch at `0x2a761a4`. Government adoption at `0x2a72378`
attaches the Palace effect.

[The hotseat test](../tests/Simulation/Hotseat/Policies.cpp) compares those city
fields, slots and rates after the same choices. It checks that each
command preserves the earned balance and the three RNG streams. Its
starting balances and activation schedule differ from the archive.
The second player's choices, prices, blockers, timing of reuse and
rejections are synthetic checks. No original engine was run.

Run the optional comparison by passing the capture directory to the
C++ test. It reads 24 yield changes, ten slot records, four base rates
and the archived RNG bytes at all four checkpoints.

```sh
capture=/home/phulin/c6-re/artifacts/linux-small-city-government/frozen-5e6b0ca9
target/cpp/check_hotseat_policies "$capture/source/artifacts/native-small-city-government-1/action"
```
