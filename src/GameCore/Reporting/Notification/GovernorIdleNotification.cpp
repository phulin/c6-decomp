#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/GovernorIdleNotification.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2d050
GovernorIdleNotification::GovernorIdleNotification() {
    /* XP2 assembly
    0x2d2d050: push   rbx
    0x2d2d051: mov    rbx,rdi
    0x2d2d054: mov    esi,0x22508f03
    0x2d2d059: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2d05e: mov    rax,QWORD PTR [rip+0xddf9a3]        # 3b0ca08 <vtable for GameCore::Reporting::Notification::GovernorIdleNotification+0x16a48>
    0x2d2d065: add    rax,0x10
    0x2d2d069: mov    QWORD PTR [rbx],rax
    0x2d2d06c: pop    rbx
    0x2d2d06d: ret
    */
    xp2::unimplemented(0x2d2d050);
}

// Linux XP2 RVA 0x2d2d100
Instance GovernorIdleNotification::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2d120
void GovernorIdleNotification::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x22508f03});
}

// XP2 pending 0x2d2d1e0
GovernorIdleNotification::~GovernorIdleNotification() {
    /* XP2 assembly
    0x2d2d1e0: push   rbx
    0x2d2d1e1: mov    rbx,rdi
    0x2d2d1e4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d1e9: mov    rdi,rbx
    0x2d2d1ec: pop    rbx
    0x2d2d1ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2d1e0);
}

} // namespace GameCore::Reporting::Notification
