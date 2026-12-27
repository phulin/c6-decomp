#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Player { class TreeManagement; }
namespace Serialization {
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::TreeManagement &);
}

namespace GameCore::Player {

class TreeManagement {
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::TreeManagement &);
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_treeDepth;
    int m_maxDepth;
    int m_currentDepth;
public:
    // XP2 declaration 0x2ba0aa0
    TreeManagement();
    // XP2 declaration 0x2ba0ac0
    ~TreeManagement() = default;
    // XP2 declaration 0x2ba0ad0
    void CompleteItem(int item);
    // XP2 declaration 0x2ba0af0
    int GetPercentThroughTree() const;
    // XP2 declaration 0x2ba0a40
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
