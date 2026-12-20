#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ChooseDragnetPriority.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d29bf0
ChooseDragnetPriority::ChooseDragnetPriority() {
    /* XP2 assembly
    0x2d29bf0: push   rbx
    0x2d29bf1: mov    rbx,rdi
    0x2d29bf4: mov    esi,0x652183a2
    0x2d29bf9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d29bfe: mov    rax,QWORD PTR [rip+0xde3923]        # 3b0d528 <vtable for GameCore::Reporting::Notification::ChooseDragnetPriority+0x18818>
    0x2d29c05: add    rax,0x10
    0x2d29c09: mov    QWORD PTR [rbx],rax
    0x2d29c0c: pop    rbx
    0x2d29c0d: ret
    */
    xp2::unimplemented(0x2d29bf0);
}

// Linux XP2 RVA 0x2d29c80
Instance ChooseDragnetPriority::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d29ca0
void ChooseDragnetPriority::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x652183a2});
}

// XP2 pending 0x2d29d60
ChooseDragnetPriority::~ChooseDragnetPriority() {
    /* XP2 assembly
    0x2d29d60: push   rbx
    0x2d29d61: mov    rbx,rdi
    0x2d29d64: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29d69: mov    rdi,rbx
    0x2d29d6c: pop    rbx
    0x2d29d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d29d60);
}

} // namespace GameCore::Reporting::Notification
