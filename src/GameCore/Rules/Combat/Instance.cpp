#include "GameCore/Rules/Combat/Instance.hpp"

#include "GameCore/Combat/Results.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Simulation/Combat/AttackPlayer.hpp"

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2bd88b0
bool Instance::IsKindOf(unsigned int type) const {
    return type == 0 || type == 0x8256dbe1;
}

// Linux XP2 RVA 0x2bd88d0
bool Instance::IsFinalKindOf(unsigned int type) const {
    return type == 0x8256dbe1;
}

// Linux XP2 RVA 0x2bd88e0
Instance::Instance() : state(0) {}

// XP2 pending 0x2bd8910
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bd8910: lea    rax,[rdi+0x8]
    0x2bd8914: mov    rdi,rsi
    0x2bd8917: mov    rsi,rax
    0x2bd891a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x2bd8910);
}

// XP2 pending 0x2bd8920
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bd8920: ret
    */
    xp2::unimplemented(0x2bd8920);
}

// XP2 pending 0x2be0030
bool Instance::IsBetterAntiAirThan(const GameCore::Unit::Instance * pNewUnit, const GameCore::Unit::Instance * pExistingUnit, const GameCore::District::Instance * pkAttacker) {
    /* XP2 assembly
    0x2be0030: push   r15
    0x2be0032: push   r14
    0x2be0034: push   r13
    0x2be0036: push   r12
    0x2be0038: push   rbx
    0x2be0039: sub    rsp,0x20
    0x2be003d: mov    r14,rcx
    0x2be0040: mov    r12,rdx
    0x2be0043: mov    rbx,rsi
    0x2be0046: mov    r15,rdi
    0x2be0049: test   r12,r12
    0x2be004c: je     2be0105
    0x2be0052: test   rbx,rbx
    0x2be0055: je     2be0109
    0x2be005b: mov    rdi,rbx
    0x2be005e: call   1e16070 <GameCore::Unit::Instance::GetAntiAirCombat() const@plt>
    0x2be0063: lea    rdi,[rsp+0x10]
    0x2be0068: mov    esi,eax
    0x2be006a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2be006f: mov    rdi,r12
    0x2be0072: call   1e16070 <GameCore::Unit::Instance::GetAntiAirCombat() const@plt>
    0x2be0077: lea    rdi,[rsp+0x8]
    0x2be007c: mov    esi,eax
    0x2be007e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2be0083: test   r14,r14
    0x2be0086: je     2be00f4
    0x2be0088: lea    r13,[rsp+0x18]
    0x2be008d: mov    ecx,0x0
    0x2be0092: mov    r9d,0x46a0d8c5
    0x2be0098: mov    rdi,r13
    0x2be009b: mov    rsi,r15
    0x2be009e: mov    rdx,rbx
    0x2be00a1: mov    r8,r14
    0x2be00a4: push   0x1
    0x2be00a6: push   0x0
    0x2be00a8: call   1e55510 <GameCore::Rules::Combat::Instance::GetDefenseStrengthModifier(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::District::Instance const*, GameCore::CombatTypes, GameCore::Combat::Results*, GameCore::Combat::CombatMemberTypes)@plt>
    0x2be00ad: add    rsp,0x10
    0x2be00b1: lea    rdi,[rsp+0x10]
    0x2be00b6: mov    rsi,r13
    0x2be00b9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2be00be: lea    rbx,[rsp+0x18]
    0x2be00c3: mov    ecx,0x0
    0x2be00c8: mov    r9d,0x46a0d8c5
    0x2be00ce: mov    rdi,rbx
    0x2be00d1: mov    rsi,r15
    0x2be00d4: mov    rdx,r12
    0x2be00d7: mov    r8,r14
    0x2be00da: push   0x1
    0x2be00dc: push   0x0
    0x2be00de: call   1e55510 <GameCore::Rules::Combat::Instance::GetDefenseStrengthModifier(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::District::Instance const*, GameCore::CombatTypes, GameCore::Combat::Results*, GameCore::Combat::CombatMemberTypes)@plt>
    0x2be00e3: add    rsp,0x10
    0x2be00e7: lea    rdi,[rsp+0x8]
    0x2be00ec: mov    rsi,rbx
    0x2be00ef: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2be00f4: lea    rdi,[rsp+0x10]
    0x2be00f9: lea    rsi,[rsp+0x8]
    0x2be00fe: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2be0103: jmp    2be010b
    0x2be0105: mov    al,0x1
    0x2be0107: jmp    2be010b
    0x2be0109: xor    eax,eax
    0x2be010b: add    rsp,0x20
    0x2be010f: pop    rbx
    0x2be0110: pop    r12
    0x2be0112: pop    r13
    0x2be0114: pop    r14
    0x2be0116: pop    r15
    0x2be0118: ret
    */
    xp2::unimplemented(0x2be0030);
}

