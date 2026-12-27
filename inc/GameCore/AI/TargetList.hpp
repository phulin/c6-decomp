#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { struct AiTarget; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI { class TargetList; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::TargetList &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::TargetList &);
}

namespace GameCore::AI {

class TargetList {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::TargetList &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::TargetList &);
    using AiTargets = ::Types::Vector<GameCore::AI::AiTarget, ::Types::LinearAlloc::Default<1, 0> >;
    using iterator = ::Types::Vector<GameCore::AI::AiTarget, ::Types::LinearAlloc::Default<1, 0> >::iterator;
public:
    using const_iterator = ::Types::Vector<GameCore::AI::AiTarget, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
private:
    GameCore::AI::TargetList::AiTargets m_targets;
public:
    // XP2 declaration 0x21a8c80
    TargetList() = default;
    // XP2 declaration 0x21a8ce0
    TargetList(GameCore::AI::TargetList && rhs);
    // XP2 declaration 0x21a8d30
    GameCore::AI::TargetList & operator=(GameCore::AI::TargetList && rhs);
    TargetList(const GameCore::AI::TargetList &);
    // XP2 declaration 0x21ad8c0
    GameCore::AI::TargetList & operator=(const GameCore::AI::TargetList & rhs);
    // XP2 declaration 0x21a8ca0
    // XP2 declaration 0x21a8cc0
    virtual ~TargetList() = default;
    // XP2 declaration 0x21acb30
    GameCore::AI::TargetList::iterator begin();
    // XP2 declaration 0x20e2eb0
    GameCore::AI::TargetList::const_iterator begin() const;
    // XP2 declaration 0x21acb40
    GameCore::AI::TargetList::iterator end();
    // XP2 declaration 0x20e2ec0
    GameCore::AI::TargetList::const_iterator end() const;
    // XP2 declaration 0x20def50
    unsigned int size() const;
    // XP2 declaration 0x21ac5f0
    void reserve(uint elements);
    // XP2 declaration 0x21ac690
    void clear();
    // XP2 declaration 0x21ac990
    void push_back(GameCore::AI::AiTarget & target);
    void push_back(GameCore::AI::AiTarget &&);
    // XP2 declaration 0x26f4a90
    const GameCore::AI::AiTarget & operator[](unsigned int i) const;
    // XP2 declaration 0x21a8680
    AutoVariableString toString() const;
    // XP2 declaration 0x20cd560
    // XP2 declaration 0x213c1f0
    // XP2 declaration 0x219e860
    // XP2 declaration 0x219f040
    // XP2 declaration 0x26de430
    // XP2 declaration 0x26e94a0
    // XP2 declaration 0x26e9ca0
    // XP2 declaration 0x26e9d50
    // XP2 declaration 0x26f1cb0
    // XP2 declaration 0x26f1d60
    // XP2 declaration 0x26f1e20
    // XP2 declaration 0x26f1ee0
    // XP2 declaration 0x26f1fc0
    // XP2 declaration 0x26f5430
    // XP2 declaration 0x26f6200
    // XP2 declaration 0x294cb10
    template<class MethodT0>
    GameCore::AI::TargetList Filter(MethodT0 func) const;
};

} // namespace GameCore::AI
