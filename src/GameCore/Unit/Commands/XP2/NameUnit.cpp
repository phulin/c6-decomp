#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Commands/UnitRules.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Unit/RockBand.hpp"

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d93770
void NameUnit::Register(GameCore::XP2::Unit::Commands::Manager& manager) {
    auto handler = Create();
    handler->rules = manager.worlds.unit_rules;
    manager.Register(std::move(handler));
}

// Linux XP2 RVA 0x2d937f0
std::unique_ptr<NameUnit> NameUnit::Create() { return std::make_unique<NameUnit>(); }

// Linux XP2 RVA 0x2d93860
NameUnit::NameUnit() = default;

// Linux XP2 RVA 0x2d93990
NameUnit::~NameUnit() = default;

// Linux XP2 RVA 0x2d93880
bool NameUnit::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool,
                        Simulation::UnitCommands::Values*) {
    if (!rules || !rules->commands.Find(GetHash())) return false;
    const auto& xp = ExperienceOf(actor);
    if (xp.GetVeteranName() != -1 || !actor.unit.veteran_name.empty()) return false;
    if (rules->tourism && rules->tourism->CanEverTourismBomb(&actor.unit)) return true;
    if (ImmediatelyName(actor.unit)) return true;
    return EligibleClass(actor.unit) &&
           xp.GetLevel() > rules->parameters.UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME();
}

} // namespace GameCore::Unit::Commands::XP2
