#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/CongressInSession.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2ada0
CongressInSession::CongressInSession() {
    /* XP2 assembly
    0x2d2ada0: push   rbx
    0x2d2ada1: mov    rbx,rdi
    0x2d2ada4: mov    esi,0x3b627e38
    0x2d2ada9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2adae: mov    rax,QWORD PTR [rip+0xdf12b3]        # 3b1c068 <vtable for GameCore::Reporting::Notification::CongressInSession+0x26b38>
    0x2d2adb5: add    rax,0x10
    0x2d2adb9: mov    QWORD PTR [rbx],rax
    0x2d2adbc: pop    rbx
    0x2d2adbd: ret
    */
    xp2::unimplemented(0x2d2ada0);
}

// Linux XP2 RVA 0x2d2adc0
Instance CongressInSession::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, request);
}

// Linux XP2 RVA 0x2d2ade0
void CongressInSession::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x3b627e38});
}

// XP2 pending 0x2d2af30
CongressInSession::~CongressInSession() {
    /* XP2 assembly
    0x2d2af30: push   rbx
    0x2d2af31: mov    rbx,rdi
    0x2d2af34: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2af39: mov    rdi,rbx
    0x2d2af3c: pop    rbx
    0x2d2af3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2af30);
}

} // namespace GameCore::Reporting::Notification
