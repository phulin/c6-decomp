#include "GameEffects/Collections/EmergencyCombats.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/CombatProposals.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239c2e0
void EmergencyCombats::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239c2d0
const char * EmergencyCombats::GetTypeName() { return "COLLECTION_EMERGENCY_COMBATS"; }

} // namespace GameEffects::Collections
