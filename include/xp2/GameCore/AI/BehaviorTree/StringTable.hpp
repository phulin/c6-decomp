#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

class StringTable {
    // XP2 declaration 0x26c3840
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26c38a0
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x26c42b0
    StringTable();
    // XP2 declaration 0x26c42c0
    bool GetIndex(unsigned int stringHash, GameCore::AI::BehaviorTree::DataTypes dataType, unsigned int & index);
    // XP2 declaration 0x26c43a0
    void Clear();
    // XP2 declaration 0x26c43b0
    void SetIndex(unsigned int stringHash, GameCore::AI::BehaviorTree::DataTypes dataType, unsigned int index);
    // XP2 declaration 0x26c4e50
    ~StringTable();
    // XP2 declaration 0x26e75f0
    GameCore::AI::BehaviorTree::StringTable & operator=(const GameCore::AI::BehaviorTree::StringTable &);
private:
    String::Basic s_error;
    xp2::Type<"GameCore::AI::BehaviorTree::StringTable::DataList"> m_indexTable;  // 0x0
};

} // namespace xp2::GameCore::AI::BehaviorTree
