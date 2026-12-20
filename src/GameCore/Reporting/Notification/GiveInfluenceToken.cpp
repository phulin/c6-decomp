#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/GiveInfluenceToken.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2ccd0
GiveInfluenceToken::GiveInfluenceToken() {
    /* XP2 assembly
    0x2d2ccd0: push   rbx
    0x2d2ccd1: mov    rbx,rdi
    0x2d2ccd4: mov    esi,0x579b28d1
    0x2d2ccd9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2ccde: mov    rax,QWORD PTR [rip+0xddff2b]        # 3b0cc10 <vtable for GameCore::Reporting::Notification::GiveInfluenceToken+0x16df0>
    0x2d2cce5: add    rax,0x10
    0x2d2cce9: mov    QWORD PTR [rbx],rax
    0x2d2ccec: pop    rbx
    0x2d2cced: ret
    */
    xp2::unimplemented(0x2d2ccd0);
}

// Linux XP2 RVA 0x2d2cd90
Instance GiveInfluenceToken::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2cdb0
void GiveInfluenceToken::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x579b28d1});
}

// XP2 pending 0x2d2ce70
GiveInfluenceToken::~GiveInfluenceToken() {
    /* XP2 assembly
    0x2d2ce70: push   rbx
    0x2d2ce71: mov    rbx,rdi
    0x2d2ce74: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2ce79: mov    rdi,rbx
    0x2d2ce7c: pop    rbx
    0x2d2ce7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2ce70);
}

} // namespace GameCore::Reporting::Notification
