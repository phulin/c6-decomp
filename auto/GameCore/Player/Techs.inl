#pragma once
#include "GameCore/Player/Techs.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Techs.hpp"
namespace GameCore::Player {
inline const GameCore::Player::Techs::ResearchQueue & Techs::GetResearchQueue() const {
    return m_kResearchQueue.get();
}
}
namespace GameCore::Player {
inline void Techs::ChangeFreeTechBoostWonderEra(int iChange) {
    m_iFreeTechBoostWonderEra.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Techs::ChangeModifiedBoost(int iBoost) {
    m_iModifiedBoost.edit() += iBoost;
}
}
namespace GameCore::Player {
inline void Techs::ChangeScienceRateChange(GameCore::FixedPoint xDelta) {
    SetScienceRateChange(GetScienceRateChange() + xDelta);
}
}
