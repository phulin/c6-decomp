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

The registry test checks the real IDataProvider container and verifies
value initialization, append order, duplicate registrations and destruction
using local providers. Compile probes instantiated all three AutoRegister
pairs and referenced the corresponding constructors. The actual constructors
and startup order remain pending.

InternedString in GameSummary_NewRepository.h borrows its pointer. It
normalizes null and empty input to null during construction. The five
methods at 0x2d35560 through 0x2d355b0 require no storage pool. The string
test checks pointer identity, empty inputs, byte comparisons and the sizes
of the containing Object, DataPoint and RulesetType records.
