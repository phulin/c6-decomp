#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/GovernorPromotionNotification.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2d3c0
GovernorPromotionNotification::GovernorPromotionNotification() {
    /* XP2 assembly
    0x2d2d3c0: push   rbx
    0x2d2d3c1: mov    rbx,rdi
    0x2d2d3c4: mov    esi,0xe713cfb6
    0x2d2d3c9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2d3ce: mov    rax,QWORD PTR [rip+0xdee2a3]        # 3b1b678 <vtable for GameCore::Reporting::Notification::GovernorPromotionNotification+0x25518>
    0x2d2d3d5: add    rax,0x10
    0x2d2d3d9: mov    QWORD PTR [rbx],rax
    0x2d2d3dc: pop    rbx
    0x2d2d3dd: ret
    */
    xp2::unimplemented(0x2d2d3c0);
}

// Linux XP2 RVA 0x2d2d480
Instance GovernorPromotionNotification::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2d4a0
void GovernorPromotionNotification::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0xe713cfb6});
}

// XP2 pending 0x2d2d560
GovernorPromotionNotification::~GovernorPromotionNotification() {
    /* XP2 assembly
    0x2d2d560: push   rbx
    0x2d2d561: mov    rbx,rdi
    0x2d2d564: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d569: mov    rdi,rbx
    0x2d2d56c: pop    rbx
    0x2d2d56d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2d560);
}

} // namespace GameCore::Reporting::Notification
