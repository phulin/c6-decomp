#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ChooseCityProduction.hpp"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d29880
Instance ChooseCityProduction::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d298a0
void ChooseCityProduction::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x40fb81ed});
}

// XP2 pending 0x2d29960
ChooseCityProduction::~ChooseCityProduction() {
    /* XP2 assembly
    0x2d29960: push   rbx
    0x2d29961: mov    rbx,rdi
    0x2d29964: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29969: mov    rdi,rbx
    0x2d2996c: pop    rbx
    0x2d2996d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d29960);
}

} // namespace GameCore::Reporting::Notification
