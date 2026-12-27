#include "GameCore/AI/TacticalUnit.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "au/GameCore/AI/TacticalUnit.cpp.h"











// Linux XP2 RVA 0x21a3c10
void GameCore::AI::TacticalUnit::SetExpectedTargetDamage(int damage) {
    this->m_expectedTargetDamage = damage;
}

// Linux XP2 RVA 0x21a3c20
void GameCore::AI::TacticalUnit::SetExpectedSelfDamage(int damage) {
    this->m_expectedSelfDamage = damage;
}

// Linux XP2 RVA 0x21a6d40
int GameCore::AI::TacticalUnit::GetMovesToTarget() const {
    return m_iMovesToTarget;
}

namespace GameCore::AI {











} // namespace GameCore::AI

namespace GameCore::AI {



} // namespace GameCore::AI
