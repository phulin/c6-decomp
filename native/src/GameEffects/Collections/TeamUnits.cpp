#include "GameEffects/Collections/TeamUnits.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2342fd0
const char * TeamUnits::GetTypeName() { return "COLLECTION_TEAM_UNITS"; }

// Linux XP2 RVA 0x2342fe0
void TeamUnits::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2343330
void TeamUnits::OnUnitCreatedOrDestroyed() {
    Invalidate();
}

} // namespace GameEffects::Collections
