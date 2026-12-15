#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "Simulation/Modifiers/EffectFactory.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameEffects/Effects/Combat.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Combat/Ranged.hpp"

#include <cmath>
#include <stdexcept>

namespace Simulation::Combat {

ProposalEffect::ProposalEffect(const ProposalBindings& bindings, const Modifiers::Object& owner) : data_(bindings) {
    context = owner;
}

namespace {
using Modifiers::Id;
using Modifiers::Object;

Id add(Id a, Id b) { return Id(std::uint32_t(a) + std::uint32_t(b)); }
Id negate(Id value) { return Id(0u - std::uint32_t(value)); }

const PlayerBuildingProduction& production(const GameCore::City::Instance& city, const CityTransfer::World& world) {
    const auto* buildings = world.city_rules.at(city.GetOwner()).buildings;
    if (!buildings) throw std::invalid_argument("missing owner building replacements");
    return *buildings;
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234de30
bool AdjustNumUnitsSupported::Initialize(Simulation::Modifiers::Id building_type, Simulation::Modifiers::Id amount_q8) {
    amount = amount_q8 >> 8;
    building = building_type;
    return true;
}

// Linux XP2 RVA 0x234df00
bool AdjustNumUnitsSupported::Apply(GameCore::City::Instance& city, const Simulation::CityTransfer::World& world) {
    building = Simulation::Combat::production(city, world).GetBuildBuilding(building);
    if (building != -1) city.buildings.ChangeNumUnitsSupported(building, amount);
    return true;
}

// Linux XP2 RVA 0x234df60
bool AdjustNumUnitsSupported::Remove(GameCore::City::Instance& city, const Simulation::CityTransfer::World& world) {
    building = Simulation::Combat::production(city, world).GetBuildBuilding(building);
    if (building != -1) city.buildings.ChangeNumUnitsSupported(building, Simulation::Combat::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23554f0
bool AdjustUnitAttackRange::Initialize(Simulation::Modifiers::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2355570
bool AdjustUnitAttackRange::Apply(GameCore::Unit::Instance& unit) const {
    unit.ChangeAttackRange(amount);
    return true;
}

// Linux XP2 RVA 0x2355590
bool AdjustUnitAttackRange::Remove(GameCore::Unit::Instance& unit) const {
    unit.ChangeAttackRange(Simulation::Combat::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d78b0
bool AdjustUnitBypassWallsPromotionClass::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_PromotionClass = GameCore::UnitPromotionClassTypes(
        args.GetDefinitionIndex("PromotionClass", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d7920
bool AdjustUnitBypassWallsPromotionClass::Apply(UnitReference unit) {
    unit->AddBypassWallsPromotionClass(m_PromotionClass);
    return true;
}

// Linux XP2 RVA 0x23d7940
bool AdjustUnitBypassWallsPromotionClass::Remove(UnitReference unit) {
    unit->RemoveBypassWallsPromotionClass(m_PromotionClass);
    return true;
}

// Linux XP2 RVA 0x23d7b10
bool AdjustUnitEnableWallAttackPromotionClass::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_PromotionClass = GameCore::UnitPromotionClassTypes(
        args.GetDefinitionIndex("PromotionClass", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d7b80
bool AdjustUnitEnableWallAttackPromotionClass::Apply(UnitReference unit) {
    unit->AddEnableWallAttackPromotionClass(m_PromotionClass);
    return true;
}

// Linux XP2 RVA 0x23d7ba0
bool AdjustUnitEnableWallAttackPromotionClass::Remove(UnitReference unit) {
    unit->RemoveEnableWallAttackPromotionClass(m_PromotionClass);
    return true;
}

// Linux XP2 RVA 0x23d7cc0
bool AdjustUnitEnableWallAttackWholeGamePromotionClass::Initialize(Simulation::Modifiers::Id promotion_class) {
    index = promotion_class;
    return true;
}

// Linux XP2 RVA 0x23d7d30
bool AdjustUnitEnableWallAttackWholeGamePromotionClass::Apply(Simulation::Initialization::GrantPlayer& player) const {
    player.ChangeEnableWallAttackWholeGamePromotionClass(index, 1);
    return true;
}

// Linux XP2 RVA 0x23d7d50
bool AdjustUnitEnableWallAttackWholeGamePromotionClass::Remove(Simulation::Initialization::GrantPlayer& player) const {
    player.ChangeEnableWallAttackWholeGamePromotionClass(index, -1);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::Combat {

namespace {
GameEffects::ProposedCombat* proposal(const GameEffects::ModifierObjectReference& subject) {
    auto* object = subject ? subject->QueryInterface<GameEffects::IProposedCombatInterface>() : nullptr;
    return object ? object->EditCombat() : nullptr;
}

Id property(const PlotYield::PropertyMap& map, std::uint32_t key) {
    const auto row = map.find(key);
    return row == map.end() ? 0 : row->second.AsInt();
}

Id stacked(const GameEffects::ModifierObjectReference& subject, const std::string& name, Id amount, Id percent, bool removing = false) {
    if (percent == 100) return amount;
    Id count = GameEffects::ModifierSystem::GetModifierAffectedByCount(
        name, std::dynamic_pointer_cast<GameEffects::Objects::ModifierObject>(subject));
    if (count <= Id(removing)) return amount;
    if (removing) --count;
    const float base = float(percent) * 0.01f * float(amount);
    const float power = std::pow(base, float(count));
    // cvttss2si returns integer indefinite on an invalid conversion.
    return add(amount, power >= -0x1p31f && power < 0x1p31f ? Id(power) : INT32_MIN);
}

const GameCore::Player::Instance* player_of(const GameEffects::ModifierObjectReference& owner) {
    const auto* view = owner ? owner->QueryInterface<GameEffects::IPlayerInterface>() : nullptr;
    return view ? view->GetPlayer() : nullptr;
}

template<class... Effects>
std::optional<Modifiers::EffectFactory> proposal_factory(GameEffects::Instance& game, std::uint32_t type,
                                                         std::string_view name) {
    std::shared_ptr<GameEffects::IModifierEffectFactory> factory;
    const auto select = [&]<class T>() {
        if (name != T::GetTypeName()) return false;
        factory = std::make_shared<GameEffects::Factories::EffectFactory<T>>();
        return true;
    };
    if (!(select.template operator()<Effects>() || ...)) return {};
    auto binding = Modifiers::BindEffectFactory(game, factory);
    binding.type = type;
    return binding;
}
} // namespace

std::optional<Modifiers::EffectFactory> ProposalBindings::Factory(std::uint32_t type, std::string_view name) const {
    using namespace GameEffects::Effects;
    if (name == GrantStrengthPerAdjacentUnitType::GetTypeName()) return AdjacentUnitFactory(type);
    if (name == AdjustUnitStrengthFromCulturalIdentity::GetTypeName()) {
        return Modifiers::EffectFactory{type,
            [this](const Modifiers::Definition& def, const Object& owner) -> std::optional<Modifiers::Effect> {
                auto effect = std::make_shared<AdjustUnitStrengthFromCulturalIdentity>(*this, owner);
                if (!effect->Initialize(def)) return {};
                return Modifiers::BindEffect(effect);
            },
            [this](const Modifiers::Definition& def) {
                return AdjustUnitStrengthFromCulturalIdentity(*this).Initialize(def) ? 0 : 2;
            }};
    }
    if (!effects) return {};
    return proposal_factory<AdjustPlayerStrengthModifier, AdjustAlliancePlayerStrengthModifier,
        AdjustAttackerStrengthModifier, AdjustDefenderStrengthModifier, AdjustUnitCombatUnitCapture,
        AdjustUnitPostCombatYield>(*effects, type, name);
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2350280
const char* AdjustPlayerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23502a0
bool AdjustPlayerStrengthModifier::Initialize(const EffectParameters& params) {
    m_pGameEffects = &params.GameEffects;
    m_Owner = params.Owner;
    ArgumentProcessor args(params);
    m_ModifierId = params.Definition->GetId();
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    m_StackPercent = args.GetNumericValue("StackPercent", 100 * 256) >> 8;
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    m_Scalar = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Scalar", 256));
    m_Max = args.GetNumericValue("Max", -256) >> 8;
    m_bInversePlayerScaling = args.GetBooleanValue("InversePlayerScaling", false);
    if (m_Max == -1) m_Max = INT32_MAX;
    m_AmountApplied = 0;
    m_AdvanceStartMultiplier = args.GetNumericValue("AdvancedStartMultiplier", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23505b0
void AdjustPlayerStrengthModifier::AttachModifier(int) {}

// Linux XP2 RVA 0x23505c0
void AdjustPlayerStrengthModifier::DetachModifier(int) {}

// Linux XP2 RVA 0x23505d0
void AdjustPlayerStrengthModifier::BeforeUpdate(int) {}

// Linux XP2 RVA 0x23505e0
void AdjustPlayerStrengthModifier::AfterUpdate(int) {}

// Linux XP2 RVA 0x23505f0
bool AdjustPlayerStrengthModifier::Apply(const ModifierObjectReference& subject, int) {
    m_AmountApplied = 0;
    const auto* player = Simulation::Combat::player_of(m_Owner);
    auto* combat = Simulation::Combat::proposal(subject);
    if (!player || !combat) return true;
    const auto* world = dynamic_cast<const Simulation::Modifiers::Events::GameContext*>(m_Owner.get());
    const auto* game = world ? world->GetInitializer() : nullptr;

    const auto adjust = [&](int amount) {
        combat->AdjustPlayerStrengthModifier(player->GetID(), amount);
        m_AmountApplied = Simulation::Combat::add(m_AmountApplied, amount);
    };
    adjust(Simulation::Combat::stacked(subject, m_ModifierId, m_Amount, m_StackPercent));
    int turn_bonus = 0;
    if (game && game->GetGameEndTurn()) {
        const int product = int(std::int64_t(m_AdvanceStartMultiplier) * game->GetGameStartTurn());
        const int end = game->GetGameEndTurn();
        if (!end || (product == INT32_MIN && end == -1)) throw std::domain_error("invalid turn ratio");
        turn_bonus = product / end;
    }
    adjust(turn_bonus);
    if (m_Key == UINT32_MAX) return true;

    int value = 0;
    const auto* view = m_Owner->QueryInterface<IUnitInterface>();
    const auto* unit = view ? view->GetUnit() : nullptr;
    if (unit) value = Simulation::Combat::property(unit->GetDynamicProperties(), m_Key);
    if (!value) value = Simulation::Combat::property(player->GetDynamicProperties(), m_Key);
    if (!value && game && m_Owner->QueryInterface<IGameInterface>())
        value = Simulation::Combat::property(game->GetDynamicProperties(), m_Key);
    if (!value) return true;

    // Keep the intermediate Q8 percentage, including the division remainder loss.
    int percent_q8 = int(std::int64_t(m_Scalar.raw) * 100);
    if (m_bInversePlayerScaling) {
        const int majors = game ? int(game->GetPlayerManager().GetWasEverAliveMajorsCount()) : 0;
        if (!majors) throw std::domain_error("inverse scaling requires a major player");
        percent_q8 /= majors;
    }
    const int value_q8 = int(std::uint32_t(value) << 8);
    const int scaled_q8 = int(std::int64_t(value_q8) * percent_q8 / (100 * 256));
    adjust(std::min(m_Max, scaled_q8 >> 8));
    return true;
}

// Linux XP2 RVA 0x23508d0
bool AdjustPlayerStrengthModifier::Remove(const ModifierObjectReference& subject, int) {
    const auto* player = Simulation::Combat::player_of(m_Owner);
    auto* combat = Simulation::Combat::proposal(subject);
    if (player && combat) combat->AdjustPlayerStrengthModifier(player->GetID(), Simulation::Combat::negate(m_AmountApplied));
    return true;
}

// Linux XP2 RVA 0x2432390
bool AdjustPlayerStrengthModifier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23a1a40
const char* AdjustAlliancePlayerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_ALLIANCE_PLAYER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a1a60
bool AdjustAlliancePlayerStrengthModifier::Initialize(const EffectParameters& params) {
    m_Owner = params.Owner;
    ArgumentProcessor args(params);
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a1b40
bool AdjustAlliancePlayerStrengthModifier::Apply(const ModifierObjectReference& subject, int) {
    const auto* alliance = m_Owner ? m_Owner->QueryInterface<IAllianceInterface>() : nullptr;
    auto* combat = Simulation::Combat::proposal(subject);
    if (alliance && combat) {
        const auto [first, second, type] = alliance->GetAlliance();
        combat->AdjustPlayerStrengthModifier(combat->HasPlayer(int(first)) ? int(first) : int(second), m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a1bc0
bool AdjustAlliancePlayerStrengthModifier::Remove(const ModifierObjectReference& subject, int) {
    const auto* alliance = m_Owner ? m_Owner->QueryInterface<IAllianceInterface>() : nullptr;
    auto* combat = Simulation::Combat::proposal(subject);
    if (alliance && combat) {
        const auto [first, second, type] = alliance->GetAlliance();
        combat->AdjustPlayerStrengthModifier(combat->HasPlayer(int(first)) ? int(first) : int(second), Simulation::Combat::negate(m_Amount));
    }
    return true;
}

// Linux XP2 RVA 0x23a1c40
const char* AdjustAttackerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_ATTACKER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a1c60
bool AdjustAttackerStrengthModifier::Initialize(const EffectParameters& params) {
    m_pGameEffects = &params.GameEffects;
    ArgumentProcessor args(params);
    m_ModifierId = params.Definition->GetId();
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    m_StackPercent = args.GetNumericValue("StackPercent", 100 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a1d60
bool AdjustAttackerStrengthModifier::Apply(const ModifierObjectReference& subject, int) {
    auto* combat = Simulation::Combat::proposal(subject);
    if (!combat) return true;
    auto player = combat->attacking_district_owner;
    if (!player && combat->attacker) player = combat->attacker->owner;
    if (!player) return false;
    combat->AdjustPlayerStrengthModifier(*player, Simulation::Combat::stacked(subject, m_ModifierId, m_Amount, m_StackPercent));
    return true;
}

// Linux XP2 RVA 0x23a1e20
bool AdjustAttackerStrengthModifier::Remove(const ModifierObjectReference& subject, int) {
    auto* combat = Simulation::Combat::proposal(subject);
    if (!combat) return true;
    auto player = combat->attacking_district_owner;
    if (!player && combat->attacker) player = combat->attacker->owner;
    if (!player) return false;
    combat->AdjustPlayerStrengthModifier(*player, Simulation::Combat::negate(Simulation::Combat::stacked(subject, m_ModifierId, m_Amount, m_StackPercent, true)));
    return true;
}

// Linux XP2 RVA 0x23a4340
const char* AdjustDefenderStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_DEFENDER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a4360
bool AdjustDefenderStrengthModifier::Initialize(const EffectParameters& params) {
    m_pGameEffects = &params.GameEffects;
    ArgumentProcessor args(params);
    m_ModifierId = params.Definition->GetId();
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    m_StackPercent = args.GetNumericValue("StackPercent", 100 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a4460
bool AdjustDefenderStrengthModifier::Apply(const ModifierObjectReference& subject, int) {
    auto* combat = Simulation::Combat::proposal(subject);
    if (!combat) return true;
    auto player = combat->defending_district_owner;
    if (!player && combat->defender) player = combat->defender->owner;
    if (!player) return false;
    combat->AdjustPlayerStrengthModifier(*player, Simulation::Combat::stacked(subject, m_ModifierId, m_Amount, m_StackPercent));
    return true;
}

// Linux XP2 RVA 0x23a4520
bool AdjustDefenderStrengthModifier::Remove(const ModifierObjectReference& subject, int) {
    auto* combat = Simulation::Combat::proposal(subject);
    if (!combat) return true;
    auto player = combat->defending_district_owner;
    if (!player && combat->defender) player = combat->defender->owner;
    if (!player) return false;
    combat->AdjustPlayerStrengthModifier(*player, Simulation::Combat::negate(Simulation::Combat::stacked(subject, m_ModifierId, m_Amount, m_StackPercent, true)));
    return true;
}

// Linux XP2 RVA 0x23a9010
const char* AdjustUnitCombatUnitCapture::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_COMBAT_UNIT_CAPTURE";
}

// Linux XP2 RVA 0x23a9030
bool AdjustUnitCombatUnitCapture::Initialize(const EffectParameters& params) {
    m_pGameEffects = &params.GameEffects;
    m_Owner = params.Owner;
    ArgumentProcessor args(params);
    m_ModifierId = params.Definition->GetId();
    m_bCanCapture = args.GetBooleanValue("CanCapture", false);
    m_eCapturedUnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23a9140
bool AdjustUnitCombatUnitCapture::Apply(const ModifierObjectReference& subject, int) {
    const auto* player = Simulation::Combat::player_of(m_Owner);
    if (auto* combat = Simulation::Combat::proposal(subject)) {
        if (!player) throw std::invalid_argument("unit capture requires a player owner");
        combat->SetCaptureCombatUnits(m_bCanCapture);
        combat->SetCaptureUnitType(int(m_eCapturedUnitType));
    }
    return true;
}

// Linux XP2 RVA 0x23a91a0
bool AdjustUnitCombatUnitCapture::Remove(const ModifierObjectReference& subject, int) {
    if (m_Owner) m_Owner->QueryInterface<IPlayerInterface>();
    if (auto* combat = Simulation::Combat::proposal(subject)) {
        combat->SetCaptureCombatUnits(!m_bCanCapture);
        combat->SetCaptureUnitType(int(m_eCapturedUnitType));
    }
    return true;
}

// Linux XP2 RVA 0x23d83e0
const char* AdjustUnitPostCombatYield::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_POST_COMBAT_YIELD";
}

// Linux XP2 RVA 0x23d8400
bool AdjustUnitPostCombatYield::Initialize(const EffectParameters& params) {
    m_Owner = params.Owner;
    ArgumentProcessor args(params);
    m_eYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_iPercentDefeatedStrength = args.GetNumericValue("PercentDefeatedStrength", 0) >> 8;
    m_bOnlyWhenDefeatedEarlierEraUnit = args.GetBooleanValue("OnlyWhenDefeatedEarlierEraUnit", false);
    m_bReligiousCombat = args.GetBooleanValue("ReligiousCombat", false);
    return true;
}

// Linux XP2 RVA 0x23d8560
bool AdjustUnitPostCombatYield::Apply(const ModifierObjectReference& subject, int) {
    const auto* player = Simulation::Combat::player_of(m_Owner);
    auto* combat = Simulation::Combat::proposal(subject);
    if (player && combat)
        combat->AddPostCombatYield(player->GetID(), int(m_eYield), m_iPercentDefeatedStrength, m_bOnlyWhenDefeatedEarlierEraUnit, m_bReligiousCombat);
    return false;
}

// Linux XP2 RVA 0x23d85e0
void AdjustUnitPostCombatYield::AttachModifier(int) {}

// Linux XP2 RVA 0x23d85f0
void AdjustUnitPostCombatYield::DetachModifier(int) {}

// Linux XP2 RVA 0x23d8600
bool AdjustUnitPostCombatYield::Remove(const ModifierObjectReference&, int) { return false; }

// Linux XP2 RVA 0x23d8610
void AdjustUnitPostCombatYield::BeforeUpdate(int) {}

// Linux XP2 RVA 0x23d8620
void AdjustUnitPostCombatYield::AfterUpdate(int) {}

// Linux XP2 RVA 0x2438650
bool AdjustUnitPostCombatYield::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23a1a50
void AdjustAlliancePlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2574c30
AdjustAlliancePlayerStrengthModifier::AdjustAlliancePlayerStrengthModifier() = default;

// Linux XP2 RVA 0x23a1c50
void AdjustAttackerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25751a0
AdjustAttackerStrengthModifier::AdjustAttackerStrengthModifier() = default;

// Linux XP2 RVA 0x23a4350
void AdjustDefenderStrengthModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25803a0
AdjustDefenderStrengthModifier::AdjustDefenderStrengthModifier() = default;

// Linux XP2 RVA 0x234de10
const char* AdjustNumUnitsSupported::GetTypeName() { return "EFFECT_ADJUST_NUM_UNITS_SUPPORTED"; }

// Linux XP2 RVA 0x234de20
void AdjustNumUnitsSupported::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2492140
void AdjustNumUnitsSupported::Construct() {
    /* XP2 assembly
    0x2492140: push   rbx
    0x2492141: mov    rbx,rdi
    0x2492144: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2492149: mov    rax,QWORD PTR [rip+0x168e420]        # 3b20570 <vtable for GameEffects::Effects::AdjustNumUnitsSupported+0xe1ff8>
    0x2492150: add    rax,0x10
    0x2492154: mov    QWORD PTR [rbx],rax
    0x2492157: pop    rbx
    0x2492158: ret
    */
    ::xp2::unimplemented(0x2492140);
}

// Linux XP2 RVA 0x2350290
void AdjustPlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2350940
void AdjustPlayerStrengthModifier::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2350940: push   rbx
    0x2350941: mov    rbx,rsi
    0x2350944: mov    esi,DWORD PTR [rdi+0x54]
    0x2350947: mov    rdi,rbx
    0x235094a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x235094f: mov    rdi,rbx
    0x2350952: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2350957: lea    rdx,[rip+0xbb94d4]        # 2f09e32 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x122>
    0x235095e: mov    rdi,rbx
    0x2350961: mov    esi,eax
    0x2350963: pop    rbx
    0x2350964: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    */
    ::xp2::unimplemented(0x2350940);
}

// Linux XP2 RVA 0x2350970
bool AdjustPlayerStrengthModifier::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x2350980
bool AdjustPlayerStrengthModifier::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// Linux XP2 RVA 0x249cfe0
AdjustPlayerStrengthModifier::AdjustPlayerStrengthModifier() = default;

// Linux XP2 RVA 0x23554d0
const char* AdjustUnitAttackRange::GetTypeName() { return "EFFECT_ADJUST_UNIT_ATTACK_RANGE"; }

// Linux XP2 RVA 0x23554e0
void AdjustUnitAttackRange::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b1140
void AdjustUnitAttackRange::Construct() {
    /* XP2 assembly
    0x24b1140: push   rbx
    0x24b1141: mov    rbx,rdi
    0x24b1144: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b1149: mov    rax,QWORD PTR [rip+0x1659e78]        # 3b0afc8 <vtable for GameEffects::Effects::AdjustUnitAttackRange+0xc9250>
    0x24b1150: add    rax,0x10
    0x24b1154: mov    QWORD PTR [rbx],rax
    0x24b1157: pop    rbx
    0x24b1158: ret
    */
    ::xp2::unimplemented(0x24b1140);
}

// Linux XP2 RVA 0x23d7890
const char* AdjustUnitBypassWallsPromotionClass::GetTypeName() { return "EFFECT_ADJUST_UNIT_BYPASS_WALLS_PROMOTION_CLASS"; }

// Linux XP2 RVA 0x23d78a0
void AdjustUnitBypassWallsPromotionClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a9020
void AdjustUnitCombatUnitCapture::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2593db0
AdjustUnitCombatUnitCapture::AdjustUnitCombatUnitCapture() = default;

// Linux XP2 RVA 0x23d7af0
const char* AdjustUnitEnableWallAttackPromotionClass::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_PROMOTION_CLASS"; }

// Linux XP2 RVA 0x23d7b00
void AdjustUnitEnableWallAttackPromotionClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d7ca0
const char* AdjustUnitEnableWallAttackWholeGamePromotionClass::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME_PROMOTION_CLASS"; }

// Linux XP2 RVA 0x23d7cb0
void AdjustUnitEnableWallAttackWholeGamePromotionClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2612320
void AdjustUnitEnableWallAttackWholeGamePromotionClass::Construct() {
    /* XP2 assembly
    0x2612320: push   rbx
    0x2612321: mov    rbx,rdi
    0x2612324: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2612329: mov    rax,QWORD PTR [rip+0x15077e0]        # 3b19b10 <vtable for GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass+0xbc6c8>
    0x2612330: add    rax,0x10
    0x2612334: mov    QWORD PTR [rbx],rax
    0x2612337: pop    rbx
    0x2612338: ret
    */
    ::xp2::unimplemented(0x2612320);
}

// Linux XP2 RVA 0x23d83f0
void AdjustUnitPostCombatYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23d8630
void AdjustUnitPostCombatYield::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23d8630: ret
    */
    ::xp2::unimplemented(0x23d8630);
}

// Linux XP2 RVA 0x23d8640
bool AdjustUnitPostCombatYield::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x23d8650
bool AdjustUnitPostCombatYield::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// Linux XP2 RVA 0x2614e40
AdjustUnitPostCombatYield::AdjustUnitPostCombatYield() = default;

} // namespace GameEffects::Effects
