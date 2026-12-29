#pragma once
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
namespace GameCore::Barbarian {
inline UniqueUnitClaimData::UniqueUnitClaimData()
    : m_eUnitType(static_cast<UnitTypes>(-1)), m_iTribeIndex(-1), m_iTurnClaimed(-1) {}
}
