#include "GameEffects/Collections/PlayerUnitCombatResults.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x239fc90
bool GameEffects::Collections::PlayerUnitCombatResults::IsStreamingCollection() const {
    return true;
}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239fc50
const char * PlayerUnitCombatResults::GetTypeName() { return "COLLECTION_PLAYER_COMBAT_RESULTS"; }

} // namespace GameEffects::Collections
