#include "GameCore/AI/TargetList.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/AiTarget.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20def50
unsigned int TargetList::size() const {
    return unsigned(m_targets.size());
}

// Linux XP2 RVA 0x21a8ce0
TargetList::TargetList(GameCore::AI::TargetList && rhs) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x21ac5f0
void TargetList::reserve(uint elements) {
    m_targets.reserve(elements);
}

// Linux XP2 RVA 0x21ac690
void TargetList::clear() {
    m_targets.clear();
}

// Linux XP2 RVA 0x21ac990
void TargetList::push_back(GameCore::AI::AiTarget & target) {
    m_targets.emplace_back(target);
}

} // namespace GameCore::AI
