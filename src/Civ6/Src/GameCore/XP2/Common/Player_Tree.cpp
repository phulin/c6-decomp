#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Tree.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba0aa0
TreeManagement::TreeManagement()
    : m_maxDepth(0), m_currentDepth(0) {}

TreeManagement::~TreeManagement() = default;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

namespace Serialization {

// Linux XP2 RVA 0x2ba09c0
IStream& operator>>(IStream& stream, GameCore::Player::TreeManagement& value) {
    int version;
    stream >> version;
    stream >> value.m_currentDepth;
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba0ad0
void TreeManagement::CompleteItem(int item) {
    m_currentDepth = std::max(m_treeDepth[item], m_currentDepth);
}

// Linux XP2 RVA 0x2ba0af0
int TreeManagement::GetPercentThroughTree() const {
    if (!m_maxDepth) return 0;
    const int scaled = static_cast<int>(static_cast<unsigned int>(m_currentDepth) * 100u);
    return scaled / m_maxDepth;
}

} // namespace GameCore::Player
