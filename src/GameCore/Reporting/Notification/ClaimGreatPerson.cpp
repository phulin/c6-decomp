#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ClaimGreatPerson.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2a810
ClaimGreatPerson::ClaimGreatPerson() {
    /* XP2 assembly
    0x2d2a810: push   rbx
    0x2d2a811: mov    rbx,rdi
    0x2d2a814: mov    esi,0xeb9cfe56
    0x2d2a819: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2a81e: mov    rax,QWORD PTR [rip+0xde66a3]        # 3b10ec8 <vtable for GameCore::Reporting::Notification::ClaimGreatPerson+0x1bc08>
    0x2d2a825: add    rax,0x10
    0x2d2a829: mov    QWORD PTR [rbx],rax
    0x2d2a82c: pop    rbx
    0x2d2a82d: ret
    */
    xp2::unimplemented(0x2d2a810);
}

// Linux XP2 RVA 0x2d2a8c0
Instance ClaimGreatPerson::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2a8e0
void ClaimGreatPerson::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0xeb9cfe56});
}

// XP2 pending 0x2d2a9a0
ClaimGreatPerson::~ClaimGreatPerson() {
    /* XP2 assembly
    0x2d2a9a0: push   rbx
    0x2d2a9a1: mov    rbx,rdi
    0x2d2a9a4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a9a9: mov    rdi,rbx
    0x2d2a9ac: pop    rbx
    0x2d2a9ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2a9a0);
}

} // namespace GameCore::Reporting::Notification
