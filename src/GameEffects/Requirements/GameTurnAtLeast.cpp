#include "GameEffects/Requirements/GameTurnAtLeast.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/AllianceSharesSecretSociety.hpp"
#include "GameEffects/Requirements/PlayerEraAtLeast.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Requirements/GameTurnAtLeast.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a3d0
void GameTurnAtLeast::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237a700
GameEffects::RequirementState GameTurnAtLeast::Test() {
    return IsTurnAtLeast() ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237a500
bool GameTurnAtLeast::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_MinGameTurn = arguments.GetNumericValue("MinGameTurn", 0).AsInt();
    m_AdjustForGameSpeed = arguments.GetBooleanValue("AdjustForGameSpeed", false);
    if (m_AdjustForGameSpeed) {
        m_MinGameTurn = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
            m_MinGameTurn, GameCore::GameSpeed_ScalingTypes::SCALING_HALF);
    }
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x23ffbb0
        [this](GameCore::Player::Instance * const &) {
            OnGameTurnIncremented();
        });
    return true;
}

// Linux XP2 RVA 0x237a710
void GameTurnAtLeast::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x237a680
// Linux XP2 RVA 0x237a6e0
GameTurnAtLeast::~GameTurnAtLeast() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237a3c0
const char* GameTurnAtLeast::GetTypeName() {
    return "REQUIREMENT_GAME_TURN_ATLEAST";
}

// Linux XP2 RVA 0x237a4a0
bool GameTurnAtLeast::IsTurnAtLeast() const {
    const auto* view = GetSubject()->QueryInterface<IGameInterface>();
    if (view) {
        const int turn = view->GetGame()->GetCurrentGameTurn();
        if (turn - view->GetGame()->GetGameStartTurn() >= m_MinGameTurn) return true;
    }
    return false;
}


// Linux XP2 RVA 0x237a3e0
void GameTurnAtLeast::PushTextArguments(LocalizedString& str) const {
    const auto* view = GetSubject()->QueryInterface<IGameInterface>();
    if (view) {
        const int turn = view->GetGame()->GetCurrentGameTurn();
        str.PushArgument(turn - view->GetGame()->GetGameStartTurn());
        str.NameArgument(str.GetArgumentCount(), "ElapsedTurns");
        str.PushArgument(SubRequirementStateIcon(IsTurnAtLeast() ? SubRequirementState::Completed : SubRequirementState::InProgress));
        str.NameArgument(str.GetArgumentCount(), "StatusIcon");
    }
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/GameTurnAtLeast.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameTurnAtLeast>> autoregGameTurnAtLeast;
}
