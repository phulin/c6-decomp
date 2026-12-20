#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ChooseReligion.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2a0d0
ChooseReligion::ChooseReligion() {
    /* XP2 assembly
    0x2d2a0d0: push   rbx
    0x2d2a0d1: mov    rbx,rdi
    0x2d2a0d4: mov    esi,0xa6fdd52e
    0x2d2a0d9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2a0de: mov    rax,QWORD PTR [rip+0xde5a1b]        # 3b0fb00 <vtable for GameCore::Reporting::Notification::ChooseReligion+0x1ab80>
    0x2d2a0e5: add    rax,0x10
    0x2d2a0e9: mov    QWORD PTR [rbx],rax
    0x2d2a0ec: pop    rbx
    0x2d2a0ed: ret
    */
    xp2::unimplemented(0x2d2a0d0);
}

// Linux XP2 RVA 0x2d2a1d0
Instance ChooseReligion::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2a1f0
void ChooseReligion::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0xa6fdd52e});
}

// XP2 pending 0x2d2a2b0
ChooseReligion::~ChooseReligion() {
    /* XP2 assembly
    0x2d2a2b0: push   rbx
    0x2d2a2b1: mov    rbx,rdi
    0x2d2a2b4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a2b9: mov    rdi,rbx
    0x2d2a2bc: pop    rbx
    0x2d2a2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2a2b0);
}

} // namespace GameCore::Reporting::Notification
