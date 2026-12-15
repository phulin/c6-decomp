#pragma once

namespace GameEffects { class Instance; }

namespace Simulation::Modifiers {

struct ModifierRegistry;
void RegisterEffects(ModifierRegistry&, GameEffects::Instance&);

} // namespace Simulation::Modifiers
