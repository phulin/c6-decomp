#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerNotInvolvedMinors.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsSuzerainOfX.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "au/GameEffects/Requirements/PlayerNotInvolvedMinors.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c19c0
const char * PlayerNotInvolvedMinors::GetTypeName() { return "REQUIREMENT_PLAYER_NOT_INVOLVED_MINORS"; }

// Linux XP2 RVA 0x23c19d0
void PlayerNotInvolvedMinors::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c1bb0
// Linux XP2 RVA 0x23c1c60
PlayerNotInvolvedMinors::~PlayerNotInvolvedMinors() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnPlayerGaveInfluenceToken.Unsubscribe();
}

// Linux XP2 RVA 0x23c1d90
void PlayerNotInvolvedMinors::OnWarDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b,
    GameCore::WarTypes) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23c1de0
void PlayerNotInvolvedMinors::OnPeaceDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23c1e30
void PlayerNotInvolvedMinors::OnPlayerGaveInfluenceToken(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference &,
    int) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a) Invalidate();
}

// Linux XP2 RVA 0x23c19e0
bool PlayerNotInvolvedMinors::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x2415b10
        [this](GameCore::Player::Instance* const& a, GameCore::Player::Instance* const& b, GameCore::WarTypes warType, bool) {
            OnWarDeclared(a, b, warType);
        });
    m_OnPeaceDeclaredHandle = signals.OnPeaceDeclared.Subscribe(
        // Linux XP2 RVA 0x2415bf0
        [this](GameCore::Player::Instance* const& a, GameCore::Player::Instance* const& b) {
            OnPeaceDeclared(a, b);
        });
    m_OnPlayerGaveInfluenceToken = signals.OnPlayerGaveInfluenceToken.Subscribe(
        // Linux XP2 RVA 0x2415cd0
        [this](
            GameCore::Player::Instance* const& a,
            GameCore::Player::Instance* const& b,
            int iTokensReceived,
            GameCore::PlayerTypes,
            bool) {
            OnPlayerGaveInfluenceToken(a, b, iTokensReceived);
        });
    return true;
}

// Linux XP2 RVA 0x23c1c80
RequirementState PlayerNotInvolvedMinors::Test() {
    GameCore::Context::Globals::GetPlayer(GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID());
    const auto subjectId = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto& subject = GameCore::Context::Globals::GetPlayer(subjectId);
    if (subject.GetDiplomacy().HasActiveDOWOnMinor() || subject.GetDiplomacy().HasConqueredMinor())
        return RequirementState::NotMet;
    for (auto id : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        const auto& player = GameCore::Context::Globals::GetPlayer(id);
        if (!player.IsMajor() && !player.IsBarbarian() && player.GetInfluence().GetSuzerain() == subjectId)
            return RequirementState::NotMet;
    }
    return RequirementState::Met;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerNotInvolvedMinors>> autoregPlayerNotInvolvedMinors;
}
