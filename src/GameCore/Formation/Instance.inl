#pragma once

#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Formation/Instance.hpp"

namespace GameCore::Formation {

// Linux XP2 RVA 0x20214f0
inline uint Instance::GetUnitCount() const { return m_kUnitIDList.get().size(); }

// Linux XP2 RVA 0x2021500
inline const UnitIDList& Instance::GetUnits() const { return m_kUnitIDList.get(); }

} // namespace GameCore::Formation
