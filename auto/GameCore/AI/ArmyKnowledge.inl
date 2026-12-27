#pragma once
#include "GameCore/AI/ArmyKnowledge.hpp"
namespace GameCore::AI {
inline void ArmyKnowledge::Uninitialize() {
    m_armySize.deallocate();
}
}
namespace GameCore::AI {
inline void ArmyKnowledge::Reset() {
    for (auto& units : m_armySize) units.clear();
}
}
namespace GameCore::AI {
inline uint ArmyKnowledge::size() const {
    return m_armySize.size();
}
}
namespace GameCore::AI {
inline GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::begin() const {
    return m_armySize.begin();
}
}
namespace GameCore::AI {
inline GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::end() const {
    return m_armySize.end();
}
}
namespace GameCore::AI {
inline ArmyKnowledge::ArmyKnowledge() = default;
}
namespace GameCore::AI {
inline ArmyKnowledge::~ArmyKnowledge() = default;
}
