#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerFinishedResearch.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDistrictThreshold.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerTypeMatches.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFinishedResearch>> autoregPlayerFinishedResearch;
}
