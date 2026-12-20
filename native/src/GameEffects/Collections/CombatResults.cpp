#include "GameEffects/Collections/CombatResults.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x233fb10
bool GameEffects::Collections::CombatResults::IsStreamingCollection() const {
    return true;
}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233fad0
const char * CombatResults::GetTypeName() { return "COLLECTION_COMBAT_RESULTS"; }

// Linux XP2 RVA 0x233fae0
void CombatResults::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("CombatResults");
    info.Description("A collection of all combat results.");
    info.ContextInterface<GameEffects::IGameInterface>();
    info.SubjectInterface<GameEffects::ICombatResultsInterface>();
}

} // namespace GameEffects::Collections
