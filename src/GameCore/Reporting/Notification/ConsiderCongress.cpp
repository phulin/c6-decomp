#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ConsiderCongress.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2b0b0
ConsiderCongress::ConsiderCongress() {
    /* XP2 assembly
    0x2d2b0b0: push   rbx
    0x2d2b0b1: mov    rbx,rdi
    0x2d2b0b4: mov    esi,0x35600c64
    0x2d2b0b9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b0be: mov    rax,QWORD PTR [rip+0xdee5eb]        # 3b196b0 <vtable for GameCore::Reporting::Notification::ConsiderCongress+0x23fe0>
    0x2d2b0c5: add    rax,0x10
    0x2d2b0c9: mov    QWORD PTR [rbx],rax
    0x2d2b0cc: pop    rbx
    0x2d2b0cd: ret
    */
    xp2::unimplemented(0x2d2b0b0);
}

// Linux XP2 RVA 0x2d2b1f0
Instance ConsiderCongress::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2b210
void ConsiderCongress::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x35600c64});
}

// XP2 pending 0x2d2b2e0
ConsiderCongress::~ConsiderCongress() {
    /* XP2 assembly
    0x2d2b2e0: push   rbx
    0x2d2b2e1: mov    rbx,rdi
    0x2d2b2e4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b2e9: mov    rdi,rbx
    0x2d2b2ec: pop    rbx
    0x2d2b2ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2b2e0);
}

} // namespace GameCore::Reporting::Notification
