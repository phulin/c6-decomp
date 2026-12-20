#include "GameEffects/Collections/PlayerImprovements.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23418a0
const char * PlayerImprovements::GetTypeName() { return "COLLECTION_PLAYER_IMPROVEMENTS"; }

// Linux XP2 RVA 0x23418b0
void PlayerImprovements::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections
