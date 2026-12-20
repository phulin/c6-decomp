#include "GameEffects/Collections/AllianceDistricts.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2399ac0
void AllianceDistricts::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2399ab0
const char * AllianceDistricts::GetTypeName() { return "COLLECTION_ALLIANCE_DISTRICTS"; }

} // namespace GameEffects::Collections
