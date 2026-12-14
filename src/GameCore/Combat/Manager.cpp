#include "FixedPointT.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Random.hpp"
#include "RecycledIDContainer.hpp"

#include <algorithm>
#include <bit>
#include <charconv>
#include <cmath>
#include <istream>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>

#if defined(__linux__) && defined(__x86_64__) && defined(__GLIBC__)
extern "C" float c6_glibc_expf(float) noexcept;
__asm__(".symver c6_glibc_expf, expf@GLIBC_2.2.5");
#endif

namespace Simulation {
namespace {

constexpr std::uint16_t extra_damage_bound = 12;
constexpr std::uint32_t garrison_defense_hash = 0x5e97d629;

std::int32_t low_i32(std::int64_t value)
{
    return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(value));
}

std::int32_t q8(std::int32_t value)
{
    return low_i32(static_cast<std::int64_t>(value) * 256);
}

std::int32_t q8_multiply(std::int32_t left, std::int32_t right)
{
    return low_i32((static_cast<std::int64_t>(left) * right) >> 8);
}

float expf_compat(float exponent)
{
#if defined(__linux__) && defined(__x86_64__) && defined(__GLIBC__)
    return c6_glibc_expf(exponent);
#else
    return std::exp(exponent);
#endif
}

std::int32_t truncate_to_i32(float value)
{
    if (!(value >= -0x1p31f && value < 0x1p31f)) {
        return std::numeric_limits<std::int32_t>::min();
    }
    return static_cast<std::int32_t>(value);
}

template <typename Integer>
Integer read_decimal(std::istream& input, const char* field)
{
    std::string token;
    if (input >> token) {
        std::string_view digits(token);
        if (digits.front() == '+') {
            digits.remove_prefix(1);
            if (digits.empty() || digits.front() < '0' || digits.front() > '9') {
                throw std::invalid_argument(field);
            }
        }
        Integer value = 0;
        const auto end = digits.data() + digits.size();
        const auto [position, error] = std::from_chars(digits.data(), end, value, 10);
        if (error == std::errc{} && position == end) {
            return value;
        }
    }
    throw std::invalid_argument(field);
}

} // namespace

// Linux XP2 RVA 0x2bd8980
std::int32_t CalculateDamage(const DamageParameters& inputs, GameCore::Random* random)
{
    const std::int32_t extra = inputs.average_damage || !random
        ? extra_damage_bound / 2 : random->Get(extra_damage_bound);
    if (inputs.defender_strength_q8 == 0) {
        return inputs.defender_max_hp;
    }
    if (inputs.attacker_strength_q8 == 0) {
        return inputs.min_damage;
    }

    const std::int32_t difference = low_i32(static_cast<std::int64_t>(inputs.attacker_strength_q8)
                                            - inputs.defender_strength_q8);
    const std::int32_t power = q8_multiply(difference, inputs.power_scaling_q8);
    const float exponent = static_cast<float>(power >> 8)
        + static_cast<float>(static_cast<std::uint32_t>(power) & 255) * (1.0f / 256.0f);
    const float adjusted_base = static_cast<float>(low_i32(static_cast<std::int64_t>(inputs.base_damage) + extra));
    // Store the product at float precision before adding the rounding offset.
    const volatile float product = expf_compat(exponent) * adjusted_base;
    std::int32_t damage = truncate_to_i32(std::floor(product + 0.5f));

    if (inputs.defense_hash == garrison_defense_hash && !inputs.bypass_outer_defenses) {
        const std::int32_t outer_max_q8 = q8(inputs.outer_max_hp);
        const std::int32_t remaining = low_i32(static_cast<std::int64_t>(outer_max_q8) - q8(inputs.outer_damage));
        if (remaining > 0 && inputs.outer_max_hp > 0) {
            if (outer_max_q8 == 0) {
                throw std::invalid_argument("outer max HP wraps to zero in Q8 with positive outer defense remaining");
            }
            const std::int32_t fraction = low_i32((static_cast<std::int64_t>(remaining) * 256) / outer_max_q8);
            const std::int32_t reduction = q8_multiply(q8(damage), fraction) >> 8;
            damage = low_i32(static_cast<std::int64_t>(damage) - reduction);
        }
    }

    if (damage < inputs.min_damage) {
        return inputs.min_damage;
    }
    return damage > inputs.defender_max_hp ? inputs.defender_max_hp : damage;
}

namespace Combat {
namespace {

constexpr std::int32_t max_hit_points = 100;

std::int32_t add(std::int32_t left, std::int32_t right)
{
    return low_i32(static_cast<std::int64_t>(left) + right);
}

std::int32_t subtract(std::int32_t left, std::int32_t right)
{
    return low_i32(static_cast<std::int64_t>(left) - right);
}

std::int32_t multiply(std::int32_t left, std::int32_t right)
{
    return low_i32(static_cast<std::int64_t>(left) * right);
}

std::int32_t float_q8(float value)
{
    const float whole = std::floor(value);
    const auto fraction = truncate_to_i32((value - whole) * 256.0f) & 255;
    return q8(truncate_to_i32(whole)) | fraction;
}

std::int32_t health_and_fuel(const MeleeUnit& unit)
{
    std::int32_t modifier = 0;
    if (!unit.IsNoReductionForDamage()) {
        const auto percent = multiply(unit.damage, 100) / max_hit_points;
        modifier = subtract(0, GetStrengthReductionForDamage(percent, unit.GetStrengthReductionForDamageModifier()));
    }
    if (unit.major && unit.fuel_reduction > 0) {
        modifier = subtract(modifier, q8(unit.fuel_reduction));
    }
    return modifier;
}

enum class Center { attacker, defender, target };

template<class Visit>
void visit_neighbors(const MeleeContext& context, Center center, Visit visit)
{
    if (!context.world) {
        const auto& units = center == Center::attacker ? context.adjacent_to_attacker
                                                        : context.adjacent_to_defender;
        for (const auto& unit : units) visit(unit);
        return;
    }
    const auto& world = *context.world;
    const auto origin = center == Center::attacker ? world.attacker
        : center == Center::target ? world.target : world.defender;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* plot = world.map.GetAdjacentPlot(origin, direction);
        if (!plot) continue;
        for (int layer = 0; layer < world.occupants.GetLayerCount(); ++layer) {
            for (const auto key : world.occupants.GetUnitsByIndex(plot->location, layer)) {
                const GameCore::Player::ComponentID id{static_cast<std::int16_t>(key.owner), 0, key.id};
                if (!id.IsValid()) continue;
                const auto player = world.grants.players.find(id.owner);
                if (player == world.grants.players.end()) continue;
                const auto* unit = RecycledIDContainer<const GameCore::Unit::Instance>::Find(
                    player->second.units, id.id);
                if (!unit) continue;
                const auto& mover = player->second.movement.units.at(unit->id);
                visit(AdjacentUnit{unit->owner, unit->id, Fortify::IsCombat(mover),
                                   mover.GetDomain() == 1, mover.IsEmbarked(),
                                   mover.activity == SkipTurn::intercept, unit->health.damage,
                                   unit->health.anti_air_combat, unit->levied});
            }
        }
    }
}

std::int32_t adjacency_bonus(const MeleeUnit& unit, const MeleeContext& context, bool flanking)
{
    std::int32_t count = 0;
    visit_neighbors(context, Center::defender, [&](const AdjacentUnit& neighbor) {
        if (neighbor.owner != unit.owner || neighbor.id == unit.id || !neighbor.combat) return;
        if (flanking && (neighbor.air || neighbor.embarked)) return;
        count = add(count, 1);
    });
    if (count <= 0) {
        return 0;
    }
    const auto base = q8(multiply(count, 2));
    const auto percent = flanking ? unit.GetFlankingBonusModifier() : unit.GetSupportBonusModifier();
    // Q8 division by Q8(100) truncates toward zero, unlike the wounded percentage.
    return add(base, q8_multiply(base, q8(percent) / 100));
}

} // namespace

