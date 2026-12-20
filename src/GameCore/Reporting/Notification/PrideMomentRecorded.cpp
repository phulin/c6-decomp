#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/PrideMomentRecorded.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d31620
PrideMomentRecorded::PrideMomentRecorded() {
    /* XP2 assembly
    0x2d31620: push   rbx
    0x2d31621: mov    rbx,rdi
    0x2d31624: mov    esi,0xc19b649
    0x2d31629: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d3162e: mov    rax,QWORD PTR [rip+0xdd75b3]        # 3b08be8 <vtable for GameCore::Reporting::Notification::PrideMomentRecorded+0x126c8>
    0x2d31635: add    rax,0x10
    0x2d31639: mov    QWORD PTR [rbx],rax
    0x2d3163c: pop    rbx
    0x2d3163d: ret
    */
    xp2::unimplemented(0x2d31620);
}

// Linux XP2 RVA 0x2d316b0
void PrideMomentRecorded::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0xc19b649});
}

// Linux XP2 RVA 0x2d316e0
Instance PrideMomentRecorded::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    auto record = Instance::Create(pool, definition, player, true, request);
    record.duplicate_check = &IsDuplicate;
    return record;
}

// XP2 pending 0x2d31790
PrideMomentRecorded::~PrideMomentRecorded() {
    /* XP2 assembly
    0x2d31790: push   rbx
    0x2d31791: mov    rbx,rdi
    0x2d31794: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d31799: mov    rdi,rbx
    0x2d3179c: pop    rbx
    0x2d3179d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d31790);
}

// Linux XP2 RVA 0x2d31640
bool PrideMomentRecorded::IsDuplicate(const Instance& candidate, const Instance& other) {
    return candidate.BaseDuplicate(other) && candidate.Integer(0x68081e66) == other.Integer(0x68081e66);
}

} // namespace GameCore::Reporting::Notification
