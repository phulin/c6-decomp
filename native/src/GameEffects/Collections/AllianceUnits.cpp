#include "GameEffects/Collections/AllianceUnits.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239ae80
void AllianceUnits::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x239b270
void AllianceUnits::OnUnitCreatedOrDestroyed() {
    Invalidate();
}

} // namespace GameEffects::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239ae70
const char * AllianceUnits::GetTypeName() { return "COLLECTION_ALLIANCE_UNITS"; }

} // namespace GameEffects::Collections