// Linux XP2 RVA 0x206f400
std::int32_t Strength::RoundedModifier() const
{
    return FixedPointT<8>::Round(modifier_q8);
}

} // namespace Combat
} // namespace Simulation

namespace GameEffects {

// Linux XP2 RVA 0x23ca920
ProposedCombat::ProposedCombat(const Simulation::Combat::MeleeUnit& a, const Simulation::Combat::MeleeUnit& d,
                                   const GameCore::Map::IInstance::Plot* target, Simulation::Combat::CombatType combat)
    : Simulation::Combat::ProposedCombat{&a, std::nullopt, &d}, plot(target), type(combat)
{
}

// Linux XP2 RVA 0x23cab00
const std::vector<Simulation::Combat::PostCombatYield>& ProposedCombat::GetPostCombatYields(std::int32_t player) const
{
    return PlayerIsAttacking(player) ? attack_yields : defense_yields;
}

// Linux XP2 RVA 0x23cab20
void ProposedCombat::AddPostCombatYield(std::int32_t player, std::int32_t yield, std::int32_t percent,
                                          bool earlier_era_only, bool religious)
{
    auto& list = PlayerIsAttacking(player) ? attack_yields : defense_yields;
    list.emplace_back(yield, percent, earlier_era_only, religious);
}

// Linux XP2 RVA 0x23508b0
void ProposedCombat::AdjustPlayerStrengthModifier(std::int32_t player, std::int32_t amount)
{
    auto& value = PlayerIsAttacking(player) ? attack : defense;
    value = Simulation::Combat::add(value, amount);
}

// Linux XP2 RVA 0x23ca990
ProposedCombat::ProposedCombat(std::int32_t owner, const Simulation::Combat::MeleeUnit& d, const GameCore::Map::IInstance::Plot* target,
                                   Simulation::Combat::CombatType combat)
    : Simulation::Combat::ProposedCombat{nullptr, owner, &d}, plot(target), type(combat) {}

// Linux XP2 RVA 0x23caa00
ProposedCombat::ProposedCombat(const Simulation::Combat::MeleeUnit& a, std::int32_t owner, const GameCore::Map::IInstance::Plot* target,
                                   Simulation::Combat::CombatType combat)
    : Simulation::Combat::ProposedCombat{&a, {}, nullptr, owner}, plot(target), type(combat) {}

// Linux XP2 RVA 0x23caa70
ProposedCombat::ProposedCombat(const Simulation::Combat::MeleeUnit& a, const GameCore::Map::IInstance::Plot* target)
    : Simulation::Combat::ProposedCombat{&a, {}, nullptr}, plot(target), type(static_cast<Simulation::Combat::CombatType>(0x61c414a2)) {}

// Linux XP2 RVA 0x23caae0
void ProposedCombat::AdjustOpponentStrengthModifier(std::int32_t player, std::int32_t amount) {
    auto& value = PlayerIsAttacking(player) ? defense : attack;
    value = Simulation::Combat::add(value, amount);
}

} // namespace GameEffects

namespace Simulation::Combat {

// Linux XP2 RVA 0x23416d0
bool ProposedCombat::HasPlayer(std::int32_t owner) const {
    return (attacker && attacker->owner == owner) || attacking_district_owner == owner ||
           (defender && defender->owner == owner) || defending_district_owner == owner;
}

// Linux XP2 RVA 0x2343720
bool ProposedCombat::HasUnit(ParticipantID id) const {
    return (attacker && ParticipantID{attacker->owner, attacker->id} == id) ||
           (defender && ParticipantID{defender->owner, defender->id} == id);
}

// Linux XP2 RVA 0x23b4d70
std::uint32_t ProposedCombat::GetVersusType() const {
    if (attacker) {
        if (defending_district_owner) return 0xc2f3d823;
        return defender ? 0x58e7998b : 0xadac056f;
    }
    if (!attacking_district_owner) return 0xc6867715;
    if (defending_district_owner) return 0xc24a4f19;
    return defender ? 0x068286ea : 0xad159255;
}

} // namespace Simulation::Combat

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ef160
ProposedCombat::ProposedCombat(const GameEffects::ProposedCombat& proposal, Simulation::Modifiers::Events::Objects* objects)
    : ModifierObject(0), info_(proposal), objects_(objects) {
    temporary = true;
}

// Linux XP2 RVA 0x23ef270
Simulation::Modifiers::ObjectTypeId ProposedCombat::GetTypeId() const {
    return {{0x79,0x41,0xf6,0x3f,0xc6,0x56,0x94,0x48,0x8a,0x19,0x8d,0x81,0x93,0x04,0x30,0x96}};
}

// Linux XP2 RVA 0x23ef310
Simulation::Modifiers::Events::ObjectInterface* ProposedCombat::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    using namespace Simulation::Modifiers::Events;
    if (type == GameEffects::IProposedCombatInterface::GetInterfaceTypeId()) return static_cast<Simulation::Combat::ProposedCombatInterface*>(this);
    if (type == GameEffects::IPlotInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlotInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (report && objects_ && objects_->unsupported_interface) objects_->unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23ef680
Simulation::Initialization::Initializer* ProposedCombat::EditGame() {
    return objects_ ? &objects_->world.grants.game : nullptr;
}

// Linux XP2 RVA 0x23ef6a0
const Simulation::Initialization::Initializer* ProposedCombat::GetGame() const {
    return objects_ ? &objects_->world.grants.game : nullptr;
}

// Linux XP2 RVA 0x23ef760
bool ProposedCombat::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x23ef290
std::string ProposedCombat::GetTypeName() const { return "LOC_MODIFIER_OBJECT_PROPOSED_COMBAT"; }

// Linux XP2 RVA 0x23ef2d0
std::string ProposedCombat::GetName() const { return "ProposedCombat"; }

// Linux XP2 RVA 0x23ef540
bool ProposedCombat::Less(const ModifierObject& other) const {
    if (other.GetTypeId() != GetTypeId()) return other.GetTypeId() < GetTypeId();
    return GetInstanceId() < other.GetInstanceId();
}

// Linux XP2 RVA 0x23ef5d0
bool ProposedCombat::Equal(const ModifierObject& other) const {
    return other.GetTypeId() == GetTypeId() && GetInstanceId() == other.GetInstanceId();
}

// Linux XP2 RVA 0x23ef630
bool ProposedCombat::IsTemporary() const { return true; }

// Linux XP2 RVA 0x23ef640
GameEffects::ProposedCombat& ProposedCombat::EditCombat() { return info_; }

// Linux XP2 RVA 0x23ef660
const GameEffects::ProposedCombat& ProposedCombat::GetCombat() const { return info_; }

// Linux XP2 RVA 0x23ef6c0
const GameCore::Map::IInstance::Plot* ProposedCombat::GetPlot() const { return info_.plot; }

// Linux XP2 RVA 0x23ef6e0
std::int32_t ProposedCombat::GetPlotIndex() const { return GetPlot() ? GetPlot()->index : -1; }

// Linux XP2 RVA 0x23ef710
Simulation::PlotCoord ProposedCombat::GetPlotLocation() const {
    return GetPlot() ? GetPlot()->location : Simulation::PlotCoord::Default();
}

} // namespace GameEffects::Objects

