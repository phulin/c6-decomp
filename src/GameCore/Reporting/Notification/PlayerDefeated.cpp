#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/PlayerDefeated.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d313d0
PlayerDefeated::PlayerDefeated() {
    /* XP2 assembly
    0x2d313d0: push   rbx
    0x2d313d1: mov    rbx,rdi
    0x2d313d4: mov    esi,0x85ace716
    0x2d313d9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d313de: mov    rax,QWORD PTR [rip+0xdd49f3]        # 3b05dd8 <vtable for GameCore::Reporting::Notification::PlayerDefeated+0xf988>
    0x2d313e5: add    rax,0x10
    0x2d313e9: mov    QWORD PTR [rbx],rax
    0x2d313ec: pop    rbx
    0x2d313ed: ret
    */
    xp2::unimplemented(0x2d313d0);
}

// Linux XP2 RVA 0x2d31520
Instance PlayerDefeated::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, request);
}

// Linux XP2 RVA 0x2d31540
void PlayerDefeated::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x85ace716});
}

// XP2 pending 0x2d31600
PlayerDefeated::~PlayerDefeated() {
    /* XP2 assembly
    0x2d31600: push   rbx
    0x2d31601: mov    rbx,rdi
    0x2d31604: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d31609: mov    rdi,rbx
    0x2d3160c: pop    rbx
    0x2d3160d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d31600);
}

} // namespace GameCore::Reporting::Notification
