#include "GameEffects/Collections/AllCapitalCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233e1b0
const char * AllCapitalCities::GetTypeName() { return "COLLECTION_ALL_CAPITAL_CITIES"; }

// Linux XP2 RVA 0x233e1c0
void AllCapitalCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x233e540
void AllCapitalCities::OnPlayerCapitalCityChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x233e550
void AllCapitalCities::OnPlayerRemovedFromGame() {
    Invalidate();
}

} // namespace GameEffects::Collections
