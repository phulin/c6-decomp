#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/XP2/RestRepair.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"

namespace GameCore::Unit::Operations::XP2 {

RestRepair::RestRepair(const Simulation::RestRepair::Rules& rules)
    : GameCore::Unit::Operations::RestRepair(rules) {}

// XP2 pending 0x2dc7f00
void RestRepair::Register() {
    /* XP2 assembly
    0x2dc7f00: push   r14
    0x2dc7f02: push   rbx
    0x2dc7f03: push   rax
    0x2dc7f04: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2dc7f09: mov    rbx,rax
    0x2dc7f0c: mov    rax,QWORD PTR [rbx]
    0x2dc7f0f: mov    r14,QWORD PTR [rax+0xb8]
    0x2dc7f16: call   1f54e30 <GameCore::Unit::Operations::XP2::RestRepair::Create()@plt>
    0x2dc7f1b: mov    rdi,rbx
    0x2dc7f1e: mov    rsi,rax
    0x2dc7f21: mov    rax,r14
    0x2dc7f24: add    rsp,0x8
    0x2dc7f28: pop    rbx
    0x2dc7f29: pop    r14
    0x2dc7f2b: jmp    rax
    */
    xp2::unimplemented(0x2dc7f00);
}

// XP2 pending 0x2dc7f30
GameCore::Unit::Operations::XP2::RestRepair * RestRepair::Create() {
    /* XP2 assembly
    0x2dc7f30: push   rbp
    0x2dc7f31: push   r14
    0x2dc7f33: push   rbx
    0x2dc7f34: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2dc7f39: mov    ebp,eax
    0x2dc7f3b: lea    rdx,[rip+0x1d2ac6]        # 2f9aa08 <typeinfo name for GameCore::Unit::Operations::XP2::Repair+0x28>
    0x2dc7f42: mov    edi,0x10
    0x2dc7f47: mov    ecx,0x26
    0x2dc7f4c: mov    r8d,0x33
    0x2dc7f52: xor    r9d,r9d
    0x2dc7f55: mov    esi,ebp
    0x2dc7f57: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2dc7f5c: mov    rbx,rax
    0x2dc7f5f: mov    rdi,rbx
    0x2dc7f62: call   1faf000 <GameCore::Unit::Operations::XP2::RestRepair::RestRepair()@plt>
    0x2dc7f67: mov    rax,rbx
    0x2dc7f6a: pop    rbx
    0x2dc7f6b: pop    r14
    0x2dc7f6d: pop    rbp
    0x2dc7f6e: ret
    0x2dc7f6f: mov    r14,rax
    0x2dc7f72: lea    rdx,[rip+0x1d2a8f]        # 2f9aa08 <typeinfo name for GameCore::Unit::Operations::XP2::Repair+0x28>
    0x2dc7f79: mov    ecx,0x26
    0x2dc7f7e: mov    r8d,0x33
    0x2dc7f84: xor    r9d,r9d
    0x2dc7f87: mov    rdi,rbx
    0x2dc7f8a: mov    esi,ebp
    0x2dc7f8c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2dc7f91: mov    rdi,r14
    0x2dc7f94: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dc7f30);
}

// Linux XP2 RVA 0x2dc7fa0
GameCore::UnitOperationTypes RestRepair::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return static_cast<GameCore::UnitOperationTypes>(
        context.GetHandlerIDFromHash(static_cast<std::uint32_t>(GetOperationHash())));
}

// XP2 pending 0x2dc7fd0
void RestRepair::Construct() {
    /* XP2 assembly
    0x2dc7fd0: push   rbx
    0x2dc7fd1: mov    rbx,rdi
    0x2dc7fd4: call   1fb3df0 <GameCore::Unit::Operations::RestRepair::RestRepair()@plt>
    0x2dc7fd9: mov    rax,QWORD PTR [rip+0xd50be0]        # 3b18bc0 <vtable for GameCore::Unit::Operations::XP2::RestRepair+0x14d70>
    0x2dc7fe0: add    rax,0x10
    0x2dc7fe4: mov    QWORD PTR [rbx],rax
    0x2dc7fe7: call   1e4aff0 <GameCore::Unit::Operations::XP2::RestRepair::GetOperationHash()@plt>
    0x2dc7fec: mov    DWORD PTR [rbx+0xc],eax
    0x2dc7fef: pop    rbx
    0x2dc7ff0: ret
    */
    xp2::unimplemented(0x2dc7fd0);
}

bool RestRepair::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation& op,
                          std::optional<Simulation::PlotCoord> plot, bool visible_only) const {
    return CanStart(manager, op, plot, visible_only, nullptr);
}

