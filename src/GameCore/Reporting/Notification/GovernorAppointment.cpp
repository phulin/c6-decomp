#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/GovernorAppointment.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2ce90
GovernorAppointment::GovernorAppointment() {
    /* XP2 assembly
    0x2d2ce90: push   rbx
    0x2d2ce91: mov    rbx,rdi
    0x2d2ce94: mov    esi,0x77af5297
    0x2d2ce99: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2ce9e: mov    rax,QWORD PTR [rip+0xdeaf4b]        # 3b17df0 <vtable for GameCore::Reporting::Notification::GovernorAppointment+0x21f00>
    0x2d2cea5: add    rax,0x10
    0x2d2cea9: mov    QWORD PTR [rbx],rax
    0x2d2ceac: pop    rbx
    0x2d2cead: ret
    */
    xp2::unimplemented(0x2d2ce90);
}

// Linux XP2 RVA 0x2d2cf50
Instance GovernorAppointment::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2cf70
void GovernorAppointment::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x77af5297});
}

// XP2 pending 0x2d2d030
GovernorAppointment::~GovernorAppointment() {
    /* XP2 assembly
    0x2d2d030: push   rbx
    0x2d2d031: mov    rbx,rdi
    0x2d2d034: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d039: mov    rdi,rbx
    0x2d2d03c: pop    rbx
    0x2d2d03d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2d030);
}

} // namespace GameCore::Reporting::Notification
