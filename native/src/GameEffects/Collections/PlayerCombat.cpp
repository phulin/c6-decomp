#include "GameEffects/Collections/PlayerCombat.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/CombatProposals.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23413c0
void PlayerCombat::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23413b0
const char * PlayerCombat::GetTypeName() { return "COLLECTION_PLAYER_COMBAT"; }

} // namespace GameEffects::Collections
