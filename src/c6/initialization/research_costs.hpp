#pragma once

namespace c6::initialization {

struct Player;

// Resolve the optional live managers without creating a roster during setup.
void RecomputeUnitCosts(Player&);
void UpdateUnitTechs(Player&);
void RecomputeDistrictCosts(Player&);

} // namespace c6::initialization
