#include "GameEffects/Requirements/GameClimateLevelAtLeast.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/GameClimateLevelAtLeast.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameClimateLevelAtLeast>> autoregGameClimateLevelAtLeast;
}
