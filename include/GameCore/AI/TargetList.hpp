#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

class TargetList {
public:
    using iterator = AiTarget*;
    using const_iterator = const AiTarget*;

    unsigned int size() const;
    const_iterator begin() const;
    const_iterator end() const;
    // XP2 declaration 0x21a8680
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    TargetList();
    virtual ~TargetList();
    TargetList(GameCore::AI::TargetList && rhs);
    GameCore::AI::TargetList & operator=(GameCore::AI::TargetList && rhs);
    // Linux XP2 RVA 0x20cd560
    // Linux XP2 RVA 0x213c1f0
    // Linux XP2 RVA 0x219e860
    // Linux XP2 RVA 0x219f040
    // Linux XP2 RVA 0x26de430
    // Linux XP2 RVA 0x26e94a0
    // Linux XP2 RVA 0x26e9ca0
    // Linux XP2 RVA 0x26e9d50
    // Linux XP2 RVA 0x26f1cb0
    // Linux XP2 RVA 0x26f1d60
    // Linux XP2 RVA 0x26f1e20
    // Linux XP2 RVA 0x26f1ee0
    // Linux XP2 RVA 0x26f1fc0
    // Linux XP2 RVA 0x26f5430
    // Linux XP2 RVA 0x26f6200
    // Linux XP2 RVA 0x294cb10
    template<class Predicate>
    TargetList Filter(Predicate accept) const {
        TargetList result;
        result.reserve(size());
        for (auto candidate : *this)
            if (accept(candidate)) result.push_back(candidate);
        return result;
    }

    void reserve(unsigned int elements);
    void clear();
    void push_back(GameCore::AI::AiTarget & target);
    // DWARF: GameCore::AI::TargetList::iterator begin();
    iterator begin();
    // DWARF: GameCore::AI::TargetList::iterator end();
    iterator end();
    GameCore::AI::TargetList & operator=(const GameCore::AI::TargetList & rhs);
    const GameCore::AI::AiTarget & operator[](unsigned int i) const;
private:
    using AiTargets = ::Types::Vector<AiTarget, ::Types::LinearAlloc::Default<1, 0>>;
    AiTargets m_targets;  // 0x8
};

} // namespace GameCore::AI
