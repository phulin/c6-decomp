#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/BoostTech.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d29210
BoostTech::BoostTech() {
    /* XP2 assembly
    0x2d29210: push   rbx
    0x2d29211: mov    rbx,rdi
    0x2d29214: mov    esi,0x223fbe46
    0x2d29219: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2921e: mov    rax,QWORD PTR [rip+0xdf474b]        # 3b1d970 <vtable for GameCore::Reporting::Notification::BoostTech+0x29070>
    0x2d29225: add    rax,0x10
    0x2d29229: mov    QWORD PTR [rbx],rax
    0x2d2922c: pop    rbx
    0x2d2922d: ret
    */
    xp2::unimplemented(0x2d29210);
}

// Linux XP2 RVA 0x2d292a0
Instance BoostTech::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    auto record = Instance::Create(pool, definition, player, true, request);
    record.duplicate_check = &IsDuplicate;
    return record;
}

// Linux XP2 RVA 0x2d292c0
void BoostTech::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x223fbe46});
}

// XP2 pending 0x2d29380
BoostTech::~BoostTech() {
    /* XP2 assembly
    0x2d29380: push   rbx
    0x2d29381: mov    rbx,rdi
    0x2d29384: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29389: mov    rdi,rbx
    0x2d2938c: pop    rbx
    0x2d2938d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d29380);
}

// Linux XP2 RVA 0x2d29230
bool BoostTech::IsDuplicate(const Instance& candidate, const Instance& other) {
    return candidate.type == other.type && candidate.Integer(0x772a31a3) == other.Integer(0x772a31a3);
}

} // namespace GameCore::Reporting::Notification
