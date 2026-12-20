#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/BoostCivic.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d29070
BoostCivic::BoostCivic() {
    /* XP2 assembly
    0x2d29070: push   rbx
    0x2d29071: mov    rbx,rdi
    0x2d29074: mov    esi,0xf94c970d
    0x2d29079: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2907e: mov    rax,QWORD PTR [rip+0xdf40db]        # 3b1d160 <vtable for GameCore::Reporting::Notification::BoostCivic+0x28930>
    0x2d29085: add    rax,0x10
    0x2d29089: mov    QWORD PTR [rbx],rax
    0x2d2908c: pop    rbx
    0x2d2908d: ret
    */
    xp2::unimplemented(0x2d29070);
}

// Linux XP2 RVA 0x2d29100
Instance BoostCivic::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    auto record = Instance::Create(pool, definition, player, true, request);
    record.duplicate_check = &IsDuplicate;
    return record;
}

// Linux XP2 RVA 0x2d29120
void BoostCivic::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0xf94c970d});
}

// XP2 pending 0x2d291e0
BoostCivic::~BoostCivic() {
    /* XP2 assembly
    0x2d291e0: push   rbx
    0x2d291e1: mov    rbx,rdi
    0x2d291e4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d291e9: mov    rdi,rbx
    0x2d291ec: pop    rbx
    0x2d291ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d291e0);
}

// Linux XP2 RVA 0x2d29090
bool BoostCivic::IsDuplicate(const Instance& candidate, const Instance& other) {
    return candidate.type == other.type && candidate.Integer(0xe4d94f18) == other.Integer(0xe4d94f18);
}

} // namespace GameCore::Reporting::Notification
