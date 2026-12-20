#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ChooseArtifactPlayer.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d293a0
ChooseArtifactPlayer::ChooseArtifactPlayer() {
    /* XP2 assembly
    0x2d293a0: push   rbx
    0x2d293a1: mov    rbx,rdi
    0x2d293a4: mov    esi,0x6819cf98
    0x2d293a9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d293ae: mov    rax,QWORD PTR [rip+0xde23ab]        # 3b0b760 <vtable for GameCore::Reporting::Notification::ChooseArtifactPlayer+0x16d90>
    0x2d293b5: add    rax,0x10
    0x2d293b9: mov    QWORD PTR [rbx],rax
    0x2d293bc: pop    rbx
    0x2d293bd: ret
    */
    xp2::unimplemented(0x2d293a0);
}

// Linux XP2 RVA 0x2d294e0
Instance ChooseArtifactPlayer::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d29500
void ChooseArtifactPlayer::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x6819cf98});
}

// XP2 pending 0x2d295c0
ChooseArtifactPlayer::~ChooseArtifactPlayer() {
    /* XP2 assembly
    0x2d295c0: push   rbx
    0x2d295c1: mov    rbx,rdi
    0x2d295c4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d295c9: mov    rdi,rbx
    0x2d295cc: pop    rbx
    0x2d295cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d295c0);
}

} // namespace GameCore::Reporting::Notification
