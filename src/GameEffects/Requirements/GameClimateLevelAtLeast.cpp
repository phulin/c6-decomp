#include "GameEffects/Requirements/GameClimateLevelAtLeast.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x262e490
GameClimateLevelAtLeast::GameClimateLevelAtLeast(Simulation::Requirements::GameConditions& data) : data_(&data) {}

// Linux XP2 RVA 0x23f2680
// Linux XP2 RVA 0x23f26e0
GameClimateLevelAtLeast::~GameClimateLevelAtLeast() { if (m_OnGameTurnStarted) m_OnGameTurnStarted(); }

// Linux XP2 RVA 0x23f2530
void GameClimateLevelAtLeast::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
