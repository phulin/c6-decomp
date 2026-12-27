#pragma once
#include "GameCore/City/Operations/Operation.hpp"
namespace GameCore::City::Operations {
inline Operation::Operation() : eOperation(CityOperationTypes::NO_CITY_OPERATION), eDirective(~0u), iFlags(0) {}
}
