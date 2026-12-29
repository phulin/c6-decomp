#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsAtPeace.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlayerIsAtPeace.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23be650
const char * PlayerIsAtPeace::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_PEACE"; }

// Linux XP2 RVA 0x23be660
void PlayerIsAtPeace::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23be670
bool PlayerIsAtPeace::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor arguments(parameters);
    m_minNumberTurns = arguments.GetNumericValue("Min Turns", -1).AsInt();
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnWarDeclaredHandle = signals_.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x2414940
        [this](GameCore::Player::Instance* const& a,
               GameCore::Player::Instance* const& b,
               GameCore::WarTypes warType,
               bool) {
            OnWarDeclared(a, b, warType);
        });
    }
    // Linux XP2 RVA 0x2414a20
    const auto changed = [this](GameCore::Player::Instance* const& a,
                                GameCore::Player::Instance* const& b) {
        OnPeaceDeclared(a, b);
    };
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnPeaceDeclaredHandle = signals_.OnPeaceDeclared.Subscribe(changed);
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnPlayerMetHandle = signals_.OnPlayersMet.Subscribe(changed);
    }
    if (m_minNumberTurns > 0)
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_OnPlayerTurnStartedHandle = signals_.OnPlayerTurnStarted.Subscribe(
            // Linux XP2 RVA 0x2414b00
            [this](GameCore::Player::Instance* const& player) {
                OnTurnStarted(player);
            });
        }
    return true;
}

// Linux XP2 RVA 0x23be940
// Linux XP2 RVA 0x23bea10
PlayerIsAtPeace::~PlayerIsAtPeace() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnPlayerMetHandle.Unsubscribe();
    m_OnPlayerTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bea30
RequirementState PlayerIsAtPeace::Test() {
    const auto* owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (owner->IsAtWarWith(player->GetID()) || !owner->GetDiplomacy().HasMet(player->GetID()))
        return RequirementState::NotMet;

    if (m_minNumberTurns >= 0) {
        const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        const int changed = owner->GetDiplomacy().GetAtWarChangeTurn(player->GetID());
        if (turn - changed < m_minNumberTurns) return RequirementState::NotMet;
    }
    return RequirementState::Met;
}

// Linux XP2 RVA 0x23beb00
void PlayerIsAtPeace::OnWarDeclared(
    const GameEffects::PlayerReference& a,
    const GameEffects::PlayerReference& b,
    GameCore::WarTypes) {
    const auto* owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((owner == a || owner == b) && (player == a || player == b)) Invalidate();
}

// Linux XP2 RVA 0x23beb80
void PlayerIsAtPeace::OnPeaceDeclared(
    const GameEffects::PlayerReference& a,
    const GameEffects::PlayerReference& b) {
    const auto* owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((owner == a || owner == b) && (player == a || player == b)) Invalidate();
}

// Linux XP2 RVA 0x23bec00
void PlayerIsAtPeace::OnTurnStarted(const GameEffects::PlayerReference& player) {
    const auto* owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (owner == player) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAtPeace>> autoregPlayerIsAtPeace;
}
