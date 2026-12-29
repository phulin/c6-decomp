#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_GameTurnMaxReached.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/VictoryRequirements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"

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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameTurnMaxReached>> autoregGameTurnMaxReached;
}
