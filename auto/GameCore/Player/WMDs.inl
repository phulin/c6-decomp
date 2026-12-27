#pragma once
#include "GameCore/Player/WMDs.hpp"
#include "FAutoVariableAccess.inl"
#include "Types/Vector.inl"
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
