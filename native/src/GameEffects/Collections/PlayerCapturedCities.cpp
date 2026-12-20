#include "GameEffects/Collections/PlayerCapturedCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x239e7b0
bool GameEffects::Collections::PlayerCapturedCities::IsStreamingCollection() const {
    return true;
}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239e790
const char * PlayerCapturedCities::GetTypeName() { return "COLLECTION_PLAYER_CAPTURED_CITIES"; }

// Linux XP2 RVA 0x239e7a0
void PlayerCapturedCities::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections
