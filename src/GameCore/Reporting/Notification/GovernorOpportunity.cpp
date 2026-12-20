#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/GovernorOpportunity.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2d200
GovernorOpportunity::GovernorOpportunity() {
    /* XP2 assembly
    0x2d2d200: push   rbx
    0x2d2d201: mov    rbx,rdi
    0x2d2d204: mov    esi,0x66b458a0
    0x2d2d209: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2d20e: mov    rax,QWORD PTR [rip+0xdd8c2b]        # 3b05e40 <vtable for GameCore::Reporting::Notification::GovernorOpportunity+0xfdb0>
    0x2d2d215: add    rax,0x10
    0x2d2d219: mov    QWORD PTR [rbx],rax
    0x2d2d21c: pop    rbx
    0x2d2d21d: ret
    */
    xp2::unimplemented(0x2d2d200);
}

// Linux XP2 RVA 0x2d2d2c0
Instance GovernorOpportunity::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2d2e0
void GovernorOpportunity::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x66b458a0});
}

// XP2 pending 0x2d2d3a0
GovernorOpportunity::~GovernorOpportunity() {
    /* XP2 assembly
    0x2d2d3a0: push   rbx
    0x2d2d3a1: mov    rbx,rdi
    0x2d2d3a4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d3a9: mov    rdi,rbx
    0x2d2d3ac: pop    rbx
    0x2d2d3ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2d3a0);
}

} // namespace GameCore::Reporting::Notification
