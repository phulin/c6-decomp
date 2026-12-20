#include "GameEffects/Collections/AllUnitDeaths.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233f190
const char * AllUnitDeaths::GetTypeName() { return "COLLECTION_ALL_UNIT_DEATHS"; }

// Linux XP2 RVA 0x233f1a0
void AllUnitDeaths::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections
