#include "GameEffects/Collections/UnitCombat.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/CombatProposals.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23433d0
void UnitCombat::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23433c0
const char * UnitCombat::GetTypeName() { return "COLLECTION_UNIT_COMBAT"; }

} // namespace GameEffects::Collections
