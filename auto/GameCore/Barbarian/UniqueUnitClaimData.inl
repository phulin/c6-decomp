#pragma once
#include "GameCore/Barbarian/UniqueUnitClaimData.hpp"
namespace GameCore::Barbarian {
inline UniqueUnitClaimData::UniqueUnitClaimData()
    : m_eUnitType(static_cast<UnitTypes>(-1)), m_iTribeIndex(-1), m_iTurnClaimed(-1) {}
}
