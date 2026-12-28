#include "GameEffects/Requirements/GameTurnMaxReached.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Requirements/GameTurnMaxReached.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a720
const char * GameTurnMaxReached::GetTypeName() { return "REQUIREMENT_GAME_TURN_MAX_REACHED"; }

// Linux XP2 RVA 0x237a730
void GameTurnMaxReached::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237a9d0
GameEffects::RequirementState GameTurnMaxReached::Test() {
    return IsTurnLimitReached();
}

// Linux XP2 RVA 0x237a9e0
void GameTurnMaxReached::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x237a950
// Linux XP2 RVA 0x237a9b0
GameTurnMaxReached::~GameTurnMaxReached() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237a8a0
bool GameTurnMaxReached::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x23ffc90
        [this](GameCore::Player::Instance* const&) {
            OnGameTurnIncremented();
        });
    return true;
}

// Linux XP2 RVA 0x237a840
RequirementState GameTurnMaxReached::IsTurnLimitReached() const {
    const auto* view = GetSubject()->QueryInterface<IGameInterface>();
    if (view) {
        const auto* game = view->GetGame();
        const int turn = game->GetCurrentGameTurn();
        const int end = game->GetGameEndTurn();
        if (end <= 0)
            return RequirementState::NeverMet;
        if (turn >= end)
            return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}


// Linux XP2 RVA 0x237a740
void GameTurnMaxReached::PushTextArguments(LocalizedString& str) const {
    const auto* view = GetSubject()->QueryInterface<IGameInterface>();
    if (view) {
        str.PushArgument(view->GetGame()->GetMaxGameTurns());
        str.NameArgument(str.GetArgumentCount(), "MaxGameTurn");
        const int turn = view->GetGame()->GetCurrentGameTurn();
        str.PushArgument(turn - view->GetGame()->GetGameStartTurn());
        str.NameArgument(str.GetArgumentCount(), "ElapsedTurns");
        const auto state = IsTurnLimitReached();
        auto icon = SubRequirementState::InProgress;
        if (state == RequirementState::NeverMet) {
            icon = SubRequirementState::Failed;
        } else if (state == RequirementState::AlwaysMet) {
            icon = SubRequirementState::Completed;
        }
        str.PushArgument(SubRequirementStateIcon(icon));
        str.NameArgument(str.GetArgumentCount(), "StatusIcon");
    }
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/GameTurnMaxReached.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameTurnMaxReached>> autoregGameTurnMaxReached;
}
