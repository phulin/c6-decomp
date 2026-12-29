#pragma once

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"

namespace GameCore {

// Linux XP2 template IndexList.~IndexList
template<class T, class C, const C& (*F)(), class E>
IndexList<T, C, F, E>::~IndexList() = default;

} // namespace GameCore
