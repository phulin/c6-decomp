#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ConsiderDisloyalCity.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2b300
ConsiderDisloyalCity::ConsiderDisloyalCity() {
    /* XP2 assembly
    0x2d2b300: push   rbx
    0x2d2b301: mov    rbx,rdi
    0x2d2b304: mov    esi,0x291bf084
    0x2d2b309: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b30e: mov    rax,QWORD PTR [rip+0xde4e9b]        # 3b101b0 <vtable for GameCore::Reporting::Notification::ConsiderDisloyalCity+0x1aa10>
    0x2d2b315: add    rax,0x10
    0x2d2b319: mov    QWORD PTR [rbx],rax
    0x2d2b31c: pop    rbx
    0x2d2b31d: ret
    */
    xp2::unimplemented(0x2d2b300);
}

// Linux XP2 RVA 0x2d2b420
Instance ConsiderDisloyalCity::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2b440
void ConsiderDisloyalCity::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x291bf084});
}

// XP2 pending 0x2d2b500
ConsiderDisloyalCity::~ConsiderDisloyalCity() {
    /* XP2 assembly
    0x2d2b500: push   rbx
    0x2d2b501: mov    rbx,rdi
    0x2d2b504: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b509: mov    rdi,rbx
    0x2d2b50c: pop    rbx
    0x2d2b50d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2b500);
}

} // namespace GameCore::Reporting::Notification
