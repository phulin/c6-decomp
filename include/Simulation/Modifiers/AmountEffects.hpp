#pragma once

namespace GameEffects { class Instance; }

namespace Simulation::Modifiers {

struct ModifierRegistry;
void RegisterAmountEffects(ModifierRegistry&, GameEffects::Instance&);

} // namespace Simulation::Modifiers
