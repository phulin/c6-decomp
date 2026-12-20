#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/Decisions.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2a4b0
CityRangeAttack::CityRangeAttack() : Instance(Instance::Construct(0xb9985c59)) {}

// Linux XP2 RVA 0x2d2a580
Instance CityRangeAttack::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2a5a0
void CityRangeAttack::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0xb9985c59});
}

// Linux XP2 RVA 0x2d2b520
ConsiderGovernmentChange::ConsiderGovernmentChange() : Instance(Instance::Construct(0xb6bfb191)) {}

// Linux XP2 RVA 0x2d2b610
Instance ConsiderGovernmentChange::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2b630
void ConsiderGovernmentChange::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0xb6bfb191});
}

// Linux XP2 RVA 0x2d2c8f0
FillCivicSlot::FillCivicSlot() : Instance(Instance::Construct(0x6331a2b6)) {}

// Linux XP2 RVA 0x2d2ca00
Instance FillCivicSlot::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2ca20
void FillCivicSlot::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x6331a2b6});
}

// Linux XP2 RVA 0x2d2cb20
ForeignCityBecameFreeCity::ForeignCityBecameFreeCity() : Instance(Instance::Construct(0x1084acd)) {}

// Linux XP2 RVA 0x2d2cbd0
void ForeignCityBecameFreeCity::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x1084acd});
}

// Linux XP2 RVA 0x2d2cc00
Instance ForeignCityBecameFreeCity::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, request);
}

} // namespace GameCore::Reporting::Notification
