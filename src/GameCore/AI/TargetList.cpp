#include "AutoVariable/ToString.inl"
#include "GameCore/Player/ComponentID.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/TargetList.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "au/GameCore/AI/TargetList.cpp.h"

namespace GameCore::AI {





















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



} // namespace GameCore::AI

// Linux XP2 RVA 0x21a8630
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::TargetList & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {
TargetList::TargetList() = default;
TargetList::~TargetList() = default;
}
