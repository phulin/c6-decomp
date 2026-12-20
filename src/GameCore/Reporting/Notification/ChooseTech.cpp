#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ChooseTech.hpp"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2a3b0
Instance ChooseTech::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2a3d0
void ChooseTech::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x592df4c8});
}

// XP2 pending 0x2d2a490
ChooseTech::~ChooseTech() {
    /* XP2 assembly
    0x2d2a490: push   rbx
    0x2d2a491: mov    rbx,rdi
    0x2d2a494: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a499: mov    rdi,rbx
    0x2d2a49c: pop    rbx
    0x2d2a49d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2a490);
}

} // namespace GameCore::Reporting::Notification
