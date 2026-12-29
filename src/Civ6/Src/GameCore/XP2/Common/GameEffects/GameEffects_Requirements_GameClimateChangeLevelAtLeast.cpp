#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_GameClimateChangeLevelAtLeast.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/GameClimateLevelAtLeast.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2530
void GameClimateLevelAtLeast::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f2540
bool GameClimateLevelAtLeast::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_iClimateLevel = args.GetNumericValue("Amount", GameEffects::ArgumentNumeric(0x7fffffff)).AsInt();
    if (m_iClimateLevel == 0x7fffffff) return false;

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnStarted = signals.OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x241a440
        [this](unsigned int) {
            OnTurnStarted();
        });
    return true;
}

// Linux XP2 RVA 0x23f2680
// Linux XP2 RVA 0x23f26e0
GameClimateLevelAtLeast::~GameClimateLevelAtLeast() {
    m_OnGameTurnStarted.Unsubscribe();
}

// Linux XP2 RVA 0x23f2520
const char* GameClimateLevelAtLeast::GetTypeName() {
    return "REQUIREMENT_GAME_CLIMATE_CHANGE_LEVEL_AT_LEAST";
}

// Linux XP2 RVA 0x23f2700
RequirementState GameClimateLevelAtLeast::Test() {
    return GameCore::Game::Climate::Manager::Get().GetClimateChangeLevel() >= m_iClimateLevel
        ? RequirementState::AlwaysMet : RequirementState::NotMet;
}

// Linux XP2 RVA 0x23f2730
void GameClimateLevelAtLeast::OnTurnStarted() {
    if (GameCore::Game::Climate::Manager::Get().GetClimateChangeLevel() >= m_iClimateLevel) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameClimateLevelAtLeast>> autoregGameClimateLevelAtLeast;
}
