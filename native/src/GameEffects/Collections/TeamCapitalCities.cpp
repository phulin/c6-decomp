#include "GameEffects/Collections/TeamCapitalCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2342630
const char * TeamCapitalCities::GetTypeName() { return "COLLECTION_TEAM_CAPITAL_CITIES"; }

// Linux XP2 RVA 0x2342640
void TeamCapitalCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2342970
void TeamCapitalCities::OnPlayerCapitalCityChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x2342980
void TeamCapitalCities::OnPlayerRemovedFromGame() {
    Invalidate();
}

} // namespace GameEffects::Collections
