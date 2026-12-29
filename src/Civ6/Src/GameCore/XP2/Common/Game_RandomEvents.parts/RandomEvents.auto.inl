#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetStormPercentChance() const { return m_xStormPercentChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetDroughtPercentChance() const { return m_xDroughtPercentChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetFloodPercentChance() const { return m_xFloodPercentChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetEruptionPercentChance() const { return m_xEruptionPercentChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetFirePercentChance() const { return m_xFirePercentChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetStormClimateIncreasedChance() const { return m_xStormClimateIncreasedChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetDroughtClimateIncreasedChance() const { return m_xDroughtClimateIncreasedChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetFloodClimateIncreasedChance() const { return m_xFloodClimateIncreasedChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetEruptionClimateIncreasedChance() const { return m_xEruptionClimateIncreasedChance; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint RandomEvents::GetFireClimateIncreasedChance() const { return m_xFireClimateIncreasedChance; }
}
inline void GameCore::Game::RandomEvents::Uninitialize() {
}
namespace GameCore::Game {
inline int RandomEvents::DestroyImprovement(int plot) {
    PlayerTypes owner;
    return DestroyImprovement(plot, owner);
}
}
