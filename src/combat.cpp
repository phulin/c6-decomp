#include "c6/combat.hpp"
#include "c6/game_effects_interfaces_objects.hpp"
#include "c6/combat_strength.hpp"
#include "c6/city_combat_state.hpp"
#include "c6/city_range_attack.hpp"
#include "c6/ranged_operations.hpp"
#include "c6/diplomacy.hpp"
#include "c6/found_city.hpp"
#include "c6/fortify.hpp"
#include "c6/policies.hpp"
#include "c6/starting_grants.hpp"
#include "c6/random.hpp"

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

namespace c6 {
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
std::int32_t CalculateDamage(const DamageParameters& inputs, Random* random)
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

namespace combat {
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
                const NotificationTarget id{static_cast<std::int16_t>(key.owner), 0, key.id};
                if (!id.IsValid()) continue;
                auto* player = world.player(id.owner);
                const auto* unit = player ? player->FindByID(id.id) : nullptr;
                if (!unit) continue;
                const auto& mover = player->movement.units.at(unit->id);
                visit(AdjacentUnit{unit->owner, unit->id, fortify::IsCombat(mover), mover.GetDomain() == 1,
                                   mover.IsEmbarked(), mover.activity == skip_turn::intercept,
                                   unit->health.damage, unit->health.anti_air_combat, unit->levied});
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
    return (modifier_q8 >> 8) + ((modifier_q8 >> 7) & 1);
}

// Linux XP2 RVA 0x23ca920
StrengthProposal::StrengthProposal(const MeleeUnit& a, const MeleeUnit& d,
                                   const Map::Plot* target, CombatType combat)
    : ProposedCombat{&a, std::nullopt, &d}, plot(target), type(combat)
{
}

// Linux XP2 RVA 0x23cab00
const std::vector<PostCombatYield>& StrengthProposal::GetPostCombatYields(std::int32_t player) const
{
    return PlayerIsAttacking(player) ? attack_yields : defense_yields;
}

// Linux XP2 RVA 0x23cab20
void StrengthProposal::AddPostCombatYield(std::int32_t player, std::int32_t yield, std::int32_t percent,
                                          bool earlier_era_only, bool religious)
{
    auto& list = PlayerIsAttacking(player) ? attack_yields : defense_yields;
    list.emplace_back(yield, percent, earlier_era_only, religious);
}

// Linux XP2 RVA 0x23508b0
void StrengthProposal::AdjustPlayerStrengthModifier(std::int32_t player, std::int32_t amount)
{
    auto& value = PlayerIsAttacking(player) ? attack : defense;
    value = add(value, amount);
}

// Linux XP2 RVA 0x23ca990
StrengthProposal::StrengthProposal(std::int32_t owner, const MeleeUnit& d, const Map::Plot* target,
                                   CombatType combat)
    : ProposedCombat{nullptr, owner, &d}, plot(target), type(combat) {}

// Linux XP2 RVA 0x23caa00
StrengthProposal::StrengthProposal(const MeleeUnit& a, std::int32_t owner, const Map::Plot* target,
                                   CombatType combat)
    : ProposedCombat{&a, {}, nullptr, owner}, plot(target), type(combat) {}

// Linux XP2 RVA 0x23caa70
StrengthProposal::StrengthProposal(const MeleeUnit& a, const Map::Plot* target)
    : ProposedCombat{&a, {}, nullptr}, plot(target), type(static_cast<CombatType>(0x61c414a2)) {}

// Linux XP2 RVA 0x23caae0
void StrengthProposal::AdjustOpponentStrengthModifier(std::int32_t player, std::int32_t amount) {
    auto& value = PlayerIsAttacking(player) ? defense : attack;
    value = add(value, amount);
}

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

// Linux XP2 RVA 0x23ef160
ProposalObject::ProposalObject(const StrengthProposal& proposal, modifiers::events::Objects* objects)
    : ModifierObject(0), info_(proposal), objects_(objects) {
    temporary = true;
}

// Linux XP2 RVA 0x23ef270
modifiers::ObjectTypeId ProposalObject::GetTypeId() const {
    return {{0x79,0x41,0xf6,0x3f,0xc6,0x56,0x94,0x48,0x8a,0x19,0x8d,0x81,0x93,0x04,0x30,0x96}};
}

// Linux XP2 RVA 0x23ef310
modifiers::events::ObjectInterface* ProposalObject::QueryInterface(const modifiers::ObjectTypeId& type, bool report) {
    using namespace modifiers::events;
    if (type == IProposedCombatInterface::GetInterfaceTypeId()) return static_cast<ProposedCombatInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId()) return static_cast<PlotInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && objects_ && objects_->unsupported_interface) objects_->unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23ef680
initialization::Initializer* ProposalObject::EditGame() {
    return objects_ ? &objects_->world.grants.game : nullptr;
}

// Linux XP2 RVA 0x23ef6a0
const initialization::Initializer* ProposalObject::GetGame() const {
    return objects_ ? &objects_->world.grants.game : nullptr;
}

// Linux XP2 RVA 0x23ef760
bool ProposalObject::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x23ef290
std::string ProposalObject::GetTypeName() const { return "LOC_MODIFIER_OBJECT_PROPOSED_COMBAT"; }

// Linux XP2 RVA 0x23ef2d0
std::string ProposalObject::GetName() const { return "ProposedCombat"; }

// Linux XP2 RVA 0x23ef540
bool ProposalObject::Less(const ModifierObject& other) const {
    if (other.GetTypeId() != GetTypeId()) return other.GetTypeId() < GetTypeId();
    return GetInstanceId() < other.GetInstanceId();
}

