#include "GameEffects/Collections/AllianceCombats.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/CombatProposals.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23997b0
void AllianceCombats::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23997a0
const char * AllianceCombats::GetTypeName() { return "COLLECTION_ALLIANCE_COMBATS"; }

} // namespace GameEffects::Collections
