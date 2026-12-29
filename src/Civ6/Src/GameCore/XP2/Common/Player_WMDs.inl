#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::Player {
inline int WMDs::GetWMDListSize() const {
    return m_aiWMDs.get().size();
}
}
namespace GameCore::Player {
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > WMDs::GetWMDs() const {
    return m_aiWMDs.get();
}
}
