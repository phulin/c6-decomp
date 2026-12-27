#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/GreatWorkListIndex.hpp"
#include "GameCore/GreatWorkSlotTypes.hpp"

namespace GameCore::City {

class GreatWorkSlot {
public:
    GameCore::GreatWorkSlotTypes m_eSlotType;
    GameCore::GreatWorkListIndex m_eGreatWorkIndex;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
