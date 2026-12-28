#include "GameEffects/Requirements/PlayerFinishedResearch.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "au/GameEffects/Requirements/PlayerFinishedResearch.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237eaa0
const char * PlayerFinishedResearch::GetTypeName() { return "REQUIREMENT_PLAYER_FINISHED_RESEARCH"; }

// Linux XP2 RVA 0x237eab0
void PlayerFinishedResearch::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237eac0
bool PlayerFinishedResearch::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_TechCivicDifferential = args.GetNumericValue(
        "TechCivicDifferential", FixedPointT<8>(0)).AsInt();

    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnTechnologyResearchedHandle = signals_.OnTechnologyResearched.Subscribe(
        // Linux XP2 RVA 0x2400b30
        [this](GameCore::Player::Instance * player, GameCore::TechTypes tech) {
            if (player) OnTechnologyResearched(player, tech);
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnCivicCulturevatedHandle = signals_.OnCivicCulturevated.Subscribe(
        // Linux XP2 RVA 0x2400c10
        [this](GameCore::Player::Instance * player, GameCore::CivicTypes civic) {
            if (player) OnCivicCulturevated(player, civic);
        });
    }
    return true;
}

// Linux XP2 RVA 0x237ec80
// Linux XP2 RVA 0x237ed00
PlayerFinishedResearch::~PlayerFinishedResearch() {
    m_OnTechnologyResearchedHandle.Unsubscribe();
    m_OnCivicCulturevatedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237ed20
RequirementState PlayerFinishedResearch::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const int a = context->GetTechs().GetNumTechsResearched(false) +
                  context->GetCulture().GetNumCivicsCompleted(false);
    const int b = subject->GetTechs().GetNumTechsResearched(false) +
                  subject->GetCulture().GetNumCivicsCompleted(false);
    if (a > 0 || b > 0) {
        if (m_TechCivicDifferential > 0) {
            if (b >= a + m_TechCivicDifferential) return RequirementState::Met;
        } else if (a >= b - m_TechCivicDifferential) {
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x237edf0
void PlayerFinishedResearch::OnTechnologyResearched(
    const GameCore::Player::Instance * player, GameCore::TechTypes) {
    const auto * context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto * subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID() || subject->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x237ee80
void PlayerFinishedResearch::OnCivicCulturevated(
    const GameCore::Player::Instance * player, GameCore::CivicTypes) {
    const auto * context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto * subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID() || subject->GetID() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerFinishedResearch.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFinishedResearch>> autoregPlayerFinishedResearch;
}
