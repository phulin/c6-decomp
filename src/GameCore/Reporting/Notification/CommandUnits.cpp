#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/CommandUnits.hpp"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2aaf0
Instance CommandUnits::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2ab10
void CommandUnits::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0xfe4d413d});
}

// XP2 pending 0x2d2abd0
CommandUnits::~CommandUnits() {
    /* XP2 assembly
    0x2d2abd0: push   rbx
    0x2d2abd1: mov    rbx,rdi
    0x2d2abd4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2abd9: mov    rdi,rbx
    0x2d2abdc: pop    rbx
    0x2d2abdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2abd0);
}

} // namespace GameCore::Reporting::Notification
