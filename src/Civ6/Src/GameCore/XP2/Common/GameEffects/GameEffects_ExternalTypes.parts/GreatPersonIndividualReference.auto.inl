#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
namespace GameEffects {
inline GreatPersonIndividualReference GreatPersonIndividualReference::Create(
    GameCore::Unit::Instance* unit, GameCore::GreatPersonIndividualTypes individual) {
    return {unit, individual};
}
}
