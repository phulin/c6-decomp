# Barbarian Clans camp entry and operations

The Linux research file `evidence/linux/tribal-village-source-resolved.txt` in
`/home/phulin/c6-re` shows the call from improvement activation at lines
757–762. The local inventory lists that call at 0x2beaa8e. The control flow
below comes from static inspection of the pinned Linux XP2 library, with
addresses and direct checks in [the function record](functions/clan_entry.tsv).
The tests use synthetic inputs. No clan results were compared against a live
engine or recorded match.

## Camp entry

The caller checks the capability and camp improvement. For non-null arguments,
entry signals the unit and sends event 0xa06c349e before testing its owner.
Human and observer players stop there. An AI constructs a raid request even
when it has no cities or its nearest city is fewer than nine tiles away. Both
cases switch to dispersal without checking the raid. At distance nine or more
a failed raid check switches to dispersal. The selected command gets one final
check. A failed second raid check ends the attempt.

Bind `ClanEntry` to city locations in roster order, observer status and the
command manager. The default AI test reads the unit's human flag. The manager
resolves command hashes 0xad4cd51e and 0x25eb8706 to indices. Execution and
validation use those indices. For live dispatch use
[`GameCore::XP2::Unit::Commands::Manager::Bind`](unit_commands.md) with a resolver for
the actor's operation manager. The final vtable call at `0x26393f7`
selects `Start`, as identified by relocation `0x3afcdc0`. The dispersal path uses `ClanDispersal` with the same
[entry rules](improvement_entry.md) and [village rewards](village.md).

## Clearing a camp

The dispersal command requires active clans, a combat unit with moves left
and a camp on the current plot. Start finishes moves before calling
`ClearCamp`. The latter also supports a null unit. It reports removal,
installs any replacement and signals destruction before incrementing
the player's camp count. The tribe lookup happens **after** replacement.
For each stolen technology still missing and unboosted, the player
receives a boost with source 9. The stolen list is copied first, so a
listener changing the tribe cannot invalidate the scan.

Faith scales with game speed even when there is no unit. The unit path
then grants command XP if eligible, applies a modified village reward
and heals. Set `reward` from command property `0x8d7ed1ab` and bind
the player's village experience view when it is positive. The XP2
instructions at `0x2639430`, `0x2639870` and `0x2d7fe20` supply the order.
The dispersal fixture is synthetic and checks both paths.

## Prices and state changes

The unit and player operations share tribe definitions, statistics, the
improvement world, treasury, and game turn. Supply the manager's economic
speed and global parameters, and the player's unit production manager for
hire and ransom. Tribe definition property keys follow the two switches at
0x263a7f0 and 0x263a880 and the raid handler at 0x2d905d0.

| Action | Interval | Conversion points | Base gold |
|---|---|---|---|
| Raid | 0xbe5fbb29 | 0xcce287cb | Camp dispersal plus treasury modifier |
| Hire | 0xa01fa79b | 0xe7296347 | Unit purchase cost times hire scalar |
| Bribe | 0x4ce8f602 | 0x3c16f937 | 0x683b9cc9 plus positive per-city charge |
| Incite | 0x32a2418e | 0xedcccd3b | 0xfd3b10bd plus the target's bribe price |
| Ransom | None | 0x1f94481c | Unit purchase cost times ransom scalar |

Hiring and ransom quantize the scalar to signed Q8 before multiplication.
Raid floors the treasury modifier to whole gold before adding the dispersal
amount. Incitement applies game speed to the sum, including the already scaled
bribe. The raid cooldown uses raw turns. Other intervals use game speed.
Conversion changes use the unscaled property.

Bind the [player operation registry](player_operations.md) bribe factory
to a new `GameCore::Player::Operations::BribeClan` with the shared `ClanOperations`.
The request copies all parameters. Supply plot key 0x0d893a64 as a 32-bit
scalar. Missing or non-scalar input maps to an invalid plot locally.
The dispatch test covers insufficient funds, success, common reporting and
blocking, and a repeat attempt during cooldown.

Call the corresponding eligibility function before starting a raid or bribe.
Preview permits insufficient gold and active cooldowns. Start does not repeat
these tests. Raid finishes unit movement through the roster's formation, pays
gold, changes conversion points, stamps the tribe and player statistics, and
signals before reporting and returning to the base command. Bribe debits
gold, extends the timer, removes matching raid and attack trees in order,
changes conversion points and calls the host's expulsion handler before
recording the action and dispatching its signal and event. Supply the NPC
player, tree lookup and removal handlers, and territory expulsion. Tree
lookup provides the current trigger's optional city owner and component
owner. No entry or operation here draws random numbers directly.

## Signal subscribers

Bind `GameCore::Barbarian::ClansManager::reports` to a `ClanReports` borrowing the current initializer,
visibility and diplomatic relations. Raid only logs. Bribe sends the
remaining duration even for an AI. The [NPC turn](npc.md) dispatches expiry
when a positive timer reaches zero, and only valid human players get that
notice. The test follows ten turns and checks the gameplay stream against
ten conversion draws. Conversion, bribe and raid callbacks may observe the
updated tribe synchronously.

Hire and ransom notify other living humans who met the acting player and
see the camp or ransomed unit respectively. Incitement notifies the initiator
and a human target. Visibility of the camp determines whether the target
learns who paid. Notification payloads use tribe name indices. The log hook
uses tribe instance indices. Localization, log formatting, UI feedback and
notification delivery are outside this module. [Clan actions](clan_actions.md)
provide hire, ransom and incitement execution.
