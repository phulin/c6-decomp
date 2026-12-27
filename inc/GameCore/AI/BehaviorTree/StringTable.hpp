#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::BehaviorTree { struct DataEntry; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/BehaviorTree/DataTypes.hpp"
#include "String/Basic.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree { class StringTable; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::BehaviorTree::StringTable &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::BehaviorTree::StringTable &);
}

namespace GameCore::AI::BehaviorTree {

class StringTable {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::BehaviorTree::StringTable &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::BehaviorTree::StringTable &);
    using DataList = ::Types::Vector<GameCore::AI::BehaviorTree::DataEntry, ::Types::LinearAlloc::Default<1, 0> >;
    static ::String::Basic s_error;
    GameCore::AI::BehaviorTree::StringTable::DataList m_indexTable;
public:
    // XP2 declaration 0x26c42b0
    StringTable() = default;
    // XP2 declaration 0x26c42c0
    bool GetIndex(uint stringHash, GameCore::AI::BehaviorTree::DataTypes dataType, unsigned int & index);
    // XP2 declaration 0x26c43b0
    void SetIndex(uint stringHash, GameCore::AI::BehaviorTree::DataTypes dataType, unsigned int index);
    // XP2 declaration 0x26c43a0
    void Clear();
private:
    // XP2 declaration 0x26c38a0
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x26c3840
    void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::BehaviorTree
