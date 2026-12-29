#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200dca0
inline IDType Contract::GetId() const { return m_id.get(); }

// Linux XP2 RVA 0x200e970
// Linux XP2 RVA 0x200e980
// Linux XP2 RVA 0x200e990
// Linux XP2 RVA 0x200f460
// Linux XP2 RVA 0x200f470
// Linux XP2 RVA 0x200f480
template<class Controller>
bool Contract::Execute(Controller&) {
    return false;
}

// Linux XP2 RVA 0x200e9a0
// Linux XP2 RVA 0x200e9b0
// Linux XP2 RVA 0x200e9c0
// Linux XP2 RVA 0x200f490
// Linux XP2 RVA 0x200f4a0
// Linux XP2 RVA 0x200f4b0
template<class Controller>
bool Contract::Update(const Controller&) {
    return false;
}

// Linux XP2 RVA 0x200e9d0
// Linux XP2 RVA 0x200e9e0
// Linux XP2 RVA 0x200e9f0
// Linux XP2 RVA 0x200f4c0
// Linux XP2 RVA 0x200f4d0
// Linux XP2 RVA 0x200f4e0
template<class Controller>
bool Contract::Validate(const Controller&) const {
    return false;
}

// Linux XP2 RVA 0x200ea00
// Linux XP2 RVA 0x200f4f0
// Linux XP2 RVA 0x20a8da0
// Linux XP2 RVA 0x217a5c0
template<class Controller>
void Contract::LogContract(GameCore::Interfaces::ILogFile1*, const Controller&) const {}

} // namespace GameCore::AI::Control
