#pragma once
#include "GameEffects/GreatPersonIndividualReference.hpp"
#include "GameCore/Unit/Instance.hpp"
namespace GameEffects {
inline GreatPersonIndividualReference GreatPersonIndividualReference::Create(
    GameCore::Unit::Instance* unit, GameCore::GreatPersonIndividualTypes individual) {
    return {unit, individual};
}
}
