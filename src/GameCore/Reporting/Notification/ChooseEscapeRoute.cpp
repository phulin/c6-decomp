#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ChooseEscapeRoute.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d29d80
ChooseEscapeRoute::ChooseEscapeRoute() {
    /* XP2 assembly
    0x2d29d80: push   rbx
    0x2d29d81: mov    rbx,rdi
    0x2d29d84: mov    esi,0x23d49db5
    0x2d29d89: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d29d8e: mov    rax,QWORD PTR [rip+0xdf6713]        # 3b204a8 <vtable for GameCore::Reporting::Notification::ChooseEscapeRoute+0x2b6c8>
    0x2d29d95: add    rax,0x10
    0x2d29d99: mov    QWORD PTR [rbx],rax
    0x2d29d9c: pop    rbx
    0x2d29d9d: ret
    */
    xp2::unimplemented(0x2d29d80);
}

// Linux XP2 RVA 0x2d29e20
Instance ChooseEscapeRoute::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d29e40
void ChooseEscapeRoute::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x23d49db5});
}

// XP2 pending 0x2d29f00
ChooseEscapeRoute::~ChooseEscapeRoute() {
    /* XP2 assembly
    0x2d29f00: push   rbx
    0x2d29f01: mov    rbx,rdi
    0x2d29f04: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29f09: mov    rdi,rbx
    0x2d29f0c: pop    rbx
    0x2d29f0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d29f00);
}

} // namespace GameCore::Reporting::Notification
