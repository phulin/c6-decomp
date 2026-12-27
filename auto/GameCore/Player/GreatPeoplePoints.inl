#pragma once
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
namespace GameCore::Player {
inline const GameCore::Player::Instance & GreatPeoplePoints::GetPlayer() const {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline void GreatPeoplePoints::ChangeYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange) {
    SetYieldModifierPerEarnedGreatPerson(eYield, GetYieldModifierPerEarnedGreatPerson(eYield) + xChange);
}
}
namespace GameCore::Player {
inline int GreatPeoplePoints::GetFreeGreatPersonPoints() const {
    return m_iFreeGreatPersonPoints.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes eClass) const {
    return m_axPointsEarnedThisTurn.get().at(static_cast<size_t>(eClass));
}
}