namespace Simulation::Combat {

namespace {
ParticipantID participant(const MeleeUnit* u) {
    return u ? ParticipantID{u->owner, u->id} : ParticipantID{};
}

template<class Key>
void emit_if_bound(std::map<Key, GameEffects::CombatProposals::Event>& signals, Key key, const Modifiers::Object& obj) {
    const auto it = signals.find(key);
    if (it != signals.end()) it->second.Emit(obj);
}

template<class Key>
Requirements::Unsubscribe subscribe(std::map<Key, GameEffects::CombatProposals::Event>& signals,
                                    Key key, GameEffects::CombatProposals::Event::Callback callback) {
    auto off = signals[key].Subscribe(std::move(callback));
    std::erase_if(signals, [](const auto& entry) { return entry.second.Empty(); });
    return off;
}
} // namespace

} // namespace Simulation::Combat

namespace GameEffects {

// Linux XP2 RVA 0x23ca1a0
CombatProposals::CombatProposals(ModifierSystem* system) : system_(system) {
    event_.Subscribe(
        // Linux XP2 RVA 0x2419690
        [this](const Simulation::Modifiers::Object& obj) {
            const auto* proposal = dynamic_cast<const GameEffects::Objects::ProposedCombat*>(obj.get());
            if (!proposal) return;
            const auto& c = proposal->GetCombat();
            auto a = c.attacker ? c.attacker->owner : c.attacking_district_owner.value_or(-1);
            auto d = c.defender ? c.defender->owner : c.defending_district_owner.value_or(-1);
            if (a != -1) Simulation::Combat::emit_if_bound(by_player_, a, obj);
            if (d != -1 && d != a) Simulation::Combat::emit_if_bound(by_player_, d, obj);
        });
    event_.Subscribe(
        // Linux XP2 RVA 0x2419860
        [this](const Simulation::Modifiers::Object& obj) {
            const auto* proposal = dynamic_cast<const GameEffects::Objects::ProposedCombat*>(obj.get());
            if (!proposal) return;
            const auto& c = proposal->GetCombat();
            const auto a = Simulation::Combat::participant(c.attacker);
            const auto d = Simulation::Combat::participant(c.defender);
            auto valid = [](Simulation::Combat::ParticipantID id) {
                return std::uint16_t(id.owner) != UINT16_MAX && id.id != UINT32_MAX;
            };
            if (valid(a)) Simulation::Combat::emit_if_bound(by_unit_, a, obj);
            if (valid(d) && d != a) Simulation::Combat::emit_if_bound(by_unit_, d, obj);
        });
}

// Linux XP2 RVA 0x2341480
const Simulation::Modifiers::Objects& CombatProposals::GetCollection() const { return active_; }

// Linux XP2 RVA 0x2399890
CombatProposals::Event& CombatProposals::GetCombatProposedEvent() { return event_; }

// Linux XP2 RVA 0x2341590
Simulation::Requirements::Unsubscribe CombatProposals::WhenPlayerCombatProposed(std::int32_t key, Event::Callback fn) {
    return Simulation::Combat::subscribe(by_player_, key, std::move(fn));
}

// Linux XP2 RVA 0x2343600
Simulation::Requirements::Unsubscribe CombatProposals::WhenUnitCombatProposed(Simulation::Combat::ParticipantID key, Event::Callback fn) {
    return Simulation::Combat::subscribe(by_unit_, key, std::move(fn));
}

// Linux XP2 RVA 0x23ca480
CombatProposals::Id CombatProposals::ProposeCombat(const ProposedCombat& combat) {
    const Id id = ++serial_;
    auto object = std::make_shared<GameEffects::Objects::ProposedCombat>(combat, objects);
    object->SetInstanceId(static_cast<std::int32_t>(id));
    active_.push_back(object);
    event_.Emit(object);
    if (proposed) proposed(id, object->EditCombat());
    return id;
}

// Linux XP2 RVA 0x23ca8a0
const ProposedCombat* CombatProposals::GetCombatInfo(Id id) const {
    for (const auto& obj : active_)
        if (Id(obj->GetInstanceId()) == id) return &static_cast<const GameEffects::Objects::ProposedCombat&>(*obj).GetCombat();
    return nullptr;
}

// Linux XP2 RVA 0x23ca7c0
Simulation::Modifiers::Modifiers CombatProposals::GetModifiers(Id id) const {
    if (system_) {
        for (const auto& obj : active_)
            if (Id(obj->GetInstanceId()) == id) return system_->GetModifiersAffecting(obj);
    }
    return {};
}

void CombatProposals::Destroy(const Simulation::Modifiers::Object& obj) {
    if (system_) system_->ObjectDestroyed(obj);
    else obj->GetOnDestroyed().Emit(obj);
    if (destroyed) destroyed(Id(obj->GetInstanceId()), static_cast<GameEffects::Objects::ProposedCombat&>(*obj).EditCombat());
}

// Linux XP2 RVA 0x23ca5d0
void CombatProposals::ForgetCombat(Id id) {
    const auto it = std::find_if(active_.begin(), active_.end(),
                                 [id](const auto& obj) { return Id(obj->GetInstanceId()) == id; });
    if (it == active_.end()) return;
    auto object = std::move(*it);
    active_.erase(it);
    Destroy(object);
}

// Linux XP2 RVA 0x2328730
void CombatProposals::ForgetAllCombat() {
    Simulation::Modifiers::Objects previous;
    previous.swap(active_);
    for (const auto& object : previous) Destroy(object);
}

} // namespace GameEffects

