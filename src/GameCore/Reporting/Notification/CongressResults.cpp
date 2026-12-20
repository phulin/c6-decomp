#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/CongressResults.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2af50
CongressResults::CongressResults() {
    /* XP2 assembly
    0x2d2af50: push   rbx
    0x2d2af51: mov    rbx,rdi
    0x2d2af54: mov    esi,0x5c859e1
    0x2d2af59: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2af5e: mov    rax,QWORD PTR [rip+0xde3473]        # 3b0e3d8 <vtable for GameCore::Reporting::Notification::CongressResults+0x18dd8>
    0x2d2af65: add    rax,0x10
    0x2d2af69: mov    QWORD PTR [rbx],rax
    0x2d2af6c: pop    rbx
    0x2d2af6d: ret
    */
    xp2::unimplemented(0x2d2af50);
}

// Linux XP2 RVA 0x2d2af70
Instance CongressResults::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, request);
}

// Linux XP2 RVA 0x2d2af90
void CongressResults::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x5c859e1});
}

// XP2 pending 0x2d2b090
CongressResults::~CongressResults() {
    /* XP2 assembly
    0x2d2b090: push   rbx
    0x2d2b091: mov    rbx,rdi
    0x2d2b094: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b099: mov    rdi,rbx
    0x2d2b09c: pop    rbx
    0x2d2b09d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2b090);
}

} // namespace GameCore::Reporting::Notification
