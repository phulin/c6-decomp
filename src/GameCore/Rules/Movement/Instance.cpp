#include "GameCore/Rules/Movement/Instance.hpp"
#include "Serialization/Stream.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Movement {

// Linux XP2 RVA 0x2bece70
bool Instance::IsKindOf(unsigned int type) const {
    return type == 0 || type == 0xcd11f644;
}

// Linux XP2 RVA 0x2bece90
bool Instance::IsFinalKindOf(unsigned int type) const {
    return type == 0xcd11f644;
}

// Linux XP2 RVA 0x2becea0
Instance::Instance() = default;

Instance::Instance(Simulation::Movement::Parameters costs, Simulation::Movement::Grid world,
                   Simulation::Movement::Plot source, Simulation::Movement::Plot destination,
                   Simulation::Movement::Ignores ignores, bool embark, bool river, bool portal,
                   Simulation::Movement::Budget budget, const GameCore::Formation::Instance* group)
    : parameters(costs), grid(world), from(source), to(destination), ignore(ignores), can_embark(embark),
      river_in_direction(river), portal_has_exit(portal), moves(budget), formation(group) {}

// Linux XP2 RVA 0x2beced0
void Instance::Read(Serialization::IStream& stream) {
    stream >> last_read_version;
}

// Linux XP2 RVA 0x2becee0
void Instance::Write(Serialization::OStream&) {}

// Linux XP2 RVA 0x2beefe0
Instance::~Instance() = default;

} // namespace GameCore::Rules::Movement
