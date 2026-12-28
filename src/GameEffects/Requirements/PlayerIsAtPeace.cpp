#include "GameEffects/Requirements/PlayerIsAtPeace.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsAtPeace.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAtPeace>> autoregPlayerIsAtPeace;
}
