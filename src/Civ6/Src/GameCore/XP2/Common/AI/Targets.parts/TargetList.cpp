#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/AI/TargetList.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x21a8d30
GameCore::AI::TargetList & TargetList::operator=(GameCore::AI::TargetList && rhs) {
    m_targets = std::move(rhs.m_targets);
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
