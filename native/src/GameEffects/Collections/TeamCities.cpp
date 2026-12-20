#include "GameEffects/Collections/TeamCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239fec0
const char * TeamCities::GetTypeName() { return "COLLECTION_TEAM_CITIES"; }

// Linux XP2 RVA 0x239fed0
void TeamCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a0220
void TeamCities::OnCityBuiltOrDestroyed() {
    Invalidate();
}

} // namespace GameEffects::Collections
