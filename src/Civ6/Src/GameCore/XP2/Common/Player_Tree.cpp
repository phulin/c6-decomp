#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Tree.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/TreeManagement.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba0aa0
TreeManagement::TreeManagement()
    : m_maxDepth(0), m_currentDepth(0) {}

} // namespace GameCore::Player

namespace GameCore::Player {
TreeManagement::~TreeManagement() = default;
}
