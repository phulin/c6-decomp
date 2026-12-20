#include "GameEffects/Requirements/PlayerHasGivenInfluenceTokens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bd270
const char * PlayerHasGivenInfluenceTokens::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GIVEN_INFLUENCE_TOKENS"; }

// Linux XP2 RVA 0x23bd280
void PlayerHasGivenInfluenceTokens::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bd3c0
// Linux XP2 RVA 0x23bd420
PlayerHasGivenInfluenceTokens::~PlayerHasGivenInfluenceTokens() {
    m_OnPlayerGaveInfluenceTokenEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
