#pragma once

namespace GameCore::Player { struct Instance; }

namespace Simulation::Initialization {

// Resolve the optional live managers without creating a roster during setup.
void RecomputeUnitCosts(GameCore::Player::Instance&);
void UpdateUnitTechs(GameCore::Player::Instance&);
void RecomputeDistrictCosts(GameCore::Player::Instance&);

} // namespace Simulation::Initialization
