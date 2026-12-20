#include "GameEffects/Collections/MajorOpposingTeams.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2340120
const char * MajorOpposingTeams::GetTypeName() { return "COLLECTION_MAJOR_OPPOSING_TEAMS"; }

} // namespace GameEffects::Collections
