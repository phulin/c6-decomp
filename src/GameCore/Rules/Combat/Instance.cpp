#include "GameCore/Rules/Combat/Instance.hpp"

#include "GameCore/Combat/Ranged.hpp"
#include "GameEffects/ProposedCombat.hpp"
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

// Linux XP2 RVA 0x2be0030
bool Instance::IsBetterAntiAirThan(const Unit::Instance* candidate, const Unit::Instance* existing,
        const District::Instance* source, const GameCore::Combat::Manager& world) {
    if (!existing) return true;
    if (!candidate) return false;
    namespace ranged = Simulation::RangedOperations;
    const auto member = [&](const Unit::Instance* unit) -> ranged::Actor& {
        return world.actor(world.sight.units.players.at(unit->owner).movement.units.at(unit->id));
    };
    auto& first = member(candidate);
    auto& second = member(existing);
    unsigned a = unsigned(first.GetAntiAirCombat()) << 8;
    unsigned b = unsigned(second.GetAntiAirCombat()) << 8;
    if (source) {
        auto* site = world.launch_sites.at(source);
        const auto bonus = [&](ranged::Actor& actor) {
            GameCore::Combat::Results pair{nullptr, &actor, nullptr, PlotCoord::Default(), ranged::Type::air};
            pair.SetDistrict(ranged::Slot::attacker, site);
            auto context = world.modifiers ? world.modifiers(pair) : Simulation::Combat::MeleeContext{};
            context.type = Simulation::Combat::CombatType::air;
            context.has_target_plot = context.pass_results_to_modifiers = false;
            auto defender = actor.maintenance.unit.health;
            defender.combat_adjacency = false;
            defender.fortify_turns = Simulation::Fortify::GetFortifyTurns(actor.orders.operations);
            defender.embarked = actor.orders.unit.embarked;
            defender.can_fight_embarked = actor.orders.unit.fight_while_embarked;
            return Simulation::Combat::GetDefenseStrengthModifier(defender, site->site.owner, site->barbarian, context);
        };
        a += bonus(first);
        b += bonus(second);
    }
    return int(a) > int(b);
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
