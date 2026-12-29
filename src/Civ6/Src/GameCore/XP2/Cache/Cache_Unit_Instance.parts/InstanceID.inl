#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x278a580
inline uint Instance::GetID() const {
    return m_kConstants.m_id;
}

} // namespace GameCore::Cache::Unit