namespace Simulation::Combat {

// Linux XP2 RVA 0x2bd8b80
std::int32_t CalculateUnitVsUnitDamage(Strength defender, Strength attacker, GameCore::Random* random)
{
    if (defender.base_q8 <= 0) {
        return truncate_to_i32((65.0f * 0.01f) * max_hit_points);
    }

    DamageParameters inputs{};
    inputs.attacker_strength_q8 = add(attacker.base_q8, attacker.modifier_q8);
    inputs.defender_strength_q8 = add(defender.base_q8, defender.modifier_q8);
    inputs.defender_max_hp = max_hit_points;
    inputs.average_damage = random == nullptr;
    inputs.power_scaling_q8 = float_q8(0.04f);
    inputs.min_damage = 1;
    inputs.base_damage = 24;
    inputs.power_dampener = 5;
    return CalculateDamage(inputs, random);
}

// Linux XP2 RVA 0x2bda490
std::int32_t GetStrengthReductionForDamage(std::int32_t damage_percent, std::int32_t reduction_percent,
                                           std::int32_t multiplier)
{
    const auto base = q8(multiplier < 0 ? 10 : multiplier);
    const auto reduction = float_q8(static_cast<float>(reduction_percent) * 0.01f);
    const auto adjusted = subtract(base, q8_multiply(base, reduction));
    return q8_multiply(float_q8(static_cast<float>(damage_percent) * 0.01f), adjusted);
}

// Linux XP2 RVA 0x2c27600
std::int32_t GetMaxDamage(std::optional<std::int32_t> override_value)
{
    return override_value.value_or(max_hit_points);
}

// Linux XP2 RVA 0x20a8dc0
bool MeleeUnit::IsDead() const
{
    return damage >= max_damage;
}

// Linux XP2 RVA 0x2c27520
void MeleeUnit::SetDamage(std::int32_t value, HealthEffects& effects)
{
    const auto previous = damage;
    // The storage cap is global even when the death threshold is overridden.
    damage = std::clamp(value, 0, max_hit_points);
    if (damage != previous) {
        effects.DamageChanged(*this, damage, previous, max_damage);
    }
    if (damage <= 0 && effects.HealOperationAtFront(*this)) {
        effects.ClearOperations(*this);
    }
}

// Linux XP2 RVA 0x2c27630
void MeleeUnit::ChangeDamage(std::int32_t delta, HealthEffects& effects)
{
    SetDamage(add(damage, delta), effects);
}

// Linux XP2 RVA 0x26af2c0
void ChangeDamage(MeleeUnit& unit, std::int32_t delta, std::int32_t player, HealthEffects& effects)
{
    unit.ChangeDamage(delta, effects);
    if (unit.IsDead()) {
        effects.Kill(unit, true, player);
    }
}

// Linux XP2 RVA 0x26af300
bool DoDelayedDeath(MeleeUnit& unit, DeathEffects& effects)
{
    if (!unit.delayed_death) {
        return false;
    }
    effects.Kill(unit, false, -1);
    return true;
}

// Linux XP2 RVA 0x2c287a0
std::int32_t MeleeUnit::GetEraStrengthModifier() const
{
    return era ? multiply(strength_per_era, era->chronology_index) : 0;
}

// Linux XP2 RVA 0x2c285d0
std::int32_t MeleeUnit::GetCombat(bool ignore_embarkation) const
{
    auto base = combat;
    if (max_melee_trained && *max_melee_trained > base) {
        base = *max_melee_trained;
    }
    if (!ignore_embarkation && embarked && !can_fight_embarked && !hero && era
        && formation_class != FormationClass::support && formation_class != FormationClass::civilian) {
        base = era->embarked_strength;
    }
    // The signed branches use the flags of the additions themselves.
    auto strength = static_cast<std::int64_t>(base) + std::max(0, GetCombatStrengthModifier());
    if (strength > 0 && formation != MilitaryFormation::standard) {
        const auto bonus = formation == MilitaryFormation::corps ? 10 : 17;
        strength = static_cast<std::int64_t>(low_i32(strength)) + add(bonus, formation_adjustment);
    }
    return strength > 0 ? add(low_i32(strength), GetEraStrengthModifier()) : low_i32(strength);
}

// Linux XP2 RVA 0x2bda540
std::int32_t GetBonusesVsOpponent(const MeleeUnit& unit, bool opponent_is_barbarian)
{
    return opponent_is_barbarian ? q8(unit.GetVersusBarbarian()) : 0;
}

namespace {

std::int32_t air_support(const MeleeUnit& defender, const MeleeContext& context, bool anti_air)
{
    if (!context.has_target_plot) return 0;
    std::int32_t total = 0;
    visit_neighbors(context, Center::target, [&](const AdjacentUnit& unit) {
        if (anti_air ? unit.anti_air <= 0 : !(unit.combat && unit.air && unit.intercepting)) return;
        if (unit.owner != defender.owner || unit.id == defender.id) return;
        const auto damage = multiply(unit.damage, 100) / max_hit_points;
        const auto remaining = subtract(q8(1), float_q8(static_cast<float>(damage) * 0.01f));
        total = add(total, q8_multiply(remaining, q8(5)));
    });
    return total;
}

} // namespace

// Linux XP2 RVA 0x2bda640
std::int32_t GetAirSupportBonus(const MeleeUnit& defender, const MeleeContext& context)
{
    return air_support(defender, context, false);
}

// Linux XP2 RVA 0x2bda970
std::int32_t GetAntiAirSupportBonus(const MeleeUnit& defender, const MeleeContext& context)
{
    return air_support(defender, context, true);
}

// Linux XP2 RVA 0x2bdac80
std::int32_t GetAntiAirDefenseBonus(const MeleeUnit& defender, const MeleeContext& context)
{
    if (!context.has_target_plot || defender.anti_air_combat <= 0) return 0;
    if (context.cities) {
        const auto* city = context.cities->OwningCity();
        return city && city->GetOwner() == defender.owner ? q8(city->GetCombat().GetAntiAirDefenseBonus()) : 0;
    }
    return context.target_city_owner == defender.owner ? q8(context.city_anti_air) : 0;
}

// Linux XP2 RVA 0x2bdb580
std::int32_t GetFortificationBonus(const MeleeUnit& defender)
{
    return defender.fortify_turns > 0 ? q8(multiply(defender.fortify_turns, 3)) : 0;
}

// Linux XP2 RVA 0x24228e0
void MeleeUnit::ChangeFlankingBonusModifier(std::int32_t delta)
{
    flanking_percent = add(flanking_percent, delta);
}

} // namespace Simulation::Combat

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357770
bool AdjustUnitFlankingBonusModifier::Initialize(std::optional<std::int32_t> percent_q8)
{
    amount = percent_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23577f0
bool AdjustUnitFlankingBonusModifier::Apply(Simulation::Combat::MeleeUnit& unit) const
{
    unit.ChangeFlankingBonusModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2357810
bool AdjustUnitFlankingBonusModifier::Remove(Simulation::Combat::MeleeUnit& unit) const
{
    // XP2 uses sete after comparing the stored amount with zero.
    unit.ChangeFlankingBonusModifier(amount == 0);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::Combat {

// Linux XP2 RVA 0x2423150
void MeleeUnit::ChangeSupportBonusModifier(std::int32_t delta)
{
    support_percent = add(support_percent, delta);
}

} // namespace Simulation::Combat

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b870
bool AdjustUnitSupportBonusModifier::Initialize(std::optional<std::int32_t> percent_q8)
{
    amount = percent_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x235b8f0
bool AdjustUnitSupportBonusModifier::Apply(Simulation::Combat::MeleeUnit& unit) const
{
    unit.ChangeSupportBonusModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235b910
bool AdjustUnitSupportBonusModifier::Remove(Simulation::Combat::MeleeUnit& unit) const
{
    // XP2 uses sete after comparing the stored amount with zero.
    unit.ChangeSupportBonusModifier(amount == 0);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation {

namespace Combat {

// Linux XP2 RVA 0x2bdb060
std::int32_t GetTerrainBonus(const MeleeUnit& attacker, const MeleeContext& context)
{
    if (!context.has_target_plot) return 0;
    if (context.type == CombatType::religious) return q8(context.religious_terrain);
    auto bonus = context.plot_defense;
    if (context.improvement_defense) {
        if (!context.improvement_pillaged && *context.improvement_defense > 0) {
            bonus = add(bonus, *context.improvement_defense);
        }
    } else {
        for (const auto defense : context.building_defenses) {
            if (defense > 0) {
                bonus = add(bonus, defense);
            }
        }
    }
    if (context.has_attacker_plot && context.type == CombatType::melee
        && context.river_crossing && !attacker.ignore_rivers) {
        bonus = add(bonus, 5);
    }
    return q8(bonus);
}

// Linux XP2 RVA 0x2bdda90
std::int32_t GetFlankingBonus(const MeleeUnit& attacker, const MeleeContext& context)
{
    if (context.type != CombatType::melee || !attacker.combat_adjacency
        || attacker.combat_domain() == 1 || !context.has_defender_plot) return 0;
    return adjacency_bonus(attacker, context, true);
}

// Linux XP2 RVA 0x2bdb8d0
std::int32_t GetSupportBonus(const MeleeUnit& defender, const MeleeContext& context)
{
    if (context.type != CombatType::melee || !defender.combat_adjacency) return 0;
    return adjacency_bonus(defender, context, false);
}

// Linux XP2 RVA 0x2bde0b0
std::int32_t GetMiscellaneousAttackBonus(const MeleeUnit& attacker)
{
    const auto amount = attacker.GetPerLuxuryAttackModifier();
    return amount > 0 ? q8(multiply(attacker.owned_luxuries, amount)) : 0;
}

// Linux XP2 RVA 0x2bde220
std::int32_t GetAmphibiousAttackPenalty(const MeleeUnit& attacker, const MeleeContext& context)
{
    return attacker.combat_domain() != 1 && attacker.embarked && !attacker.can_fight_embarked
        && context.type == CombatType::melee && !attacker.ignore_shores
        && context.has_defender_plot && context.coastal_land
        ? q8(-10) : 0;
}

// Linux XP2 RVA 0x26ac710
std::int32_t GetNumberHolyCitiesCombatBonus(const MeleeUnit* unit, const GameCore::Game::Religion& game,
                                             std::span<const GameCore::Player::Religion* const> ever_alive)
{
    if (!unit || unit->owner == -1) return 0;
    const auto it = std::ranges::find(ever_alive, unit->owner, &GameCore::Player::Religion::id);
    if (it == ever_alive.end()) return 0;
    const auto type = (*it)->GetReligionTypeCreated(game);
    if (type == Simulation::Religion::none) return 0;
    const auto count = Simulation::Religion::GetNumHolySitesFollowingReligion({**it, game}, true, ever_alive);
    return GetNumberHolyCitiesCombatBonus(unit, type, count);
}

// Linux XP2 RVA 0x26ac710
std::int32_t GetNumberHolyCitiesCombatBonus(const MeleeUnit* unit, std::int32_t created_religion,
                                             std::int32_t following_holy_sites)
{
    if (!unit || unit->owner == -1 || created_religion == -1) return 0;
    return q8(multiply(following_holy_sites, unit->GetNumberHolyCitiesCombatModifier()));
}

// Linux XP2 RVA 0x26ac8d0
std::int32_t GetNeighborCombatBonus(const MeleeUnit* unit, const MeleeContext& context, bool attacking)
{
    if (!unit || unit->owner == -1) return 0;
    const auto amount = unit->GetNumberNeighborCombatModifier();
    if (amount <= 0) return 0;
    std::int32_t count = 0;
    visit_neighbors(context, attacking ? Center::attacker : Center::defender, [&](const AdjacentUnit& other) {
        if (other.combat && (other.owner != unit->owner || other.id != unit->id))
            count = add(count, 1);
    });
    return count > 0 ? q8(multiply(count, amount)) : 0;
}

// Linux XP2 RVA 0x26acb90
std::int32_t GetNumberMilitaryPoliciesCombatBonus(const MeleeUnit* unit, const Policies::Rules& rules,
                                                  const Policies::PlayerPolicies& player,
                                                  std::optional<std::int32_t> military_slot)
{
    if (!unit || unit->owner == -1 || !military_slot) return 0;
    const auto count = player.GetNumPoliciesEnactedSpecificType(rules, *military_slot);
    return q8(multiply(count, unit->GetNumberMilitaryPoliciesCombatModifier()));
}

// Linux XP2 RVA 0x2bdc010
std::int32_t GetAdjacentLevyBonus(const MeleeUnit& unit, const MeleeContext& context, bool attacking)
{
    std::int32_t count = 0;
    visit_neighbors(context, attacking ? Center::attacker : Center::defender, [&](const AdjacentUnit& other) {
        if (other.combat && other.owner == unit.owner && other.id != unit.id && other.levied)
            count = add(count, 1);
    });
    return count > 0 ? q8(multiply(count, unit.GetAdjacentLevyCombatModifier())) : 0;
}

// Linux XP2 RVA 0x2bdc310
std::int32_t GetNumberAlliesCombatBonus(const MeleeUnit& unit)
{
    return unit.owner != -1 && unit.alliances > 0
        ? q8(multiply(unit.alliances, unit.GetNumberAlliesCombatModifier())) : 0;
}

// Linux XP2 RVA 0x2bdc460
std::int32_t GetUnusedMovementCombatBonus(const MeleeUnit& unit)
{
    const auto amount = unit.GetPerUnusedMovementCombatModifier();
    return amount > 0 ? q8_multiply(unit.remaining_moves_q8, q8(amount)) : 0;
}

// Linux XP2 RVA 0x2bd88a0
StrengthRules* StrengthRules::Get(const GameCore::Rules::Manager& rules)
{
    return dynamic_cast<StrengthRules*>(rules.GetRules(GameCore::Utilities::MakeHash("COMBAT")));
}

// Linux XP2 RVA 0x2bd8930
void StrengthRules::Initialize()
{
    state = 0;
}

// Linux XP2 RVA 0x2bd8940
void StrengthRules::InitializePostLoad() {}

// Linux XP2 RVA 0x2bde1a0
std::int32_t StrengthRules::GetPopulationDefenseBoost(std::int32_t population,
                                                      std::int32_t population_per_strength) const
{
    if (!population_per_strength) return 0;
    const auto divisor = q8(population_per_strength);
    if (!divisor) throw std::invalid_argument("population per strength wraps to zero in Q8");
    const auto quotient = low_i32((std::int64_t(q8(population)) * 256) / divisor);
    return FixedPointT<8>::FromFloat(std::ceil(float(quotient) / 256.0f));
}

// Linux XP2 RVA 0x2bdbbd0
std::int32_t StrengthRules::GetDiplomaticCombatBonus(const MeleeUnit* unit, CombatType type) const
{
    if (!unit || unit->owner == -1) return 0;
    const auto player = players.find(unit->owner);
    if (player == players.end() || !player->second.diplomacy) return 0;
    return q8(player->second.diplomacy->GetCurrentDiplomaticCombatModifier(type == CombatType::religious, turn));
}

// Linux XP2 RVA 0x2bdbce0
std::int32_t StrengthRules::GetEspionageCombatBonus(const MeleeUnit* unit, std::int32_t opponent) const
{
    if (!unit || unit->owner == -1 || opponent == -1) return 0;
    const auto owner = players.find(unit->owner), other = players.find(opponent);
    if (owner == players.end() || !owner->second.major || other == players.end() || !other->second.major)
        return 0;
    const auto each = unit->GetEachDiploVizCombatModifier();
    const auto higher = unit->GetHigherDiploVizCombatModifier();
    if ((!each && !higher) || !owner->second.diplomacy || !other->second.diplomacy) return 0;
    const auto seen = owner->second.diplomacy->GetVisibilityOn(opponent);
    const auto reverse = other->second.diplomacy->GetVisibilityOn(unit->owner);
    const auto advantage = seen > reverse ? subtract(seen, reverse) : 0;
    return q8(add(multiply(each, seen), multiply(higher, advantage)));
}

// Linux XP2 RVA 0x2bde350
std::int32_t GetGovernorAgainstDistrictCombatBonus(const MeleeUnit* unit)
{
    if (!unit || unit->religious_strength > 0) return 0;
    return q8(std::max(0, unit->GetCombatBonusAgainstDistrict()));
}

namespace {

struct StrengthQueries {
    const MeleeContext& context;
    const MeleeUnit& unit;
    const MeleeUnit& opponent;
    bool attacking;

    std::int32_t bonus(Bonus kind) const
    {
        if (context.rules && kind == Bonus::diplomatic)
            return context.rules->GetDiplomaticCombatBonus(&unit, context.type);
        if (context.rules && kind == Bonus::espionage)
            return context.rules->GetEspionageCombatBonus(&unit, opponent.owner);
        if (context.cities && kind == Bonus::city) return GetCityCombatBonus(unit, context);
        if (context.cities && kind == Bonus::friendly_city) return GetCityFriendlyCombatBonus(unit, context);
        if (context.bonus) return context.bonus(kind, unit, opponent, context.type, attacking);
        return kind == Bonus::neighbor ? GetNeighborCombatBonus(&unit, context, attacking) : 0;
    }

    std::int32_t common_bonuses(std::int32_t total, bool district = false) const
    {
        for (const auto kind : {Bonus::holy_cities, Bonus::neighbor, Bonus::military_policies,
                                Bonus::diplomatic, Bonus::espionage}) {
            total = add(total, bonus(kind));
        }
        if (!district) total = add(total, bonus(Bonus::city));
        total = add(total, GetAdjacentLevyBonus(unit, context, attacking));
        total = add(total, GetNumberAlliesCombatBonus(unit));
        total = add(total, GetUnusedMovementCombatBonus(unit));
        total = add(total, bonus(Bonus::friendly_city));
        if (district && attacking) total = add(total, GetGovernorAgainstDistrictCombatBonus(&unit));
        return add(total, bonus(Bonus::player_religion));
    }

    std::int32_t proposed_strength() const
    {
        const auto* info = context.proposals ? context.proposals->GetCombatInfo(context.proposal_id) : nullptr;
        return info ? q8(attacking ? info->attack : info->defense) : 0;
    }
};

} // namespace

// Linux XP2 RVA 0x2bde530
std::int32_t GetAttackStrengthModifier(const MeleeUnit* attacker, const MeleeUnit* defender,
                                       const MeleeContext& context)
{
    return attacker && defender ? GetAttackStrengthModifier(*attacker, *defender, context) : 0;
}

// Linux XP2 RVA 0x2bde530
std::int32_t GetAttackStrengthModifier(const MeleeUnit& attacker, const MeleeUnit& defender,
                                       const MeleeContext& context)
{
    if (attacker.delayed_death || defender.delayed_death) {
        return 0;
    }
    const StrengthQueries query{context, attacker, defender, true};
    auto penalties = add(health_and_fuel(attacker), GetAmphibiousAttackPenalty(attacker, context));
    auto bonuses = GetBonusesVsOpponent(attacker, defender.barbarian);
    bonuses = add(bonuses, query.bonus(Bonus::territory));
    bonuses = add(bonuses, context.type == CombatType::religious
        ? query.bonus(Bonus::religious_flanking) : GetFlankingBonus(attacker, context));
    bonuses = add(bonuses, GetMiscellaneousAttackBonus(attacker));
    bonuses = query.common_bonuses(bonuses);
    if ((context.type == CombatType::bombard && defender.combat_domain() == 2)
        || (context.type == CombatType::ranged && attacker.combat_domain() == 2
            && defender.combat_domain() == 0)) {
        penalties = subtract(penalties, q8(17));
    }
    bonuses = add(bonuses, query.proposed_strength());
    return add(add(bonuses, context.other_attack_q8), penalties);
}

// Linux XP2 RVA 0x2bd99d0
std::int32_t GetDefenseStrengthModifier(const MeleeUnit& defender, const MeleeUnit& attacker,
                                        const MeleeContext& context)
{
    if (defender.formation_class == FormationClass::support && defender.GetCombat() == 0
        && defender.anti_air_combat == 0) {
        return 0;
    }
    const auto penalties = health_and_fuel(defender);
    if (defender.embarked && !defender.can_fight_embarked && context.pass_results_to_modifiers) {
        return penalties;
    }
    const StrengthQueries query{context, defender, attacker, false};
    auto bonuses = GetBonusesVsOpponent(defender, attacker.barbarian);
    if (defender.combat_domain() == 1) {
        bonuses = add(bonuses, GetAirSupportBonus(defender, context));
    } else if (defender.anti_air_combat > 0 && attacker.combat_domain() == 1) {
        bonuses = add(bonuses, GetAntiAirSupportBonus(defender, context));
        bonuses = add(bonuses, GetAntiAirDefenseBonus(defender, context));
    } else {
        bonuses = add(bonuses, query.bonus(Bonus::territory));
        bonuses = add(bonuses, GetTerrainBonus(attacker, context));
        bonuses = add(bonuses, GetFortificationBonus(defender));
        bonuses = add(bonuses, context.type == CombatType::religious
            ? query.bonus(Bonus::religious_support) : GetSupportBonus(defender, context));
        bonuses = query.common_bonuses(bonuses);
    }
    bonuses = add(bonuses, query.proposed_strength());
    return add(add(bonuses, context.other_defense_q8), penalties);
}

// Linux XP2 RVA 0x2bdf560
std::int32_t GetAttackStrengthModifier(const MeleeUnit& attacker, const RangedOperations::District& district,
                                       bool ignore_ranged_penalty, const MeleeContext& context)
{
    auto total = add(health_and_fuel(attacker), GetAmphibiousAttackPenalty(attacker, context));
    if (context.type == CombatType::ranged && attacker.combat_domain() != 0 && !ignore_ranged_penalty)
        total = subtract(total, q8(17));
    const MeleeUnit opponent{.owner = district.site.owner, .barbarian = district.barbarian};
    const StrengthQueries query{context, attacker, opponent, true};
    total = add(total, GetBonusesVsOpponent(attacker, district.barbarian));
    total = add(total, query.bonus(Bonus::territory));
    total = add(total, GetMiscellaneousAttackBonus(attacker));
    total = query.common_bonuses(total, true);
    return add(add(total, query.proposed_strength()), context.other_attack_q8);
}

// Linux XP2 RVA 0x2bdd250
std::int32_t GetDefenseStrengthModifier(const RangedOperations::District& district,
                                        const MeleeUnit& attacker, const MeleeContext& context)
{
    const auto& damage = district.damage;
    if (!damage.garrison_max) return 0;
    const auto percent = multiply(damage.garrison_damage, 100) / damage.garrison_max;
    auto reduction = district.garrison_reduction_percent;
    if (district.strike) {
        const auto* unit = district.strike->GetGarrisonedUnit();
        reduction = unit ? unit->health.GetStrengthReductionForDamageModifier() : 0;
    }
    auto total = subtract(0, CityRangeAttack::Manager::GetDistrictStrengthReductionForDamage(percent, reduction));
    total = add(total, GetTerrainBonus(attacker, context));
    const auto* info = context.proposals ? context.proposals->GetCombatInfo(context.proposal_id) : nullptr;
    return add(add(total, info ? q8(info->defense) : 0), context.other_defense_q8);
}

// Linux XP2 RVA 0x2bdc950
std::int32_t GetDefenseStrengthModifier(const MeleeUnit& defender, std::int32_t district_owner,
                                        bool barbarian, const MeleeContext& context)
{
    const auto percent = multiply(defender.damage, 100) / max_hit_points;
    auto total = subtract(0, CityRangeAttack::Manager::GetDistrictStrengthReductionForDamage(
        percent, defender.GetStrengthReductionForDamageModifier()));
    if (defender.major && defender.fuel_reduction > 0) total = subtract(total, q8(defender.fuel_reduction));
    if (defender.embarked && !defender.can_fight_embarked) return total;
    const MeleeUnit opponent{.owner = district_owner, .barbarian = barbarian};
    const StrengthQueries query{context, defender, opponent, false};
    total = add(total, GetBonusesVsOpponent(defender, barbarian));
    total = add(total, query.bonus(Bonus::territory));
    total = add(total, GetTerrainBonus(opponent, context));
    total = add(total, GetFortificationBonus(defender));
    total = add(total, GetSupportBonus(defender, context));
    total = query.common_bonuses(total, true);
    return add(add(total, query.proposed_strength()), context.other_defense_q8);
}

namespace {
template<class Query>
std::int32_t with_proposal(MeleeContext& context, const GameEffects::ProposedCombat& proposal, Query query)
{
    if (!context.proposals) return query();
    auto& manager = *context.proposals;
    context.proposal_id = manager.ProposeCombat(proposal);
    const auto result = query();
    manager.ForgetCombat(context.proposal_id);
    return result;
}
} // namespace

// Linux XP2 RVA 0x2bde430
std::int32_t GetAttackStrengthModifier(const MeleeUnit& attacker, const MeleeUnit& defender,
                                       const GameCore::Map::IInstance::Plot* plot, MeleeContext context)
{
    return with_proposal(context, {attacker, defender, plot, context.type},
        [&] { return GetAttackStrengthModifier(attacker, defender, context); });
}

// Linux XP2 RVA 0x2bd98f0
std::int32_t GetDefenseStrengthModifier(const MeleeUnit& defender, const MeleeUnit& attacker,
                                        const GameCore::Map::IInstance::Plot* plot, MeleeContext context)
{
    return with_proposal(context, {attacker, defender, plot, context.type},
        [&] { return GetDefenseStrengthModifier(defender, attacker, context); });
}

// Linux XP2 RVA 0x2bdf470
std::int32_t GetAttackStrengthModifier(const MeleeUnit& attacker, const RangedOperations::District& district,
                                       bool ignore_ranged_penalty, const GameCore::Map::IInstance::Plot* plot, MeleeContext context)
{
    return with_proposal(context, {attacker, district.site.owner, plot, context.type},
        [&] { return GetAttackStrengthModifier(attacker, district, ignore_ranged_penalty, context); });
}

// Linux XP2 RVA 0x2bdd180
std::int32_t GetDefenseStrengthModifier(const RangedOperations::District& district, const MeleeUnit& attacker,
                                        MeleeContext context, GameEffects::CombatProposals& proposals)
{
    context.proposals = &proposals;
    return with_proposal(context, {attacker, district.site.owner, nullptr, context.type},
        [&] { return GetDefenseStrengthModifier(district, attacker, context); });
}

// Linux XP2 RVA 0x2bdc870
std::int32_t GetDefenseStrengthModifier(const MeleeUnit& defender, const CityRangeAttack::District& district,
                                        const GameCore::Map::IInstance::Plot* plot, MeleeContext context)
{
    return with_proposal(context, {district.key.owner, defender, plot, context.type},
        [&] { return GetDefenseStrengthModifier(defender, district.key.owner, district.barbarian, context); });
}

// Capture chance is queried only to format preview text, outside the simulation.
// Linux XP2 RVA 0x28cf960
MeleeDamage GenerateMeleeDamage(const MeleeUnit& attacker, const MeleeUnit& defender,
                                const MeleeContext& context, GameCore::Random* random)
{
    MeleeDamage result{};
    auto& a = result.attacker;
    auto& d = result.defender;
    const bool landing = context.has_target_plot && context.coastal_land && attacker.embarked;
    a.strength.base_q8 = q8(attacker.GetCombat(landing));
    d.strength.base_q8 = q8(defender.GetCombat());
    if (defender.formation_class != FormationClass::civilian) {
        auto modifiers = context;
        modifiers.type = CombatType::melee;
        if (auto* proposals = modifiers.proposals) {
            const auto* plot = context.has_target_plot && context.world
                ? context.world->map.GetPlot(context.world->target) : nullptr;
            modifiers.proposal_id = proposals->ProposeCombat({attacker, defender, plot, modifiers.type});
        }
        a.strength.modifier_q8 = GetAttackStrengthModifier(attacker, defender, modifiers);
        d.strength.modifier_q8 = GetDefenseStrengthModifier(defender, attacker, modifiers);
        d.damage_to = CalculateUnitVsUnitDamage(d.strength, a.strength, random);
        if (!defender.embarked || defender.can_fight_embarked) {
            a.damage_to = CalculateUnitVsUnitDamage(a.strength, d.strength, random);
        }
        if (defender.formation_class == FormationClass::support) {
            d.damage_to = max_hit_points;
        }
        d.final_damage_to = add(defender.damage, d.damage_to);
        a.final_damage_to = add(attacker.damage, a.damage_to);
        if (d.final_damage_to >= defender.max_damage && a.final_damage_to >= attacker.max_damage) {
            // Preserve one HP on the side with less excess damage. Ties favor the attacker.
            const bool save_defender = subtract(a.final_damage_to, attacker.max_damage)
                > subtract(d.final_damage_to, defender.max_damage);
            auto& survivor = save_defender ? d : a;
            const auto& unit = save_defender ? defender : attacker;
            survivor.final_damage_to = subtract(unit.max_damage, 1);
            survivor.damage_to = subtract(survivor.final_damage_to, unit.damage);
        }
        if (modifiers.proposals) modifiers.proposals->ForgetCombat(modifiers.proposal_id);
    }
    // Only the stored results are rounded. Both damage rolls used full precision.
    a.strength.modifier_q8 = q8(a.strength.RoundedModifier());
    d.strength.modifier_q8 = q8(d.strength.RoundedModifier());
    result.attacker_max = attacker.max_damage;
    result.defender_max = defender.max_damage;
    result.retaliates = true;
    return result;
}

} // namespace Combat

DamageParameters read_combat_inputs(std::istream& input)
{
    DamageParameters inputs{};
    inputs.attacker_strength_q8 = read_decimal<std::int32_t>(input, "invalid attacker strength");
    inputs.defender_strength_q8 = read_decimal<std::int32_t>(input, "invalid defender strength");
    inputs.defender_max_hp = read_decimal<std::int32_t>(input, "invalid defender max HP");
    inputs.outer_damage = read_decimal<std::int32_t>(input, "invalid outer damage");
    inputs.outer_max_hp = read_decimal<std::int32_t>(input, "invalid outer max HP");
    inputs.defense_hash = read_decimal<std::uint32_t>(input, "invalid defense hash");
    inputs.power_scaling_q8 = read_decimal<std::int32_t>(input, "invalid power scaling");
    inputs.min_damage = read_decimal<std::int32_t>(input, "invalid minimum damage");
    inputs.base_damage = read_decimal<std::int32_t>(input, "invalid base damage");
    inputs.power_dampener = read_decimal<std::int32_t>(input, "invalid power dampener");
    inputs.max_extra_damage = read_decimal<std::int32_t>(input, "invalid maximum extra damage");
    const auto bypass = read_decimal<std::int32_t>(input, "invalid outer defense bypass");
    if (bypass != 0 && bypass != 1) {
        throw std::invalid_argument("outer defense bypass must be 0 or 1");
    }
    inputs.bypass_outer_defenses = bypass == 1;
    return inputs;
}

void combat_command(std::istream& input, std::ostream& output)
{
    const auto inputs = read_combat_inputs(input);
    if ((input >> std::ws).eof()) {
        output << CalculateDamage(inputs) << '\n';
        return;
    }

    GameCore::Random random;
    random.seed = read_decimal<std::uint32_t>(input, "invalid random seed");
    random.calls = read_decimal<std::uint32_t>(input, "invalid random call count");
    if (!(input >> std::ws).eof()) {
        throw std::invalid_argument("unexpected trailing combat argument");
    }
    const auto damage = CalculateDamage(inputs, &random);
    output << damage << ' ' << random.seed << ' ' << random.calls << '\n';
}

} // namespace Simulation

namespace GameCore::Unit {

// XP2 pending 0x2c2ca00
AutoVariableString HealthModifiers::toString() const {
    /* XP2 assembly
    0x2c2ca00: push   r14
    0x2c2ca02: push   rbx
    0x2c2ca03: push   rax
    0x2c2ca04: mov    rbx,rsi
    0x2c2ca07: mov    r14,rdi
    0x2c2ca0a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2ca0f: mov    esi,0x80
    0x2c2ca14: mov    rdi,r14
    0x2c2ca17: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2ca1c: mov    edx,DWORD PTR [rbx]
    0x2c2ca1e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2c2ca21: mov    r8d,DWORD PTR [rbx+0x8]
    0x2c2ca25: movzx  r9d,BYTE PTR [rbx+0xc]
    0x2c2ca2a: lea    rsi,[rip+0x345cca]        # 2f726fb <typeinfo name for GameCore::Unit::Instance+0x90b>
    0x2c2ca31: xor    eax,eax
    0x2c2ca33: mov    rdi,r14
    0x2c2ca36: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2ca3b: mov    rax,r14
    0x2c2ca3e: add    rsp,0x8
    0x2c2ca42: pop    rbx
    0x2c2ca43: pop    r14
    0x2c2ca45: ret
    0x2c2ca46: mov    rbx,rax
    0x2c2ca49: mov    rdi,r14
    0x2c2ca4c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2ca51: mov    rdi,rbx
    0x2c2ca54: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c2ca00);
}

// XP2 pending 0x2c2ca60
AutoVariableString HealthReligionModifiers::toString() const {
    /* XP2 assembly
    0x2c2ca60: push   r14
    0x2c2ca62: push   rbx
    0x2c2ca63: push   rax
    0x2c2ca64: mov    rbx,rsi
    0x2c2ca67: mov    r14,rdi
    0x2c2ca6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2ca6f: mov    esi,0x80
    0x2c2ca74: mov    rdi,r14
    0x2c2ca77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2ca7c: mov    edx,DWORD PTR [rbx]
    0x2c2ca7e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2c2ca81: mov    r8d,DWORD PTR [rbx+0x8]
    0x2c2ca85: movzx  r9d,BYTE PTR [rbx+0xc]
    0x2c2ca8a: lea    rsi,[rip+0x345cce]        # 2f7275f <typeinfo name for GameCore::Unit::Instance+0x96f>
    0x2c2ca91: xor    eax,eax
    0x2c2ca93: mov    rdi,r14
    0x2c2ca96: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2ca9b: mov    rax,r14
    0x2c2ca9e: add    rsp,0x8
    0x2c2caa2: pop    rbx
    0x2c2caa3: pop    r14
    0x2c2caa5: ret
    0x2c2caa6: mov    rbx,rax
    0x2c2caa9: mov    rdi,r14
    0x2c2caac: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2cab1: mov    rdi,rbx
    0x2c2cab4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c2ca60);
}

} // namespace GameCore::Unit
