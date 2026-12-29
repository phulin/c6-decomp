#pragma once
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
namespace GameCore::SharedParameters {
inline Player::UnitID Unit0::AsUnitID() const {
    return kUnit0;
}
}
namespace GameCore::SharedParameters {
inline void Unit0::SetAsUnitID(const Player::UnitID& kID) {
    kUnit0 = kID;
}
}
namespace GameCore::SharedParameters {
inline void Unit0::SetAsUnitID(PlayerTypes ePlayer, uint id) {
    kUnit0.SetPlayer(ePlayer);
    kUnit0.SetID(id);
}
}
