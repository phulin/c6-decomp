#pragma once

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"

namespace GameCore::Formation {

// Linux XP2 RVA 0x20214f0
inline uint Instance::GetUnitCount() const { return m_kUnitIDList.get().size(); }

// Linux XP2 RVA 0x2021500
inline const UnitIDList& Instance::GetUnits() const { return m_kUnitIDList.get(); }

} // namespace GameCore::Formation
