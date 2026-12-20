#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/DedicationQuest.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2b930
DedicationQuest::DedicationQuest() {
    /* XP2 assembly
    0x2d2b930: push   rbx
    0x2d2b931: mov    rbx,rdi
    0x2d2b934: mov    esi,0xcb8684ca
    0x2d2b939: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b93e: mov    rax,QWORD PTR [rip+0xddb2db]        # 3b06c20 <vtable for GameCore::Reporting::Notification::DedicationQuest+0x11210>
    0x2d2b945: add    rax,0x10
    0x2d2b949: mov    QWORD PTR [rbx],rax
    0x2d2b94c: pop    rbx
    0x2d2b94d: ret
    */
    xp2::unimplemented(0x2d2b930);
}

// Linux XP2 RVA 0x2d2ba10
Instance DedicationQuest::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    auto record = Instance::Create(pool, definition, player, true, request);
    record.duplicate_check = &IsDuplicate;
    return record;
}

// Linux XP2 RVA 0x2d2ba30
void DedicationQuest::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0xb620cc6a});
}

// XP2 pending 0x2d2baf0
DedicationQuest::~DedicationQuest() {
    /* XP2 assembly
    0x2d2baf0: push   rbx
    0x2d2baf1: mov    rbx,rdi
    0x2d2baf4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2baf9: mov    rdi,rbx
    0x2d2bafc: pop    rbx
    0x2d2bafd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2baf0);
}

// Linux XP2 RVA 0x2d2b950
bool DedicationQuest::IsDuplicate(const Instance& candidate, const Instance& other) {
    if (candidate.type != other.type) return false;
    const auto first = candidate.Integer(0xf06a2af2);
    const auto second = candidate.Integer(0x876d1a64);
    const auto a = other.Integer(0xf06a2af2);
    const auto b = other.Integer(0x876d1a64);
    return first == a && second == b;
}

} // namespace GameCore::Reporting::Notification
