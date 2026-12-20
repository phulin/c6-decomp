#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ChoosePantheon.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d29f20
ChoosePantheon::ChoosePantheon() {
    /* XP2 assembly
    0x2d29f20: push   rbx
    0x2d29f21: mov    rbx,rdi
    0x2d29f24: mov    esi,0x9456ed4a
    0x2d29f29: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d29f2e: mov    rax,QWORD PTR [rip+0xde4f0b]        # 3b0ee40 <vtable for GameCore::Reporting::Notification::ChoosePantheon+0x19f90>
    0x2d29f35: add    rax,0x10
    0x2d29f39: mov    QWORD PTR [rbx],rax
    0x2d29f3c: pop    rbx
    0x2d29f3d: ret
    */
    xp2::unimplemented(0x2d29f20);
}

// Linux XP2 RVA 0x2d29fd0
Instance ChoosePantheon::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d29ff0
void ChoosePantheon::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x9456ed4a});
}

// XP2 pending 0x2d2a0b0
ChoosePantheon::~ChoosePantheon() {
    /* XP2 assembly
    0x2d2a0b0: push   rbx
    0x2d2a0b1: mov    rbx,rdi
    0x2d2a0b4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a0b9: mov    rdi,rbx
    0x2d2a0bc: pop    rbx
    0x2d2a0bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2a0b0);
}

} // namespace GameCore::Reporting::Notification
