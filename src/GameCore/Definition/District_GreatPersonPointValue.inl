#pragma once

#include "GameCore/Definition/District_GreatPersonPoint.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5950
inline const GameCore::Definition::GreatPersonClass * District_GreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

// Linux XP2 RVA 0x21d5960
inline int32 District_GreatPersonPoint::GetPointsPerTurn() const {
    return m_PointsPerTurn;
}

} // namespace GameCore::Definition
