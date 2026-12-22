#include "GameCore/SharedParameters/Unit0.hpp"
#include "GameCore/Player/ComponentID.inl"

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x2d81820
Player::UnitID Unit0::AsUnitID() const {
    return kUnit0;
}

// Linux XP2 RVA 0x2d819a0
void Unit0::SetAsUnitID(const Player::UnitID& kID) {
    kUnit0 = kID;
}

// Linux XP2 RVA 0x2d819b0
void Unit0::SetAsUnitID(PlayerTypes ePlayer, uint id) {
    kUnit0.SetPlayer(ePlayer);
    kUnit0.SetID(id);
}

} // namespace GameCore::SharedParameters