// Linux XP2 RVA 0x23ef5d0
bool ProposalObject::Equal(const ModifierObject& other) const {
    return other.GetTypeId() == GetTypeId() && GetInstanceId() == other.GetInstanceId();
}

// Linux XP2 RVA 0x23ef630
bool ProposalObject::IsTemporary() const { return true; }

// Linux XP2 RVA 0x23ef640
StrengthProposal& ProposalObject::EditCombat() { return info_; }

// Linux XP2 RVA 0x23ef660
const StrengthProposal& ProposalObject::GetCombat() const { return info_; }

// Linux XP2 RVA 0x23ef6c0
const Map::Plot* ProposalObject::GetPlot() const { return info_.plot; }

// Linux XP2 RVA 0x23ef6e0
std::int32_t ProposalObject::GetPlotIndex() const { return GetPlot() ? GetPlot()->index : -1; }

// Linux XP2 RVA 0x23ef710
PlotCoord ProposalObject::GetPlotLocation() const {
    return GetPlot() ? GetPlot()->location : PlotCoord::Default();
}

namespace {
ParticipantID participant(const MeleeUnit* u) {
    return u ? ParticipantID{u->owner, u->id} : ParticipantID{};
}

template<class Key>
void emit_if_bound(std::map<Key, CombatProposals::Event>& signals, Key key, const modifiers::Object& obj) {
    const auto it = signals.find(key);
    if (it != signals.end()) it->second.Emit(obj);
}

template<class Key>
requirements::Unsubscribe subscribe(std::map<Key, CombatProposals::Event>& signals,
                                    Key key, CombatProposals::Event::Callback callback) {
    auto off = signals[key].Subscribe(std::move(callback));
    std::erase_if(signals, [](const auto& entry) { return entry.second.Empty(); });
    return off;
}
} // namespace

// Linux XP2 RVA 0x23ca1a0
CombatProposals::CombatProposals(modifiers::ModifierSystem* system) : system_(system) {
    event_.Subscribe(
        // Linux XP2 RVA 0x2419690
        [this](const modifiers::Object& obj) {
            const auto* proposal = dynamic_cast<const ProposalObject*>(obj.get());
            if (!proposal) return;
            const auto& c = proposal->GetCombat();
            auto a = c.attacker ? c.attacker->owner : c.attacking_district_owner.value_or(-1);
            auto d = c.defender ? c.defender->owner : c.defending_district_owner.value_or(-1);
            if (a != -1) emit_if_bound(by_player_, a, obj);
            if (d != -1 && d != a) emit_if_bound(by_player_, d, obj);
        });
    event_.Subscribe(
        // Linux XP2 RVA 0x2419860
        [this](const modifiers::Object& obj) {
            const auto* proposal = dynamic_cast<const ProposalObject*>(obj.get());
            if (!proposal) return;
            const auto& c = proposal->GetCombat();
            const auto a = participant(c.attacker);
            const auto d = participant(c.defender);
            auto valid = [](ParticipantID id) {
                return std::uint16_t(id.owner) != UINT16_MAX && id.id != UINT32_MAX;
            };
            if (valid(a)) emit_if_bound(by_unit_, a, obj);
            if (valid(d) && d != a) emit_if_bound(by_unit_, d, obj);
        });
}

// Linux XP2 RVA 0x2341480
const modifiers::Objects& CombatProposals::GetCollection() const { return active_; }

// Linux XP2 RVA 0x2399890
CombatProposals::Event& CombatProposals::GetCombatProposedEvent() { return event_; }

// Linux XP2 RVA 0x2341590
requirements::Unsubscribe CombatProposals::WhenPlayerCombatProposed(std::int32_t key, Event::Callback fn) {
    return subscribe(by_player_, key, std::move(fn));
}

// Linux XP2 RVA 0x2343600
requirements::Unsubscribe CombatProposals::WhenUnitCombatProposed(ParticipantID key, Event::Callback fn) {
    return subscribe(by_unit_, key, std::move(fn));
}

// Linux XP2 RVA 0x23ca480
CombatProposals::Id CombatProposals::ProposeCombat(const StrengthProposal& combat) {
    const Id id = ++serial_;
    auto object = std::make_shared<ProposalObject>(combat, objects);
    object->SetInstanceId(static_cast<std::int32_t>(id));
    active_.push_back(object);
    event_.Emit(object);
    if (proposed) proposed(id, object->EditCombat());
    return id;
}

// Linux XP2 RVA 0x23ca8a0
const StrengthProposal* CombatProposals::GetCombatInfo(Id id) const {
    for (const auto& obj : active_)
        if (Id(obj->GetInstanceId()) == id) return &static_cast<const ProposalObject&>(*obj).GetCombat();
    return nullptr;
}

// Linux XP2 RVA 0x23ca7c0
modifiers::Modifiers CombatProposals::GetModifiers(Id id) const {
    if (system_) {
        for (const auto& obj : active_)
            if (Id(obj->GetInstanceId()) == id) return system_->GetModifiersAffecting(obj);
    }
    return {};
}

void CombatProposals::Destroy(const modifiers::Object& obj) {
    if (system_) system_->ObjectDestroyed(obj);
    else obj->GetOnDestroyed().Emit(obj);
    if (destroyed) destroyed(Id(obj->GetInstanceId()), static_cast<ProposalObject&>(*obj).EditCombat());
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
    modifiers::Objects previous;
    previous.swap(active_);
    for (const auto& object : previous) Destroy(object);
}

// Linux XP2 RVA 0x2bd8b80
std::int32_t CalculateUnitVsUnitDamage(Strength defender, Strength attacker, Random* random)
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