// Linux XP2 RVA 0x2be0dd0
bool Instance::CanDeployWMD(const District::Instance* attacker, int damage, GameCore::Combat::Results* results) {
    using Status = Simulation::RangedOperations::WMDStatus;
    auto status = Status::no_attacker;
    if (attacker) {
        const auto minimum = Context::Globals::GetParameters()->COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE();
        const auto maximum = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        const int remaining = static_cast<int>(100u - static_cast<unsigned>(damage));
        status = remaining < minimum && maximum > 0 ? Status::intercepted : Status::deployed;
    }
    if (results) results->SetWMDStatus(GameCore::WMDStatus(status));
    return status == Status::deployed;
}

// Linux XP2 RVA 0x2be0290
bool Instance::CanAttackPlayer(PlayerTypes attacker, PlayerTypes defender, CombatTypes) {
    const auto diplomacy = [](int player) -> const Player::Diplomacy& {
        const auto* value = Context::Globals::GetPlayer(PlayerTypes(player)).GetDiplomacy();
        if (!value) throw std::logic_error("combat rules require player diplomacy");
        return *value;
    };
    const auto context = [](const Player::Diplomacy& owner) -> const Simulation::Diplomacy::WarContext& {
        if (owner.state) return owner.state->proposals.world;
        if (owner.manager && owner.manager->wars) return *owner.manager->wars;
        throw std::logic_error("combat rules require war context");
    };
    return Simulation::Combat::CanAttackPlayer(int(attacker), int(defender),
        [&](int a, int b) { return context(diplomacy(a)).treaties().relations.IsAtWar(a, b); },
        [&](int a, int b) {
            const auto& owner = diplomacy(a);
            return owner.CanDeclareWarOn(b, Simulation::Diplomacy::War::peace, false, false, -1, context(owner));
        },
        [&](int player, unsigned action) {
            const auto& wars = context(diplomacy(player));
            return wars.players.at(player).GetBannedDiploActions(action, wars);
        });
}

// Linux XP2 RVA 0x2be0e50
bool Instance::CanWMDStrikePlayer(PlayerTypes attacker, PlayerTypes defender) {
    return CanAttackPlayer(attacker, defender, CombatTypes(Simulation::RangedOperations::Type::icbm));
}

// Linux XP2 RVA 0x2be0e60
bool Instance::CanWMDStrikePlot(PlayerTypes attacker, WMDTypes wmd, const Map::Plot::Instance* plot) {
    if (attacker == PlayerTypes(-1) || !plot) return false;
    (void)Context::Globals::GetPlayer(attacker).GetDiplomacy();
    bool allowed = true;
    // Linux XP2 RVA 0x2be0f70
    const auto check = [this, attacker, &allowed](const Map::Plot::Instance* target) {
        const auto owner = PlayerTypes(target->tile().GetOwner());
        if (owner != PlayerTypes(-1) && owner != attacker && !CanWMDStrikePlayer(attacker, owner)) {
            allowed = false;
            return;
        }
        if (!target->IsUnit()) return;
        const auto& map = Map::GetInstance();
        auto& players = map.build.game.grants.players;
        for (const auto& key : map.GetUnits().GetUnits(target->plot.GetLocation())) {
            const auto it = players.find(int(key.GetOwner()));
            if (it == players.end()) continue;
            const auto* unit = it->second.FindByID(key.GetID());
            if (unit && PlayerTypes(unit->GetOwner()) != attacker &&
                !CanWMDStrikePlayer(attacker, PlayerTypes(unit->GetOwner()))) allowed = false;
        }
    };
    check(plot);
    if (!allowed) return false;
    if (const auto* row = Definitions::GetWMDDefinitions().At(static_cast<unsigned>(wmd))) {
        const auto radius = row->GetBlastRadius();
        const auto& map = Map::GetInstance();
        map.grid.IterateRing(plot->plot.GetLocation(), radius, [&](const auto* tile) {
            const auto view = map.View(tile->index);
            check(&view);
        });
    }
    return allowed;
}

// Linux XP2 RVA 0x2be25b0
Instance::~Instance() = default;

} // namespace GameCore::Rules::Combat
