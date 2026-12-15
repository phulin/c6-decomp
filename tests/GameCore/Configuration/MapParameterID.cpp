#include "GameCore/Configuration/MapParameterID.hpp"

#include <stdexcept>

void map_parameter_ids() {
    using GameCore::Configuration::MapParameterID;
    if (MapParameterID(0xff112233u).GetBits() != 0xff112233004bffffULL)
        throw std::runtime_error("map parameter component identity");
}
