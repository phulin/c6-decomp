#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_GameTurnAtLeast.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_AllianceSharesSecretSociety.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerEraAtLeast.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a3c0
const char* GameTurnAtLeast::GetTypeName() {
    return "REQUIREMENT_GAME_TURN_ATLEAST";
}

// Linux XP2 RVA 0x237a3d0
void GameTurnAtLeast::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237a3e0
void GameTurnAtLeast::PushTextArguments(LocalizedString& str) const {
    const auto* view = GetSubject()->QueryInterface<IGameInterface>();
    if (view) {
        const int elapsedTurns = view->GetGame()->GetCurrentGameTurn() - view->GetGame()->GetGameStartTurn();
        str.PushArgument(elapsedTurns);
        str.NameArgument(str.GetArgumentCount(), "ElapsedTurns");
        const auto reqStatus = IsTurnAtLeast() ? SubRequirementState::Completed : SubRequirementState::InProgress;
        const char* statusIconName = SubRequirementStateIcon(reqStatus);
        str.PushArgument(statusIconName);
        str.NameArgument(str.GetArgumentCount(), "StatusIcon");
    }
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

// Linux XP2 RVA 0x237a680
// Linux XP2 RVA 0x237a6e0
GameTurnAtLeast::~GameTurnAtLeast() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237a700
GameEffects::RequirementState GameTurnAtLeast::Test() {
    return IsTurnAtLeast() ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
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

// Linux XP2 RVA 0x237a710
void GameTurnAtLeast::OnGameTurnIncremented() {
    Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameTurnAtLeast>> autoregGameTurnAtLeast;

} // namespace
