#pragma once
#include "GameEffects/ArgumentDefinition.hpp"
namespace GameEffects {
inline ArgumentDefinition::ArgumentDefinition() = default;
}
namespace GameEffects {
inline bool ArgumentDefinition::operator==(const ArgumentDefinition& rhs) const {
    return Name == rhs.Name && Value == rhs.Value && Function == rhs.Function &&
           Extra == rhs.Extra && SecondExtra == rhs.SecondExtra;
}
}