// Linux XP2 RVA 0x2dc8000
bool RestRepair::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                          std::optional<Simulation::PlotCoord> plot, bool visible_only,
                          std::vector<std::string>* failures) const {
    const auto id = manager.context.unit_id;
    const auto* roster = rules.start.roster;
    if (!roster || !rules.start.actors.contains(id)) return false;
    const auto it = roster->units.find(id);
    if (it == roster->units.end()) return false;
    const auto& record = it->second;
    const auto& subject = rules.start.Actor(id);
    const auto& unit = manager.unit;
    const auto& health = record.health;
    if (&subject.unit.movement != &unit || &record.operations != &manager.operations ||
        record.GetOwner() != manager.context.owner) return false;
    if (record.IsGreatPerson() || health.damage == 0 || Simulation::Fortify::IsWaiting(unit))
        return false;
    if (unit.GetDomain() == 2 && !unit.IsEmbarked() && health.GetCombat(false) > 0) return false;
    if (visible_only) return true;

    const auto add_int = [](std::int32_t a, std::int32_t b) {
        return static_cast<std::int32_t>(static_cast<std::int64_t>(a) + b);
    };
    const auto& current = subject.unit.healing;
    if (current.strategic_resource && !Simulation::Combat::CanAccessResourceForUnitHealing(*current.strategic_resource)) {
        if (failures) {
            std::string reason = "LOC_UNITOPERATIONS_CANNOT_REPAIR_RESOURCE_REQUIRED";
            if (!current.strategic_resource->name.empty()) {
                reason += current.strategic_resource->name;
            }
            failures->push_back(std::move(reason));
        }
        return false;
    }
    if (subject.RestRepairCannotHealThisTerritory()) {
        if (failures) failures->emplace_back("LOC_UNITOPERATIONS_CANNOT_REPAIR_BLOCKED_BY_POLICY");
        return false;
    }

    const auto territory = current.current_territory(record.GetOwner(), record.GetLocation());
    std::int32_t rate = 0;
    if (record.GetReligion().GetReligiousStrength(unit) > 0) {
        if (!plot || !current.world || !current.world->plots.map.GetPlot(*plot)) return false;
        auto target = current;
        target.location = *plot;
        rate = target.religious_rate(health, territory);
    } else {
        using Simulation::Combat::Territory;
        const auto modifier = [&](const GameCore::Unit::HealthModifiers& values) -> std::int32_t {
            switch (territory) {
            case Territory::friendly: return values.friendly;
            case Territory::neutral: return values.neutral;
            case Territory::enemy: return values.enemy;
            default: return 0;
            }
        };
        if (territory == Territory::enemy) {
            if (!unit.IsEmbarked()) {
                const auto& base = unit.GetDomain() == 0 ? rules.naval : rules.land;
                rate = add_int(modifier(base), modifier(health.GetHealthModifiers()));
            }
            if (failures && rate <= 0) {
                failures->emplace_back("LOC_UNITOPERATION_CANNOT_HEAL_ENEMY_TERRITORY");
            }
        } else if (territory == Territory::neutral) {
            if (!unit.IsEmbarked()) {
                const auto& base = unit.GetDomain() == 0 ? rules.naval : rules.land;
                rate = add_int(modifier(base), modifier(health.GetHealthModifiers()));
            }
            if (failures && rate <= 0) {
                failures->emplace_back("LOC_UNITOPERATION_CANNOT_HEAL_OUTSIDE_FRIENDLY_TERRITORY");
            }
        } else if (territory == Territory::friendly) {
            const auto& base = unit.GetDomain() == 0 ? rules.naval : rules.land;
            rate = add_int(modifier(base), modifier(health.GetHealthModifiers()));
        }
    }

    if (plot && current.world) {
        if (const auto* tile_plot = current.world->plots.map.GetPlot(*plot)) {
            if (current.world->plots.plots.at(tile_plot->index).owner == record.GetOwner()) {
                if (const auto* city = current.world->GetPurchasedByCity(*plot)) {
                    const auto gov_it = current.world->governors.find(city->key.owner);
                    if (gov_it != current.world->governors.end() && gov_it->second) {
                        const auto* governor = gov_it->second->GetAssignedGovernor(city->key);
                        if (governor && governor->IsEstablished()) {
                            rate = add_int(rate, governor->GetExtraHeal());
                        }
                    }
                }
            }
        }
    }
    return rate > 0;
}

// Linux XP2 RVA 0x2dc8520
GameCore::Unit::Operations::Types::TypeHash RestRepair::GetOperationHash() {
    return Types::TypeHash::REST_REPAIR;
}

// Linux XP2 RVA 0x2dc8530
RestRepair::~RestRepair() = default;

} // namespace GameCore::Unit::Operations::XP2
