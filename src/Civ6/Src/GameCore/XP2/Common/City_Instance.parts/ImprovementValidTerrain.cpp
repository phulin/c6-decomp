#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "au/GameCore/City/ImprovementValidTerrain.cpp.h"

// Linux XP2 RVA 0x2899470
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::ImprovementValidTerrain & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "au/GameCore/City/TerrainClassYieldImprovementModifiers.cpp.h"

// Linux XP2 RVA 0x28994c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TerrainClassYieldImprovementModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