// Linux XP2 RVA 0x2357770
bool AdjustUnitFlankingBonusModifier::Initialize(std::optional<std::int32_t> percent_q8)
{
    amount = percent_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23577f0
bool AdjustUnitFlankingBonusModifier::Apply(MeleeUnit& unit) const
{
    unit.ChangeFlankingBonusModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2357810
bool AdjustUnitFlankingBonusModifier::Remove(MeleeUnit& unit) const
{
    // XP2 uses sete after comparing the stored amount with zero.
    unit.ChangeFlankingBonusModifier(amount == 0);
    return true;
}

// Linux XP2 RVA 0x2423150
void MeleeUnit::ChangeSupportBonusModifier(std::int32_t delta)
{
    support_percent = add(support_percent, delta);
}

// Linux XP2 RVA 0x235b870
bool AdjustUnitSupportBonusModifier::Initialize(std::optional<std::int32_t> percent_q8)
{
    amount = percent_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x235b8f0
bool AdjustUnitSupportBonusModifier::Apply(MeleeUnit& unit) const
{
    unit.ChangeSupportBonusModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235b910
bool AdjustUnitSupportBonusModifier::Remove(MeleeUnit& unit) const
{
    // XP2 uses sete after comparing the stored amount with zero.
    unit.ChangeSupportBonusModifier(amount == 0);
    return true;
}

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
std::int32_t GetNumberHolyCitiesCombatBonus(const MeleeUnit* unit, const religion::GameReligion& game,
                                             std::span<const religion::PlayerReligion* const> ever_alive)
{
    if (!unit || unit->owner == -1) return 0;
    const auto it = std::ranges::find(ever_alive, unit->owner, &religion::PlayerReligion::id);
    if (it == ever_alive.end()) return 0;
    const auto type = (*it)->GetReligionTypeCreated(game);
    if (type == religion::none) return 0;
    const auto count = religion::GetNumHolySitesFollowingReligion({**it, game}, true, ever_alive);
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
std::int32_t GetNumberMilitaryPoliciesCombatBonus(const MeleeUnit* unit, const policies::Rules& rules,
                                                  const policies::PlayerPolicies& player,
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
StrengthRules* StrengthRules::Get(const components::RuleManager& rules)
{
    return dynamic_cast<StrengthRules*>(rules.GetRules(initialization::MakeHash("COMBAT")));
}

// Linux XP2 RVA 0x2bd8930
void StrengthRules::Initialize()
{
    state = 0;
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
std::int32_t GetAttackStrengthModifier(const MeleeUnit& attacker, const ranged_operations::District& district,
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
std::int32_t GetDefenseStrengthModifier(const ranged_operations::District& district,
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
    auto total = subtract(0, city_range_attack::Manager::GetDistrictStrengthReductionForDamage(percent, reduction));
    total = add(total, GetTerrainBonus(attacker, context));
    const auto* info = context.proposals ? context.proposals->GetCombatInfo(context.proposal_id) : nullptr;
    return add(add(total, info ? q8(info->defense) : 0), context.other_defense_q8);
}

// Linux XP2 RVA 0x2bdc950
std::int32_t GetDefenseStrengthModifier(const MeleeUnit& defender, std::int32_t district_owner,
                                        bool barbarian, const MeleeContext& context)
{
    const auto percent = multiply(defender.damage, 100) / max_hit_points;
    auto total = subtract(0, city_range_attack::Manager::GetDistrictStrengthReductionForDamage(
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
std::int32_t with_proposal(MeleeContext& context, const StrengthProposal& proposal, Query query)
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
                                       const Map::Plot* plot, MeleeContext context)
{
    return with_proposal(context, {attacker, defender, plot, context.type},
        [&] { return GetAttackStrengthModifier(attacker, defender, context); });
}

// Linux XP2 RVA 0x2bd98f0
std::int32_t GetDefenseStrengthModifier(const MeleeUnit& defender, const MeleeUnit& attacker,
                                        const Map::Plot* plot, MeleeContext context)
{
    return with_proposal(context, {attacker, defender, plot, context.type},
        [&] { return GetDefenseStrengthModifier(defender, attacker, context); });
}

// Linux XP2 RVA 0x2bdf470
std::int32_t GetAttackStrengthModifier(const MeleeUnit& attacker, const ranged_operations::District& district,
                                       bool ignore_ranged_penalty, const Map::Plot* plot, MeleeContext context)
{
    return with_proposal(context, {attacker, district.site.owner, plot, context.type},
        [&] { return GetAttackStrengthModifier(attacker, district, ignore_ranged_penalty, context); });
}

// Linux XP2 RVA 0x2bdd180
std::int32_t GetDefenseStrengthModifier(const ranged_operations::District& district, const MeleeUnit& attacker,
                                        MeleeContext context, CombatProposals& proposals)
{
    context.proposals = &proposals;
    return with_proposal(context, {attacker, district.site.owner, nullptr, context.type},
        [&] { return GetDefenseStrengthModifier(district, attacker, context); });
}

// Linux XP2 RVA 0x2bdc870
std::int32_t GetDefenseStrengthModifier(const MeleeUnit& defender, const city_range_attack::District& district,
                                        const Map::Plot* plot, MeleeContext context)
{
    return with_proposal(context, {district.key.owner, defender, plot, context.type},
        [&] { return GetDefenseStrengthModifier(defender, district.key.owner, district.barbarian, context); });
}

// Capture chance is queried only to format preview text, outside the simulation.
// Linux XP2 RVA 0x28cf960
MeleeDamage GenerateMeleeDamage(const MeleeUnit& attacker, const MeleeUnit& defender,
                                const MeleeContext& context, Random* random)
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
    if (context.experience) {
        const bool kill = d.final_damage_to >= max_hit_points;
        result.defender_xp = context.experience(false, kill);
        result.attacker_xp = context.experience(true, kill);
    }
    result.advances = !context.defender_count || context.defender_count() < 2;
    result.retaliates = true;
    return result;
}

} // namespace combat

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

    Random random;
    random.seed = read_decimal<std::uint32_t>(input, "invalid random seed");
    random.calls = read_decimal<std::uint32_t>(input, "invalid random call count");
    if (!(input >> std::ws).eof()) {
        throw std::invalid_argument("unexpected trailing combat argument");
    }
    const auto damage = CalculateDamage(inputs, &random);
    output << damage << ' ' << random.seed << ' ' << random.calls << '\n';
}

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Rules::Combat::Instance
// XP2 pending 0x2be25b0
GameCore::Rules::Combat::Instance::~Instance() {
    /* XP2 assembly
    0x2be25b0: push   rbx
    0x2be25b1: mov    rbx,rdi
    0x2be25b4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2be25b9: mov    rdi,rbx
    0x2be25bc: pop    rbx
    0x2be25bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2be25b0";
}
// XP2 pending 0x2bd88e0
GameCore::Rules::Combat::Instance::Instance() {
    /* XP2 assembly
    0x2bd88e0: push   rbx
    0x2bd88e1: mov    rbx,rdi
    0x2bd88e4: call   1f937b0 <GameCore::Rules::Combat::Shared::Instance::Instance()@plt>
    0x2bd88e9: mov    rdi,rbx
    0x2bd88ec: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bd88f1: mov    rax,QWORD PTR [rip+0xf38718]        # 3b11010 <vtable for GameCore::Rules::Combat::Instance+0x2e010>
    0x2bd88f8: add    rax,0x10
    0x2bd88fc: mov    QWORD PTR [rbx],rax
    0x2bd88ff: mov    DWORD PTR [rbx+0x8],0x0
    0x2bd8906: pop    rbx
    0x2bd8907: ret
    */
    throw "TODO: reconstruct 0x2bd88e0";
}
// XP2 pending 0x2bd88b0
bool GameCore::Rules::Combat::Instance::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x2bd88b0: mov    al,0x1
    0x2bd88b2: cmp    esi,0x8256dbe1
    0x2bd88b8: je     2bd88be
    0x2bd88ba: test   esi,esi
    0x2bd88bc: jne    2bd88bf
    0x2bd88be: ret
    0x2bd88bf: xor    eax,eax
    0x2bd88c1: ret
    */
    throw "TODO: reconstruct 0x2bd88b0";
}
// XP2 pending 0x2bd88d0
bool GameCore::Rules::Combat::Instance::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2bd88d0: cmp    esi,0x8256dbe1
    0x2bd88d6: sete   al
    0x2bd88d9: ret
    */
    throw "TODO: reconstruct 0x2bd88d0";
}
// XP2 pending 0x2be25d0
uint GameCore::Rules::Combat::Instance::GetID() const {
    /* XP2 assembly
    0x2be25d0: mov    eax,0x8256dbe1
    0x2be25d5: ret
    */
    throw "TODO: reconstruct 0x2be25d0";
}
// XP2 pending 0x2bd8940
void GameCore::Rules::Combat::Instance::InitializePostLoad() {
    /* XP2 assembly
    0x2bd8940: ret
    */
    throw "TODO: reconstruct 0x2bd8940";
}
// XP2 pending 0x2bd8950
void GameCore::Rules::Combat::Instance::Uninitialize() {
    /* XP2 assembly
    0x2bd8950: mov    rdi,QWORD PTR [rip+0x102de09]        # 3c06760 <GameCore::Rules::Combat::ms_pkInstance>
    0x2bd8957: test   rdi,rdi
    0x2bd895a: je     2bd8967
    0x2bd895c: push   rax
    0x2bd895d: mov    rax,QWORD PTR [rdi]
    0x2bd8960: call   QWORD PTR [rax+0x8]
    0x2bd8963: add    rsp,0x8
    0x2bd8967: mov    QWORD PTR [rip+0x102ddee],0x0        # 3c06760 <GameCore::Rules::Combat::ms_pkInstance>
    0x2bd8972: ret
    */
    throw "TODO: reconstruct 0x2bd8950";
}
// XP2 pending 0x2bd8910
void GameCore::Rules::Combat::Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bd8910: lea    rax,[rdi+0x8]
    0x2bd8914: mov    rdi,rsi
    0x2bd8917: mov    rsi,rax
    0x2bd891a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    throw "TODO: reconstruct 0x2bd8910";
}
// XP2 pending 0x2bd8920
void GameCore::Rules::Combat::Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bd8920: ret
    */
    throw "TODO: reconstruct 0x2bd8920";
}
// XP2 pending 0x2bde1a0
GameCore::FixedPoint GameCore::Rules::Combat::Instance::GetPopulationDefenseBoost(int iPopulation) {
    /* XP2 assembly
    0x2bde1a0: push   rbp
    0x2bde1a1: push   r14
    0x2bde1a3: push   rbx
    0x2bde1a4: sub    rsp,0x10
    0x2bde1a8: mov    r14d,edx
    0x2bde1ab: mov    rbx,rdi
    0x2bde1ae: xor    esi,esi
    0x2bde1b0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2bde1b5: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2bde1ba: mov    rdi,rax
    0x2bde1bd: call   1f6a2e0 <GameCore::Game::GlobalParameters::COMBAT_POPULATION_PER_STRENGTH() const@plt>
    0x2bde1c2: mov    ebp,eax
    0x2bde1c4: test   ebp,ebp
    0x2bde1c6: je     2bde208
    0x2bde1c8: mov    rdi,rbx
    0x2bde1cb: mov    esi,r14d
    0x2bde1ce: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2bde1d3: mov    r14,rsp
    0x2bde1d6: mov    rdi,r14
    0x2bde1d9: mov    esi,ebp
    0x2bde1db: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2bde1e0: lea    rbp,[rsp+0x8]
    0x2bde1e5: mov    rdi,rbp
    0x2bde1e8: mov    rsi,rbx
    0x2bde1eb: mov    rdx,r14
    0x2bde1ee: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2bde1f3: mov    rdi,rbp
    0x2bde1f6: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2bde1fb: call   1e1c460 <ceilf@plt>
    0x2bde200: mov    rdi,rbx
    0x2bde203: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x2bde208: mov    rax,rbx
    0x2bde20b: add    rsp,0x10
    0x2bde20f: pop    rbx
    0x2bde210: pop    r14
    0x2bde212: pop    rbp
    0x2bde213: ret
    */
    throw "TODO: reconstruct 0x2bde1a0";
}
// XP2 pending 0x2be0030
bool GameCore::Rules::Combat::Instance::IsBetterAntiAirThan(const GameCore::Unit::Instance * pNewUnit, const GameCore::Unit::Instance * pExistingUnit, const GameCore::District::Instance * pkAttacker) {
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
    throw "TODO: reconstruct 0x2be0030";
}
// XP2 pending 0x2be0630
bool GameCore::Rules::Combat::Instance::CanAttackTarget(GameCore::PlayerTypes eAttacker, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType) {
    /* XP2 assembly
    0x2be0630: push   rbx
    0x2be0631: mov    ebx,esi
    0x2be0633: cmp    ebx,0xffffffff
    0x2be0636: je     2be064f
    0x2be0638: test   rdx,rdx
    0x2be063b: je     2be064f
    0x2be063d: mov    rdi,rdx
    0x2be0640: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2be0645: mov    esi,ebx
    0x2be0647: mov    edx,eax
    0x2be0649: pop    rbx
    0x2be064a: jmp    1f2a7f0 <GameCore::Rules::Combat::Instance::CanAttackPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::CombatTypes)@plt>
    0x2be064f: xor    eax,eax
    0x2be0651: pop    rbx
    0x2be0652: ret
    */
    throw "TODO: reconstruct 0x2be0630";
}
// XP2 pending 0x2be05b0
bool GameCore::Rules::Combat::Instance::CanAttackTarget(const GameCore::District::Instance * pkAttacker, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType) {
    /* XP2 assembly
    0x2be05b0: push   r14
    0x2be05b2: push   rbx
    0x2be05b3: push   rax
    0x2be05b4: mov    r14,rdx
    0x2be05b7: mov    rbx,rsi
    0x2be05ba: test   rbx,rbx
    0x2be05bd: je     2be05f7
    0x2be05bf: test   r14,r14
    0x2be05c2: je     2be05f7
    0x2be05c4: mov    rdi,rbx
    0x2be05c7: call   1f72090 <GameCore::District::Instance::CanAttack() const@plt>
    0x2be05cc: test   al,al
    0x2be05ce: je     2be05f7
    0x2be05d0: mov    rdi,r14
    0x2be05d3: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2be05d8: cmp    eax,0x1
    0x2be05db: je     2be05f7
    0x2be05dd: mov    rdi,r14
    0x2be05e0: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2be05e5: cmp    eax,0x2
    0x2be05e8: je     2be05f7
    0x2be05ea: mov    rdi,r14
    0x2be05ed: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2be05f2: cmp    eax,0x1
    0x2be05f5: jne    2be0601
    0x2be05f7: xor    eax,eax
    0x2be05f9: add    rsp,0x8
    0x2be05fd: pop    rbx
    0x2be05fe: pop    r14
    0x2be0600: ret
    0x2be0601: mov    rdi,rbx
    0x2be0604: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2be0609: mov    ebx,eax
    0x2be060b: mov    rdi,r14
    0x2be060e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2be0613: mov    esi,ebx
    0x2be0615: mov    edx,eax
    0x2be0617: add    rsp,0x8
    0x2be061b: pop    rbx
    0x2be061c: pop    r14
    0x2be061e: jmp    1f2a7f0 <GameCore::Rules::Combat::Instance::CanAttackPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::CombatTypes)@plt>
    */
    throw "TODO: reconstruct 0x2be05b0";
}
// XP2 pending 0x2be0900
int GameCore::Rules::Combat::Instance::CalculateAdditionalPlunder(const GameCore::Unit::Instance * pkAttacker, GameCore::DistrictTypes eDistrict, int iAmount) {
    /* XP2 assembly
    0x2be0900: push   rbp
    0x2be0901: push   r15
    0x2be0903: push   r14
    0x2be0905: push   rbx
    0x2be0906: push   rax
    0x2be0907: mov    r15d,ecx
    0x2be090a: mov    ebx,edx
    0x2be090c: mov    rbp,rsi
    0x2be090f: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2be0914: mov    rdi,rax
    0x2be0917: mov    esi,ebx
    0x2be0919: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x2be091e: test   rax,rax
    0x2be0921: je     2be09bc
    0x2be0927: test   rbp,rbp
    0x2be092a: je     2be09a2
    0x2be092c: mov    rdi,rbp
    0x2be092f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2be0934: cmp    eax,0xffffffff
    0x2be0937: je     2be09a2
    0x2be0939: mov    rdi,rbp
    0x2be093c: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2be0941: mov    edi,eax
    0x2be0943: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2be0948: mov    r14,rax
    0x2be094b: mov    rdi,r14
    0x2be094e: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2be0953: mov    rdi,rax
    0x2be0956: call   1f81050 <GameCore::Player::Techs::GetPercentCompleteAllTechs() const@plt>
    0x2be095b: mov    ebp,eax
    0x2be095d: mov    rdi,r14
    0x2be0960: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2be0965: mov    rdi,rax
    0x2be0968: call   1e1fb60 <GameCore::Player::Culture::GetPercentCompleteAllCivics() const@plt>
    0x2be096d: cmp    ebp,eax
    0x2be096f: cmovl  ebp,eax
    0x2be0972: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2be0977: mov    rbx,rax
    0x2be097a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2be097f: mov    rdi,rax
    0x2be0982: call   1f057e0 <GameCore::Game::GlobalParameters::GAME_COST_ESCALATION() const@plt>
    0x2be0987: mov    esi,0x1
    0x2be098c: mov    rdi,rbx
    0x2be098f: mov    edx,r15d
    0x2be0992: mov    ecx,eax
    0x2be0994: mov    r8d,ebp
    0x2be0997: mov    r9,r14
    0x2be099a: call   1f9ddb0 <GameCore::Rules::Economic::Instance::ComputeCostEscalation(GameCore::CostProgressionModels, int, int, int, GameCore::Player::Instance const*)@plt>
    0x2be099f: mov    r15d,eax
    0x2be09a2: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2be09a7: mov    rdi,rax
    0x2be09aa: mov    esi,r15d
    0x2be09ad: add    rsp,0x8
    0x2be09b1: pop    rbx
    0x2be09b2: pop    r14
    0x2be09b4: pop    r15
    0x2be09b6: pop    rbp
    0x2be09b7: jmp    1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x2be09bc: xor    eax,eax
    0x2be09be: add    rsp,0x8
    0x2be09c2: pop    rbx
    0x2be09c3: pop    r14
    0x2be09c5: pop    r15
    0x2be09c7: pop    rbp
    0x2be09c8: ret
    */
    throw "TODO: reconstruct 0x2be0900";
}
// XP2 pending 0x2be0dd0
bool GameCore::Rules::Combat::Instance::CanDeployWMD(const GameCore::District::Instance * pkAttacker, int iInitialDamage, GameCore::Combat::Results * pkResults) {
    /* XP2 assembly
    0x2be0dd0: push   rbp
    0x2be0dd1: push   r14
    0x2be0dd3: push   rbx
    0x2be0dd4: mov    r14,rcx
    0x2be0dd7: mov    ebp,edx
    0x2be0dd9: test   rsi,rsi
    0x2be0ddc: je     2be0e15
    0x2be0dde: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2be0de3: mov    rdi,rax
    0x2be0de6: call   1e2f490 <GameCore::Game::GlobalParameters::COMBAT_MIN_HEALTH_PERCENT_TO_AIR_PILLAGE() const@plt>
    0x2be0deb: mov    ebx,eax
    0x2be0ded: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2be0df2: mov    rdi,rax
    0x2be0df5: call   1e96d40 <GameCore::Game::GlobalParameters::COMBAT_MAX_HIT_POINTS() const@plt>
    0x2be0dfa: mov    ecx,0x64
    0x2be0dff: sub    ecx,ebp
    0x2be0e01: cmp    ecx,ebx
    0x2be0e03: jge    2be0e2b
    0x2be0e05: test   eax,eax
    0x2be0e07: jle    2be0e2b
    0x2be0e09: test   r14,r14
    0x2be0e0c: je     2be0e27
    0x2be0e0e: mov    esi,0xf9a6f7ae
    0x2be0e13: jmp    2be0e1f
    0x2be0e15: test   r14,r14
    0x2be0e18: je     2be0e27
    0x2be0e1a: mov    esi,0x705bcd2e
    0x2be0e1f: mov    rdi,r14
    0x2be0e22: call   1f1b9b0 <GameCore::Combat::Results::SetWMDStatus(GameCore::WMDStatus)@plt>
    0x2be0e27: xor    ebp,ebp
    0x2be0e29: jmp    2be0e40
    0x2be0e2b: mov    bpl,0x1
    0x2be0e2e: test   r14,r14
    0x2be0e31: je     2be0e40
    0x2be0e33: mov    esi,0x1aac97de
    0x2be0e38: mov    rdi,r14
    0x2be0e3b: call   1f1b9b0 <GameCore::Combat::Results::SetWMDStatus(GameCore::WMDStatus)@plt>
    0x2be0e40: mov    eax,ebp
    0x2be0e42: pop    rbx
    0x2be0e43: pop    r14
    0x2be0e45: pop    rbp
    0x2be0e46: ret
    */
    throw "TODO: reconstruct 0x2be0dd0";
}
// XP2 pending 0x2be0e60
bool GameCore::Rules::Combat::Instance::CanWMDStrikePlot(const GameCore::PlayerTypes eAttacker, const GameCore::WMDTypes eWMD, const GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2be0e60: push   rbp
    0x2be0e61: push   r15
    0x2be0e63: push   r14
    0x2be0e65: push   r12
    0x2be0e67: push   rbx
    0x2be0e68: sub    rsp,0x70
    0x2be0e6c: mov    r15,rcx
    0x2be0e6f: mov    r14d,edx
    0x2be0e72: mov    ebp,esi
    0x2be0e74: mov    rbx,rdi
    0x2be0e77: xor    eax,eax
    0x2be0e79: cmp    ebp,0xffffffff
    0x2be0e7c: je     2be0f45
    0x2be0e82: test   r15,r15
    0x2be0e85: je     2be0f45
    0x2be0e8b: mov    edi,ebp
    0x2be0e8d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2be0e92: mov    rdi,rax
    0x2be0e95: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2be0e9a: mov    BYTE PTR [rsp+0x1f],0x1
    0x2be0e9f: mov    QWORD PTR [rsp+0x20],rbx
    0x2be0ea4: mov    DWORD PTR [rsp+0x28],ebp
    0x2be0ea8: lea    rax,[rsp+0x1f]
    0x2be0ead: mov    QWORD PTR [rsp+0x30],rax
    0x2be0eb2: lea    rdi,[rsp+0x20]
    0x2be0eb7: mov    rsi,r15
    0x2be0eba: call   2be0f70 <GameCore::Rules::Combat::Instance::CanWMDStrikePlot(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::Map::Plot::Instance const*)::$_0::operator()(GameCore::Map::Plot::Instance const*) const>
    0x2be0ebf: cmp    BYTE PTR [rsp+0x1f],0x0
    0x2be0ec4: je     2be0f43
    0x2be0ec6: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2be0ecb: mov    rdi,rax
    0x2be0ece: mov    esi,r14d
    0x2be0ed1: call   1e57b20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::At(unsigned int) const@plt>
    0x2be0ed6: test   rax,rax
    0x2be0ed9: je     2be0f39
    0x2be0edb: mov    rdi,rax
    0x2be0ede: call   1eba730 <GameCore::Definition::WMD::GetBlastRadius() const@plt>
    0x2be0ee3: mov    r12d,eax
    0x2be0ee6: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2be0eeb: mov    rbp,rax
    0x2be0eee: lea    r14,[rsp+0x38]
    0x2be0ef3: mov    rdi,r14
    0x2be0ef6: mov    rsi,r15
    0x2be0ef9: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2be0efe: mov    rax,QWORD PTR [rsp+0x30]
    0x2be0f03: mov    QWORD PTR [rsp+0x10],rax
    0x2be0f08: movups xmm0,XMMWORD PTR [rsp+0x20]
    0x2be0f0d: movups XMMWORD PTR [rsp],xmm0
    0x2be0f11: lea    rbx,[rsp+0x40]
    0x2be0f16: mov    rdi,rbx
    0x2be0f19: call   2be1090 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Rules::Combat::Instance::CanWMDStrikePlot(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::Map::Plot::Instance const*)::$_0, void>(GameCore::Rules::Combat::Instance::CanWMDStrikePlot(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::Map::Plot::Instance const*)::$_0)>
    0x2be0f1e: mov    rdi,rbp
    0x2be0f21: mov    rsi,r14
    0x2be0f24: mov    edx,r12d
    0x2be0f27: mov    rcx,rbx
    0x2be0f2a: call   1e78ac0 <GameCore::Map::IInstance::IterateRing(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2be0f2f: lea    rdi,[rsp+0x40]
    0x2be0f34: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2be0f39: cmp    BYTE PTR [rsp+0x1f],0x0
    0x2be0f3e: setne  al
    0x2be0f41: jmp    2be0f45
    0x2be0f43: xor    eax,eax
    0x2be0f45: add    rsp,0x70
    0x2be0f49: pop    rbx
    0x2be0f4a: pop    r12
    0x2be0f4c: pop    r14
    0x2be0f4e: pop    r15
    0x2be0f50: pop    rbp
    0x2be0f51: ret
    0x2be0f52: mov    rbx,rax
    0x2be0f55: lea    rdi,[rsp+0x40]
    0x2be0f5a: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2be0f5f: mov    rdi,rbx
    0x2be0f62: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2be0e60";
}
// XP2 pending 0x2be1310
bool GameCore::Rules::Combat::Instance::HasRivalUnit(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::ComponentIDFixedVector & kCompareList) {
    /* XP2 assembly
    0x2be1310: push   rbp
    0x2be1311: push   r15
    0x2be1313: push   r14
    0x2be1315: push   r13
    0x2be1317: push   r12
    0x2be1319: push   rbx
    0x2be131a: sub    rsp,0x78
    0x2be131e: mov    r14,rdx
    0x2be1321: mov    rbx,rsi
    0x2be1324: lea    rbp,[rsp+0x10]
    0x2be1329: mov    rdi,rbp
    0x2be132c: call   1e66f50 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance const*, 8u, 1u, 51u> >::Vector()@plt>
    0x2be1331: mov    rdi,rbx
    0x2be1334: mov    rsi,rbp
    0x2be1337: call   1ec13a0 <GameCore::Formation::Instance::GetUnits(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance const*, 8u, 1u, 51u> >*) const@plt>
    0x2be133c: test   eax,eax
    0x2be133e: je     2be13ca
    0x2be1344: lea    rbx,[rsp+0x10]
    0x2be1349: mov    rdi,rbx
    0x2be134c: call   1f217c0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance const*, 8u, 1u, 51u> >::begin()@plt>
    0x2be1351: mov    r12,rax
    0x2be1354: mov    rdi,rbx
    0x2be1357: call   1f60330 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance const*, 8u, 1u, 51u> >::end()@plt>
    0x2be135c: mov    QWORD PTR [rsp],rax
    0x2be1360: cmp    r12,rax
    0x2be1363: je     2be13ca
    0x2be1365: lea    r13,[rsp+0x8]
    0x2be136a: mov    rbx,QWORD PTR [r12]
    0x2be136e: mov    rdi,r14
    0x2be1371: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2be1376: mov    rbp,rax
    0x2be1379: mov    rdi,r14
    0x2be137c: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2be1381: mov    r15,rax
    0x2be1384: cmp    rbp,r15
    0x2be1387: je     2be13c0
    0x2be1389: nop    DWORD PTR [rax+0x0]
    0x2be1390: mov    rdi,r13
    0x2be1393: mov    rsi,rbp
    0x2be1396: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2be139b: mov    rdi,r13
    0x2be139e: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2be13a3: test   rax,rax
    0x2be13a6: je     2be13b7
    0x2be13a8: mov    rsi,rbx
    0x2be13ab: mov    rdx,rax
    0x2be13ae: call   1e723a0 <GameCore::Rules::Combat::Instance::AreRivalUnits(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x2be13b3: test   al,al
    0x2be13b5: jne    2be13e7
    0x2be13b7: add    rbp,0x8
    0x2be13bb: cmp    r15,rbp
    0x2be13be: jne    2be1390
    0x2be13c0: add    r12,0x8
    0x2be13c4: cmp    r12,QWORD PTR [rsp]
    0x2be13c8: jne    2be136a
    0x2be13ca: xor    ebx,ebx
    0x2be13cc: lea    rdi,[rsp+0x10]
    0x2be13d1: call   1f91270 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance const*, 8u, 1u, 51u> >::~Vector()@plt>
    0x2be13d6: mov    eax,ebx
    0x2be13d8: add    rsp,0x78
    0x2be13dc: pop    rbx
    0x2be13dd: pop    r12
    0x2be13df: pop    r13
    0x2be13e1: pop    r14
    0x2be13e3: pop    r15
    0x2be13e5: pop    rbp
    0x2be13e6: ret
    0x2be13e7: mov    bl,0x1
    0x2be13e9: jmp    2be13cc
    0x2be13eb: jmp    2be13ef
    0x2be13ed: jmp    2be13ef
    0x2be13ef: mov    rbx,rax
    0x2be13f2: lea    rdi,[rsp+0x10]
    0x2be13f7: call   1f91270 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance const*, 8u, 1u, 51u> >::~Vector()@plt>
    0x2be13fc: mov    rdi,rbx
    0x2be13ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2be1310";
}
// XP2 pending 0x2be15f0
bool GameCore::Rules::Combat::Instance::HasRivalUnit(const GameCore::Map::ComponentIDFixedVector & kList1, const GameCore::Map::ComponentIDFixedVector & kList2) {
    /* XP2 assembly
    0x2be15f0: push   rbp
    0x2be15f1: push   r15
    0x2be15f3: push   r14
    0x2be15f5: push   r13
    0x2be15f7: push   r12
    0x2be15f9: push   rbx
    0x2be15fa: sub    rsp,0x18
    0x2be15fe: mov    QWORD PTR [rsp],rdx
    0x2be1602: mov    rbx,rsi
    0x2be1605: mov    rdi,rbx
    0x2be1608: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2be160d: mov    r13,rax
    0x2be1610: mov    rdi,rbx
    0x2be1613: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2be1618: mov    r15,rax
    0x2be161b: cmp    r13,r15
    0x2be161e: je     2be16a9
    0x2be1624: lea    rbx,[rsp+0x8]
    0x2be1629: nop    DWORD PTR [rax+0x0]
    0x2be1630: lea    rbp,[rsp+0x10]
    0x2be1635: mov    rdi,rbp
    0x2be1638: mov    rsi,r13
    0x2be163b: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2be1640: mov    rdi,rbp
    0x2be1643: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2be1648: mov    rbp,rax
    0x2be164b: test   rbp,rbp
    0x2be164e: je     2be16a0
    0x2be1650: mov    r14,QWORD PTR [rsp]
    0x2be1654: mov    rdi,r14
    0x2be1657: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2be165c: mov    r12,rax
    0x2be165f: mov    rdi,r14
    0x2be1662: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2be1667: mov    r14,rax
    0x2be166a: cmp    r12,r14
    0x2be166d: je     2be16a0
    0x2be166f: nop
    0x2be1670: mov    rdi,rbx
    0x2be1673: mov    rsi,r12
    0x2be1676: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2be167b: mov    rdi,rbx
    0x2be167e: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2be1683: test   rax,rax
    0x2be1686: je     2be1697
    0x2be1688: mov    rsi,rbp
    0x2be168b: mov    rdx,rax
    0x2be168e: call   1e723a0 <GameCore::Rules::Combat::Instance::AreRivalUnits(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x2be1693: test   al,al
    0x2be1695: jne    2be16ad
    0x2be1697: add    r12,0x8
    0x2be169b: cmp    r14,r12
    0x2be169e: jne    2be1670
    0x2be16a0: add    r13,0x8
    0x2be16a4: cmp    r13,r15
    0x2be16a7: jne    2be1630
    0x2be16a9: xor    eax,eax
    0x2be16ab: jmp    2be16af
    0x2be16ad: mov    al,0x1
    0x2be16af: add    rsp,0x18
    0x2be16b3: pop    rbx
    0x2be16b4: pop    r12
    0x2be16b6: pop    r13
    0x2be16b8: pop    r14
    0x2be16ba: pop    r15
    0x2be16bc: pop    rbp
    0x2be16bd: ret
    */
    throw "TODO: reconstruct 0x2be15f0";
}
// XP2 pending 0x2be0e50
bool GameCore::Rules::Combat::Instance::CanWMDStrikePlayer(GameCore::PlayerTypes eAttackingPlayer, GameCore::PlayerTypes eDefendingPlayer) {
    /* XP2 assembly
    0x2be0e50: jmp    1f2a7f0 <GameCore::Rules::Combat::Instance::CanAttackPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::CombatTypes)@plt>
    */
    throw "TODO: reconstruct 0x2be0e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Combat::Shared::Instance
// XP2 pending 0x26ac700
GameCore::Rules::Combat::Shared::Instance::Instance() {
    /* XP2 assembly
    0x26ac700: ret
    */
    throw "TODO: reconstruct 0x26ac700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::HealthModifiers
// XP2 pending 0x2c2ca00
AutoVariableString c6::combat::HealingModifiers::toString() const {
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
    throw "TODO: reconstruct 0x2c2ca00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::HealthReligionModifiers
// XP2 pending 0x2c2ca60
AutoVariableString c6::combat::HealthReligionModifiers::toString() const {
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
    throw "TODO: reconstruct 0x2c2ca60";
}
#endif // XP2 scaffold
