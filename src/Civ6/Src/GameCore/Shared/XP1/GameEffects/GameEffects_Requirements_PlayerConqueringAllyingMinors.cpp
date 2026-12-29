#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerConqueringAllyingMinors.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "au/GameEffects/Requirements/PlayerConqueringAllyingMinors.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b8f60
const char * PlayerConqueringAllyingMinors::GetTypeName() { return "REQUIREMENT_PLAYER_CONQUERING_ALLYING_MINORS"; }

// Linux XP2 RVA 0x23b8f70
void PlayerConqueringAllyingMinors::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b9150
// Linux XP2 RVA 0x23b9200
PlayerConqueringAllyingMinors::~PlayerConqueringAllyingMinors() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnPlayerGaveInfluenceToken.Unsubscribe();
}

// Linux XP2 RVA 0x23b9340
void PlayerConqueringAllyingMinors::OnWarDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b,
    GameCore::WarTypes) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23b9390
void PlayerConqueringAllyingMinors::OnPeaceDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23b93e0
void PlayerConqueringAllyingMinors::OnPlayerGaveInfluenceToken(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference &,
    int) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a) Invalidate();
}

// Linux XP2 RVA 0x23b8f80
bool PlayerConqueringAllyingMinors::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x2412330
        [this](GameCore::Player::Instance* const& a, GameCore::Player::Instance* const& b, GameCore::WarTypes warType, bool) {
            OnWarDeclared(a, b, warType);
        });
    m_OnPeaceDeclaredHandle = signals.OnPeaceDeclared.Subscribe(
        // Linux XP2 RVA 0x2412410
        [this](GameCore::Player::Instance* const& a, GameCore::Player::Instance* const& b) {
            OnPeaceDeclared(a, b);
        });
    m_OnPlayerGaveInfluenceToken = signals.OnPlayerGaveInfluenceToken.Subscribe(
        // Linux XP2 RVA 0x24124f0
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

// Linux XP2 RVA 0x23b9220
RequirementState PlayerConqueringAllyingMinors::Test() {
    const auto observer = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    GameCore::Context::Globals::GetPlayer(observer);
    const auto player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto& subject = GameCore::Context::Globals::GetPlayer(player);
    if (subject.GetDiplomacy().HasActiveDOWOnMinor() || subject.GetDiplomacy().HasConqueredMinor())
        return RequirementState::Met;
    for (auto id : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        const auto& other = GameCore::Context::Globals::GetPlayer(id);
        if (!other.IsMajor() && !other.IsBarbarian() && other.GetInfluence().GetSuzerain() == player)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerConqueringAllyingMinors>> autoregPlayerConqueringAllyingMinors;
}
