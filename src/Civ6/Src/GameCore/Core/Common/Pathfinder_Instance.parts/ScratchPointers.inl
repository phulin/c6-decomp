#pragma once

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2949bf0
inline void Instance::SetScratchPointer1(void * value) { m_pScratchPtr1 = value; }

// Linux XP2 RVA 0x294ab80
inline void Instance::SetScratchPointer2(void * value) { m_pScratchPtr2 = value; }

} // namespace GameCore::Pathfinder
