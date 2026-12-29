#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "au/GameCore/Unit/HealthModifiers.cpp.h"

// Linux XP2 RVA 0x2c29bc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::HealthModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.hpp"
#include "au/GameCore/Unit/HealthReligionModifiers.cpp.h"

// Linux XP2 RVA 0x2c29c10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::HealthReligionModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
