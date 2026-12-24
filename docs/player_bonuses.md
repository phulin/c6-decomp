# Player bonuses and event responses

The effect
initializers take decoded arguments, including signed Q8 amounts.

The [startup checks](functions/player_startup.tsv) exercise a real bonus
component in the player factory. The factory creates
the component before the player initializes. Reset leaves other bonus
fields alone. Uninitialization clears the archive ID.

## Effect behavior

* District and improvement plunder use a multiplier for whole amounts
  below ten. For example, 2 becomes a 100 percent bonus and 9 becomes
  800 percent. Whole amounts of 10 or more are already percentages.
* The dispersal healing and levy token effects modify the player before
  returning false from Apply. Dispersal healing supports removal.
  Levy token removal returns false and leaves the bonus unchanged.
* A capital relocation effect updates the district and project
  independently.
* Foreign settlement unit classes and naval districts preserve duplicate
  entries. Revoking an entry checks membership, then pops the last entry.
* A combat adjacency grant sets a boolean. The levied strategic resource
  exemption uses a signed count and requires a positive value.

## Signals

Settlement grants use a snapshot of
promotion classes in order, even if a creation callback changes the list.
District construction grants at most one domain-zero unit for a matching
district. The existing stats queries choose the unit type, and the city
creation callback receives the result even if it is the missing type.

The levy handler rereads the token count after every callback. Great
Person creation grants positive favor to the unit owner using the game
speed and reason 8. The city destruction rule queries World Builder and
discards the result.
