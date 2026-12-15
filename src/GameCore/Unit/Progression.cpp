#include "GameCore/Unit/Progression.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Espionage.hpp"

namespace Simulation::UnitProgression {

// Linux XP2 RVA 0x2c18140
const GameCore::Player::Instance* GetPlayer(const GameCore::Unit::Experience& xp, const Initialization::Initializer& game) {
    return game.GetPlayerManager().GetPlayer(xp.unit.GetOwner());
}

// Linux XP2 RVA 0x2c18180
GameCore::Player::Instance* EditPlayer(GameCore::Unit::Experience& xp, Initialization::Initializer& game) {
    return game.EditPlayerManager().GetPlayer(xp.unit.GetOwner());
}

} // namespace Simulation::UnitProgression

namespace GameCore::Unit {

// Linux XP2 RVA 0x213d020
Experience& Instance::EditExperience() { return roster->experience(*this); }

// Linux XP2 RVA 0x241fee0
Religion& Instance::EditReligion() { return religion; }

} // namespace GameCore::Unit

namespace Simulation::UnitProgression {

// Linux XP2 RVA 0x2c2c130
Id GetInitialLevel(const Initialization::UnitType& type) { return type.initial_level; }

// Linux XP2 RVA 0x21f15f0
Id NameToMilitaryFormationType(Hash hash) {
    switch (hash) {
    case 0xa30096d7: return 1;
    case 0x36f9d4a2: return 0;
    case 0x55f026f3: return 2;
    default: return -1;
    }
}

} // namespace Simulation::UnitProgression
