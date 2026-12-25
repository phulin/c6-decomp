#include "AutoVariable/ToString.inl"
#include "GameCore/Player/ComponentID.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/TargetList.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/AiTarget.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21a8ca0
// Linux XP2 RVA 0x21a8cc0
TargetList::~TargetList() = default;

// Linux XP2 RVA 0x21acb30
TargetList::iterator TargetList::begin() { return m_targets.begin(); }

// Linux XP2 RVA 0x21acb40
TargetList::iterator TargetList::end() { return m_targets.end(); }

// Linux XP2 RVA 0x20e2eb0
TargetList::const_iterator TargetList::begin() const { return m_targets.begin(); }

// Linux XP2 RVA 0x20e2ec0
TargetList::const_iterator TargetList::end() const { return m_targets.end(); }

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
    m_targets.push_back(target);
}

// Linux XP2 RVA 0x21a8c80
TargetList::TargetList() = default;

// Linux XP2 RVA 0x21a8d30
GameCore::AI::TargetList & TargetList::operator=(GameCore::AI::TargetList && rhs) {
    m_targets = std::move(rhs.m_targets);
    return *this;
}

// Linux XP2 RVA 0x21ad8c0
GameCore::AI::TargetList & TargetList::operator=(const GameCore::AI::TargetList & rhs) {
    m_targets.operator=(rhs.m_targets);
    return *this;
}

// Linux XP2 RVA 0x21a8680
AutoVariableString TargetList::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("%d targets: ", m_targets.size());
    text << m_targets;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21a8630
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::TargetList & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
