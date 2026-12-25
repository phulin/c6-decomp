#pragma once

#include "GameCore/Cache/Unit/Instance.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x278a580
inline uint Instance::GetID() const {
    return m_kConstants.m_id;
}

} // namespace GameCore::Cache::Unit
