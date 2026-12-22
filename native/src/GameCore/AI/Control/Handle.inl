#pragma once

#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Contract.hpp"

namespace GameCore::AI::Control {

template<class ContractT>
ContractT* Handle::As() {
    return static_cast<ContractT*>(get());
}

template<class ContractT>
const ContractT* Handle::As() const {
    return static_cast<const ContractT*>(get());
}

} // namespace GameCore::AI::Control
