#include "GameEffects/Requirements/PlayerIsSuzerain.hpp"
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
#include "GameCore/Player/Influence.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c0610
const char * PlayerIsSuzerain::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN"; }

// Linux XP2 RVA 0x23c0620
void PlayerIsSuzerain::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c0870
// Linux XP2 RVA 0x23c0940
PlayerIsSuzerain::~PlayerIsSuzerain() {
    m_OnPlayerGaveInfluenceTokenEventHandle.Unsubscribe();
    m_OnAllianceEndedHandle.Unsubscribe();
    m_OnAllianceStartedHandle.Unsubscribe();
    m_OnAllianceLeveledHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c0960
RequirementState PlayerIsSuzerain::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return RequirementState::NeverMet;
    const auto* minor = context->GetPlayer();
    const auto* player = subject->GetPlayer();
    if (!minor || !player || !player->IsMajor()) return RequirementState::NeverMet;
    if (minor->GetInfluence().GetSuzerain() == GameCore::PlayerTypes::NO_PLAYER)
        return RequirementState::NotMet;
    const auto suzerain = minor->GetInfluence().GetSuzerain();
    if (suzerain == player->GetID()) return RequirementState::Met;
    const auto& relations = GameCore::Game::DiplomaticRelations::Get();
    const auto shared = minor->GetInfluence().GetSuzerain();
    return relations.SharesSuzerain(shared, player->GetID()) ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
