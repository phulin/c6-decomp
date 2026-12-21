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
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Influence.hpp"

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

// Linux XP2 RVA 0x23bd440
RequirementState PlayerHasGivenInfluenceTokens::Test() {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!owner || !target) return RequirementState::NotMet;
    const auto* context = owner->GetPlayer();
    const auto* subject = target->GetPlayer();
    if (!context || !subject) return RequirementState::NotMet;
    return context->GetInfluence().GetTokensReceived(subject->GetID()) >= m_MinimumTokens
        ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
