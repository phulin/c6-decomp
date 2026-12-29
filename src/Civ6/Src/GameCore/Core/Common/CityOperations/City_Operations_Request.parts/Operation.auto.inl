#pragma once
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
namespace GameCore::City::Operations {
inline Operation::Operation() : eOperation(CityOperationTypes::NO_CITY_OPERATION), eDirective(~0u), iFlags(0) {}
}
