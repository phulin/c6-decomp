#include "GameEffects/Collections/TeamCapturedCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2342a30
bool GameEffects::Collections::TeamCapturedCities::IsStreamingCollection() const {
    return true;
}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2342a10
const char * TeamCapturedCities::GetTypeName() { return "COLLECTION_TEAM_CAPTURED_CITIES"; }

// Linux XP2 RVA 0x2342a20
void TeamCapturedCities::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections
