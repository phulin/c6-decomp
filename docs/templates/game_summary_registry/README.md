# Game summary registration

GameSummary_DataProviders.h lines 26 and 46 identify Registry and the
two-parameter AutoRegister. The three constructor tail jumps call the
matching Register specialization. Each registration fetches the same
function-local vector before allocating and zeroing 40 bytes, constructing
its provider, then appending the concrete pointer to a unique owner.
The slow path takes the raw pointer. As in XP2, failure to grow the vector
can leave that allocation unowned. Substituting the concrete provider and
normalizing call relocations and branch destinations gives [three assembly
groups](archetypes.tsv) for the [seven addresses](addresses.tsv).

The five
methods at 0x2d35560 through 0x2d355b0 require no storage pool.
