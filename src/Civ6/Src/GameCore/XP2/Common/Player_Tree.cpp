#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Tree.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Tree.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba0aa0
TreeManagement::TreeManagement()
    : m_maxDepth(0), m_currentDepth(0) {}

} // namespace GameCore::Player

namespace GameCore::Player {
TreeManagement::~TreeManagement() = default;
}
