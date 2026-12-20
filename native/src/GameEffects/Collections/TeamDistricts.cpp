#include "GameEffects/Collections/TeamDistricts.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23a02c0
const char * TeamDistricts::GetTypeName() { return "COLLECTION_TEAM_DISTRICTS"; }

// Linux XP2 RVA 0x23a02d0
void TeamDistricts::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a0630
void TeamDistricts::OnDistrictConstructedOrDestroyed() {
    Invalidate();
}

} // namespace GameEffects::Collections
