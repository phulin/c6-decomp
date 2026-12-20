#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ChooseBelief.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d295e0
ChooseBelief::ChooseBelief() {
    /* XP2 assembly
    0x2d295e0: push   rbx
    0x2d295e1: mov    rbx,rdi
    0x2d295e4: mov    esi,0x276cf66c
    0x2d295e9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d295ee: mov    rax,QWORD PTR [rip+0xdf27d3]        # 3b1bdc8 <vtable for GameCore::Reporting::Notification::ChooseBelief+0x27328>
    0x2d295f5: add    rax,0x10
    0x2d295f9: mov    QWORD PTR [rbx],rax
    0x2d295fc: pop    rbx
    0x2d295fd: ret
    */
    xp2::unimplemented(0x2d295e0);
}

// Linux XP2 RVA 0x2d296a0
Instance ChooseBelief::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d296c0
void ChooseBelief::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x276cf66c});
}

// XP2 pending 0x2d29780
ChooseBelief::~ChooseBelief() {
    /* XP2 assembly
    0x2d29780: push   rbx
    0x2d29781: mov    rbx,rdi
    0x2d29784: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29789: mov    rdi,rbx
    0x2d2978c: pop    rbx
    0x2d2978d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d29780);
}

} // namespace GameCore::Reporting::Notification
