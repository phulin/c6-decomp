#include "GameCore/City/Operations/Operation.hpp"

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x1fe6f30
Operation::Operation() : eOperation(CityOperationTypes::NO_CITY_OPERATION), eDirective(~0u), iFlags(0) {}

} // namespace GameCore::City::Operations
