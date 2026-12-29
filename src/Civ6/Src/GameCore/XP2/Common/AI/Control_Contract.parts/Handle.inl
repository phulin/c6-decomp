#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x1fe48b0
inline bool Handle::operator==(const Contract* rhs) const {
    return m_contract == rhs;
}

// Linux XP2 RVA 0x1fe48d0
inline bool Handle::operator!=(const Contract* rhs) const {
    return m_contract != rhs;
}

template<class ContractT>
ContractT* Handle::As() {
    return static_cast<ContractT*>(get());
}

template<class ContractT>
const ContractT* Handle::As() const {
    return static_cast<const ContractT*>(get());
}

} // namespace GameCore::AI::Control
