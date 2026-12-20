#include "GameEffects/Collections/EmergencyCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239bce0
void EmergencyCities::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239bcd0
const char * EmergencyCities::GetTypeName() { return "COLLECTION_EMERGENCY_CITIES"; }

} // namespace GameEffects::Collections
