#include "GameEffects/Collections/AllTeams.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233ee20
const char * AllTeams::GetTypeName() { return "COLLECTION_ALL_TEAMS"; }

// Linux XP2 RVA 0x233ee30
void AllTeams::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x233f100
void AllTeams::OnPlayerRemovedFromOrAddedToGame() {
    Invalidate();
}

} // namespace GameEffects::Collections
