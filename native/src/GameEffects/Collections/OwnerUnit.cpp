#include "GameEffects/Collections/OwnerUnit.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2340e40
const char * OwnerUnit::GetTypeName() { return "COLLECTION_OWNER_UNIT"; }

} // namespace GameEffects::Collections
