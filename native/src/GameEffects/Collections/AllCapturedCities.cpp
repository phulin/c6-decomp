#include "GameEffects/Collections/AllCapturedCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x233e600
bool GameEffects::Collections::AllCapturedCities::IsStreamingCollection() const {
    return true;
}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233e5e0
const char * AllCapturedCities::GetTypeName() { return "COLLECTION_ALL_CAPTURED_CITIES"; }

// Linux XP2 RVA 0x233e5f0
void AllCapturedCities::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections
