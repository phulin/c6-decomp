# Player bonuses and event responses

[Bonuses](../include/GameCore/Player/Bonuses.hpp) borrows the initialized player.
It also holds the player's Great Person favor modifier. Keep this binding
with the player's Congress state for the player's lifetime. The effect
initializers take decoded arguments, including signed Q8 amounts.

The [startup checks](functions/player_startup.tsv) exercise a real bonus
component in the player factory. Supply a stable span of government bonus
hashes in definition order to `GameCore::Player::Bonuses::Create`. The factory creates
the component before the player initializes. At startup it binds the owner,
assigns archive type 19 to every nonscratch player and zeroes the flat
amounts, retaining duplicate definition rows. Reset leaves other bonus
fields alone. Uninitialization clears the archive ID.

## Effect behavior

The [effect checks](../tests/GameEffects/Effects/Bonuses.cpp) cover amount conversions, capital assignments and unit grants.

* District and improvement plunder use a multiplier for whole amounts
  below ten. For example, 2 becomes a 100 percent bonus and 9 becomes
  800 percent. Whole amounts of 10 or more are already percentages.
  A live player in `Simulation::UnitPillage::Player` supplies both percentage counters.
* The dispersal healing and levy token effects modify the player before
  returning false from Apply. Dispersal healing supports removal.
  Levy token removal returns false and leaves the bonus unchanged.
* A capital relocation effect updates the district and project
  independently. Removing the effect clears only the supplied fields.
* Foreign settlement unit classes and naval districts preserve duplicate
  entries. Revoking an entry checks membership, then pops the last entry.
* A combat adjacency grant sets a boolean. The levied strategic resource
  exemption uses a signed count and requires a positive value.

## Signals

The host delivers the [player subscriptions](game_components.md) to
`PlayerEvents`. A new golden age or a city on a different continent can
increase outgoing trade capacity. Settlement grants use a snapshot of
promotion classes in order, even if a creation callback changes the list.
District construction grants at most one domain-zero unit for a matching
district. The existing stats queries choose the unit type, and the city
creation callback receives the result even if it is the missing type.

The levy handler rereads the token count after every callback. Great
Person creation grants positive favor to the unit owner using the game
speed and reason 8. The city destruction rule queries World Builder and
discards the result.

The [function records](functions/player_bonuses.tsv) link to direct tests.
The [event fixture](../tests/GameCore/Player/Bonuses.cpp) exercises live trade
capacity, statistics and Congress favor. The host supplies city creation,
the token recipient service, signal delivery and the World Builder query.
The tests use synthetic state and the pinned Linux XP2 disassembly.
No original engine comparison was run.
