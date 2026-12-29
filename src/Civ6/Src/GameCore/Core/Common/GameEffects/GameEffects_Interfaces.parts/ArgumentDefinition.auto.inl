#pragma once
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
namespace GameEffects {
}
namespace GameEffects {
inline bool ArgumentDefinition::operator==(const ArgumentDefinition& rhs) const {
    return Name == rhs.Name && Value == rhs.Value && Function == rhs.Function &&
           Extra == rhs.Extra && SecondExtra == rhs.SecondExtra;
}
}
