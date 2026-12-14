#include "c6/modifiers/attachment_effects.hpp"

#include "c6/city_transfer/city_transfer.hpp"
#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/modifiers/events/objects/alliance.hpp"
#include "c6/modifiers/events/objects/trade_route.hpp"
#include "c6/governors/governor_effects.hpp"
#include "c6/initialization/starting_grants.hpp"
#include "c6/quests/upkeep.hpp"

#include <stdexcept>

namespace c6::modifiers {
namespace {

Object PlayerObject(const AttachmentBindings& data, Id id) {
    const auto& game = data.grants.game;
    if (id < 0 || id > game.scratch_id) return {};
    const auto* player = game.GetPlayer(id);
    return player ? data.player_object(*player) : Object{};
}

template<class Action>
bool ForMinorBonus(const AttachmentBindings& data, Id bonus, Action action) {
    const auto& game = data.grants.game;
    bool ok = true;
    for (Id id : game.GetWasEverAliveMinors()) {
        const auto* player = game.GetPlayer(id);
        if (!player || player->GetMinorCivBonus(game.config, data.bonuses) != bonus) continue;
        auto object = data.player_object(*player);
        if (!object || !action(object)) ok = false;
    }
    return ok;
}

template<class Match>
bool ClearFirst(ModifierSystem& system, const Object& owner, Match matches) {
    const auto owned = system.GetModifiersOwnedBy(owner);
    const auto it = std::find_if(owned.begin(), owned.end(), matches);
    if (it == owned.end()) return false;
    system.ClearModifier(*it);
    return true;
}

bool Matches(const initialization::StartingUnit& unit, const AttachmentBindings& data,
             const ModifierSystem* system, std::uint32_t expected) {
    const auto* def = unit.GetDefinition(data.grants);
    if (!def || !system) return false;
    const auto hash = def->promotion_class.empty() ? UINT32_MAX :
        initialization::MakeHash(def->promotion_class.c_str());
    return hash == expected;
}

city_transfer::Roster& roster(const AttachmentBindings& data, const UnitEffect::Unit& unit) {
    auto* owner = data.grants.game.players.at(unit.GetOwner()).roster;
    if (!owner || &owner->grants.units.at(unit.GetID()) != &unit)
        throw std::logic_error("unit effect requires the current owner's roster");
    return *owner;
}

void change_damage(const AttachmentBindings& data, const UnitEffect::Unit& unit, Id amount) {
    auto& owner = roster(data, unit);
    auto* effects = data.health ? data.health : owner.manager.unit_end;
    if (!effects) throw std::logic_error("unit damage requires health effects");
    combat::ChangeDamage(owner.grants.units.at(unit.GetID()).health, amount, -1, *effects);
}

void set_ignore(const AttachmentBindings& data, const UnitEffect::Unit& unit, bool value) {
    auto& owner = roster(data, unit);
    auto* upkeep = owner.manager.upkeep;
    if (upkeep && upkeep->unit_activation)
        upkeep->unit_activation->units.at(unit.GetID()).SetIgnoreResourceMaintenance(value);
    owner.grants.units.at(unit.GetID()).ignore_resource_maintenance = value;
}

} // namespace

// Linux XP2 RVA 0x2327cd0
bool BaseEffect::Initialize(const Definition&) { return true; }

// Linux XP2 RVA 0x2327ce0
void BaseEffect::AttachModifier(Id) {}

// Linux XP2 RVA 0x2327cf0
void BaseEffect::DetachModifier(Id) {}

// Linux XP2 RVA 0x2327d00
void BaseEffect::BeforeUpdate(Id) {}

// Linux XP2 RVA 0x2327d10
void BaseEffect::AfterUpdate(Id) {}

// Linux XP2 RVA 0x2327d20
bool BaseEffect::Remove(const Object&) { return false; }

// Linux XP2 RVA 0x2327d30
bool BaseEffect::SupportsRemove() const { return true; }

Effect BindEffect(const std::shared_ptr<BaseEffect>& effect) {
    return {
        [effect](Id id) { effect->AttachModifier(id); },
        [effect](Id id) { effect->DetachModifier(id); },
        [effect](Id id) { effect->BeforeUpdate(id); },
        [effect](Id id) { effect->AfterUpdate(id); },
        [effect](const Object& subject, Id) { return effect->Apply(subject); },
        [effect](const Object& subject, Id) { return effect->Remove(subject); }
    };
}

std::optional<EffectFactory> AttachmentBindings::Factory(std::uint32_t type, std::string_view name) {
    std::function<std::shared_ptr<BaseEffect>()> make;
    if (name == DoNothing::GetTypeName()) make = [] { return std::make_shared<DoNothing>(); };
    else if (name == AttachModifierEffect::GetTypeName())
        make = [this] { return std::make_shared<AttachModifierEffect>(*this); };
    else if (name == AttachModifierIfPromotionClassMatches::GetTypeName())
        make = [this] { return std::make_shared<AttachModifierIfPromotionClassMatches>(*this); };
    else if (name == AttachModifierToMinorCivBonusType::GetTypeName())
        make = [this] { return std::make_shared<AttachModifierToMinorCivBonusType>(*this); };
    else if (name == AttachModifierToPlayerType::GetTypeName())
        make = [this] { return std::make_shared<AttachModifierToPlayerType>(*this); };
    else if (name == AdjustUnitDamage::GetTypeName())
        make = [this] { return std::make_shared<AdjustUnitDamage>(*this); };
    else if (name == RestoreUnitMovement::GetTypeName())
        make = [this] { return std::make_shared<RestoreUnitMovement>(*this); };
    else if (name == AdjustUnitIgnoreResourceMaintenance::GetTypeName())
        make = [this] { return std::make_shared<AdjustUnitIgnoreResourceMaintenance>(*this); };
    else return {};
    return MakeEffectFactory(type, std::move(make));
}

EffectFactory MakeEffectFactory(std::uint32_t type, std::function<std::shared_ptr<BaseEffect>()> make) {
    return EffectFactory{type,
        [make](const Definition& def, const Object& owner) -> std::optional<Effect> {
            auto effect = make();
            effect->context = owner;
            if (!effect->Initialize(def)) return {};
            return BindEffect(effect);
        },
        [make](const Definition& def) { return make()->Initialize(def) ? 0 : 2; }};
}

// Linux XP2 RVA 0x2327d70
std::string_view DoNothing::GetTypeName() { return "EFFECT_DO_NOTHING"; }

// Linux XP2 RVA 0x2327d90
bool DoNothing::Initialize(const Definition&) { return true; }

// Linux XP2 RVA 0x2327da0
bool DoNothing::Apply(const Object&) { return true; }

// Linux XP2 RVA 0x2327db0
bool DoNothing::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235eb40
bool CityEffect::Apply(const Object& object) {
    const auto* subject = dynamic_cast<const events::CityInterface*>(object.get());
    auto* city = subject ? subject->GetCity() : nullptr;
    return city && Apply(*city);
}

// Linux XP2 RVA 0x235e8b0
bool BeliefEffect::Apply(const Object& object) {
    auto* owner = dynamic_cast<events::BeliefInterface*>(object.get());
    return owner && Apply(owner->GetBelief());
}

// Linux XP2 RVA 0x235e8f0
bool BeliefEffect::Remove(const Object& object) {
    auto* owner = dynamic_cast<events::BeliefInterface*>(object.get());
    return owner && Remove(owner->GetBelief());
}

// Linux XP2 RVA 0x235e930
bool BeliefEffect::Remove(Reference) { return false; }

// Linux XP2 RVA 0x2369460
bool DistrictEffect::Apply(const Object& object) {
    auto* owner = dynamic_cast<events::DistrictInterface*>(object.get());
    auto* target = owner ? owner->EditDistrict() : nullptr;
    return target && Apply(*target);
}

// Linux XP2 RVA 0x23694a0
bool DistrictEffect::Remove(const Object& object) {
    auto* owner = dynamic_cast<events::DistrictInterface*>(object.get());
    auto* target = owner ? owner->EditDistrict() : nullptr;
    return target && Remove(*target);
}

// Linux XP2 RVA 0x23694e0
bool DistrictEffect::Remove(DistrictWork&) { return false; }

// Linux XP2 RVA 0x23adf10
bool GovernorEffect::Apply(const Object& object) {
    auto* owner = dynamic_cast<governors::GovernorObject*>(object.get());
    auto* target = owner ? owner->EditGovernor() : nullptr;
    return target && Apply(*target);
}

// Linux XP2 RVA 0x23adf50
bool GovernorEffect::Remove(const Object& object) {
    auto* owner = dynamic_cast<governors::GovernorObject*>(object.get());
    auto* target = owner ? owner->EditGovernor() : nullptr;
    return target && Remove(*target);
}

// Linux XP2 RVA 0x23af6c0
bool TradeRouteEffect::Apply(const Object& object) {
    auto* owner = dynamic_cast<events::TradeRouteInterface*>(object.get());
    auto* target = owner ? owner->EditRoute() : nullptr;
    return target && Apply(*target);
}

// Linux XP2 RVA 0x23af700
bool TradeRouteEffect::Remove(const Object& object) {
    auto* owner = dynamic_cast<events::TradeRouteInterface*>(object.get());
    auto* target = owner ? owner->EditRoute() : nullptr;
    return target && Remove(*target);
}

// Linux XP2 RVA 0x23a9f50
bool AllianceEffect::Apply(const Object& object) {
    auto* owner = dynamic_cast<events::AllianceInterface*>(object.get());
    if (!owner) return false;
    const auto pair = owner->GetAlliance();
    auto* first = game.EditValidPlayer(pair.first);
    auto* second = game.EditValidPlayer(pair.second);
    return first && second && Apply(*first, *second);
}

// Linux XP2 RVA 0x23a9fd0
bool AllianceEffect::Remove(const Object& object) {
    auto* owner = dynamic_cast<events::AllianceInterface*>(object.get());
    if (!owner) return false;
    const auto pair = owner->GetAlliance();
    auto* first = game.EditValidPlayer(pair.first);
    auto* second = game.EditValidPlayer(pair.second);
    return first && second && Remove(*first, *second);
}

// Linux XP2 RVA 0x235eb80
bool CityEffect::Remove(const Object& object) {
    const auto* subject = dynamic_cast<const events::CityInterface*>(object.get());
    auto* city = subject ? subject->GetCity() : nullptr;
    return city && Remove(*city);
}

// Linux XP2 RVA 0x235ebc0
bool CityEffect::Remove(found_city::Record&) { return false; }

// Linux XP2 RVA 0x2371be0
bool UnitEffect::Apply(const Object& object) {
    auto* interface = object ? dynamic_cast<events::UnitInterface*>(object.get()) : nullptr;
    const auto* unit = interface ? interface->EditUnit() : nullptr;
    return unit && Apply(*unit);
}

// Linux XP2 RVA 0x2371c20
bool UnitEffect::Remove(const Object& object) {
    auto* interface = object ? dynamic_cast<events::UnitInterface*>(object.get()) : nullptr;
    const auto* unit = interface ? interface->EditUnit() : nullptr;
    return unit && Remove(*unit);
}

// Linux XP2 RVA 0x2371c60
bool UnitEffect::Remove(const Unit&) { return false; }

// Linux XP2 RVA 0x235e370
std::string_view AttachModifierEffect::GetTypeName() { return "EFFECT_ATTACH_MODIFIER"; }

// Linux XP2 RVA 0x235e3d0
bool AttachModifierEffect::Initialize(const Definition& def) {
    system_ = data_.system;
    id_ = ArgumentProcessor(def, context).GetStringValue("ModifierId", "");
    arguments_ = def->GetArguments();
    std::erase_if(arguments_,
        // Linux XP2 RVA 0x23fcba0
        [](const ArgumentDefinition& arg) { return arg.name == "ModifierId"; });
    return system_ && !id_.empty();
}

// Linux XP2 RVA 0x235e5b0
bool AttachModifierEffect::Apply(const Object& object) {
    return system_ && system_->AttachModifier(object, id_, arguments_, true).code == 0;
}

// Linux XP2 RVA 0x235e650
bool AttachModifierEffect::Remove(const Object& object) {
    return system_ && ClearFirst(*system_, object,
        // Linux XP2 RVA 0x23fcc00
        [this](const Modifier& m) { return m->GetDefinition()->GetId() == id_; });
}

// Linux XP2 RVA 0x235e710
bool AttachModifierEffect::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d8c00
std::string_view AttachModifierIfPromotionClassMatches::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_IF_PROMOTION_CLASS_MATCHES";
}

// Linux XP2 RVA 0x23d8c90
bool AttachModifierIfPromotionClassMatches::Initialize(const Definition& def) {
    system_ = data_.system;
    promotion_class_ = data_.promotion_class ? data_.promotion_class(def) : UINT32_MAX;
    id_ = ArgumentProcessor(def, context).GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d8dc0
bool AttachModifierIfPromotionClassMatches::Apply(const Unit& unit) {
    if (!Matches(unit, data_, system_, promotion_class_)) return false;
    return system_->AttachModifier(data_.unit_object(unit), id_, true).code == 0;
}

// Linux XP2 RVA 0x23d8e90
bool AttachModifierIfPromotionClassMatches::Remove(const Unit& unit) {
    if (!Matches(unit, data_, system_, promotion_class_)) return false;
    return ClearFirst(*system_, data_.unit_object(unit),
        // Linux XP2 RVA 0x2419c10
        [this](const Modifier& m) { return m->GetDefinition()->GetId() == id_; });
}

// Linux XP2 RVA 0x23d8fd0
std::string_view AttachModifierToMinorCivBonusType::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_TO_MINORCIVBONUSTYPE";
}

// Linux XP2 RVA 0x23d9060
bool AttachModifierToMinorCivBonusType::Initialize(const Definition& def) {
    system_ = data_.system;
    ArgumentProcessor args(def, context);
    const auto it = data_.bonuses.indices.find(args.GetStringValue("MinorCivBonusType", ""));
    bonus_ = it == data_.bonuses.indices.end() ? -1 : it->second;
    id_ = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d9190
bool AttachModifierToMinorCivBonusType::Apply(const Object&) {
    return system_ && ForMinorBonus(data_, bonus_, [&](const Object& object) {
        return system_->AttachModifier(object, id_, true).code == 0;
    });
}

// Linux XP2 RVA 0x23d92a0
bool AttachModifierToMinorCivBonusType::Remove(const Object&) {
    return system_ && ForMinorBonus(data_, bonus_, [&](const Object& object) {
        return ClearFirst(*system_, object,
            // Linux XP2 RVA 0x2419cd0
            [this](const Modifier& m) { return m->GetDefinition()->GetId() == id_; });
    });
}

// Linux XP2 RVA 0x23d9440
std::string_view AttachModifierToPlayerType::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_TO_PLAYERTYPE";
}

// Linux XP2 RVA 0x23d94d0
bool AttachModifierToPlayerType::Initialize(const Definition& def) {
    system_ = data_.system;
    ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    player_ = args.GetNumericValue("PlayerType", -256) >> 8;
    id_ = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d9620
bool AttachModifierToPlayerType::Apply(const Object&) {
    if (!system_) return false;
    const auto object = PlayerObject(data_, player_);
    return object && system_->AttachModifier(object, id_, true).code == 0;
}

// Linux XP2 RVA 0x23d96d0
bool AttachModifierToPlayerType::Remove(const Object&) {
    if (!system_) return false;
    const auto object = PlayerObject(data_, player_);
    return object && ClearFirst(*system_, object,
        // Linux XP2 RVA 0x2419d90
        [this](const Modifier& m) { return m->GetDefinition()->GetId() == id_; });
}

// Linux XP2 RVA 0x24b4c70
AdjustUnitDamage::AdjustUnitDamage(AttachmentBindings& data) : UnitEffect(data) {}

// Linux XP2 RVA 0x23569a0
std::string_view AdjustUnitDamage::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_DAMAGE";
}

// Linux XP2 RVA 0x23569c0
bool AdjustUnitDamage::Initialize(const Definition& def) {
    ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2356a40
bool AdjustUnitDamage::Apply(const Unit& unit) {
    change_damage(data_, unit, amount_);
    return true;
}

// Linux XP2 RVA 0x2356a70
bool AdjustUnitDamage::Remove(const Unit& unit) {
    change_damage(data_, unit, -amount_);
    return true;
}

// Linux XP2 RVA 0x24fa170
RestoreUnitMovement::RestoreUnitMovement(AttachmentBindings& data) : UnitEffect(data) {}

// Linux XP2 RVA 0x2371090
std::string_view RestoreUnitMovement::GetTypeName() {
    return "EFFECT_RESTORE_UNIT_MOVEMENT";
}

// Linux XP2 RVA 0x23710b0
bool RestoreUnitMovement::Initialize(const Definition& def) {
    movement_only_ = ArgumentProcessor(def, context).GetBooleanValue("MovementOnly", false);
    return true;
}

// Linux XP2 RVA 0x2371110
bool RestoreUnitMovement::Apply(const Unit& unit) {
    auto& turn = roster(data_, unit).manager;
    turn.player.RestoreUnitMovement(unit.GetID(), turn.effects);
    if (!movement_only_) turn.RestoreAttacksRemaining(unit.GetID());
    return true;
}

// Linux XP2 RVA 0x2371160
bool RestoreUnitMovement::Remove(const Unit&) {
    return false;
}

// Linux XP2 RVA 0x24be310
AdjustUnitIgnoreResourceMaintenance::AdjustUnitIgnoreResourceMaintenance(AttachmentBindings& data) : UnitEffect(data) {}

// Linux XP2 RVA 0x2358920
std::string_view AdjustUnitIgnoreResourceMaintenance::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_IGNORE_RESOURCE_MAINTENANCE";
}

// Linux XP2 RVA 0x23589a0
bool AdjustUnitIgnoreResourceMaintenance::Initialize(const Definition& def) {
    ignore_ = ArgumentProcessor(def, context).GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x2358a00
bool AdjustUnitIgnoreResourceMaintenance::Apply(const Unit& unit) {
    set_ignore(data_, unit, ignore_);
    return true;
}

// Linux XP2 RVA 0x2358a20
bool AdjustUnitIgnoreResourceMaintenance::Remove(const Unit& unit) {
    set_ignore(data_, unit, !ignore_);
    return true;
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x23569b0
void AdjustUnitDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23569b0: ret
    */
    ::xp2::unimplemented(0x23569b0);
}

// XP2 pending 0x2432d90
void AdjustUnitDamage::Destruct() {
    /* XP2 assembly
    0x2432d90: push   rbx
    0x2432d91: mov    rbx,rdi
    0x2432d94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432d99: mov    rdi,rbx
    0x2432d9c: pop    rbx
    0x2432d9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432d90);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x2358930
void AdjustUnitIgnoreResourceMaintenance::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358930: push   rbx
    0x2358931: mov    rbx,rdi
    0x2358934: lea    rsi,[rip+0xb40710]        # 2e9904b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x391b>
    0x235893b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x2358940: mov    rdi,rbx
    0x2358943: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x2358948: lea    rsi,[rip+0xb40720]        # 2e9906f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x393f>
    0x235894f: mov    rdi,rbx
    0x2358952: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x2358957: lea    rsi,[rip+0xab24f8]        # 2e0ae56 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xb6>
    0x235895e: mov    rdi,rbx
    0x2358961: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2358966: lea    rsi,[rip+0xb40740]        # 2e990ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x397d>
    0x235896d: mov    rdi,rax
    0x2358970: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x2358975: lea    rsi,[rip+0xb3f667]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x235897c: mov    rdi,rax
    0x235897f: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2358984: lea    rsi,[rip+0xb40765]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x235898b: mov    rdi,rax
    0x235898e: pop    rbx
    0x235898f: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    ::xp2::unimplemented(0x2358930);
}

// XP2 pending 0x24331a0
void AdjustUnitIgnoreResourceMaintenance::Destruct() {
    /* XP2 assembly
    0x24331a0: push   rbx
    0x24331a1: mov    rbx,rdi
    0x24331a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24331a9: mov    rdi,rbx
    0x24331ac: pop    rbx
    0x24331ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24331a0);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x24366a0
void AllianceEffect::Destruct() {
    /* XP2 assembly
    0x24366a0: ud2
    */
    ::xp2::unimplemented(0x24366a0);
}

// XP2 pending 0x2597930
void AllianceEffect::Construct() {
    /* XP2 assembly
    0x2597930: push   rbx
    0x2597931: mov    rbx,rdi
    0x2597934: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2597939: mov    rax,QWORD PTR [rip+0x1588928]        # 3b20268 <vtable for GameEffects::Effects::AllianceEffect+0xcc1d0>
    0x2597940: add    rax,0x10
    0x2597944: mov    QWORD PTR [rbx],rax
    0x2597947: pop    rbx
    0x2597948: ret
    */
    ::xp2::unimplemented(0x2597930);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x235e380
void AttachModifierEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235e380: push   rbx
    0x235e381: mov    rbx,rdi
    0x235e384: lea    rsi,[rip+0xb3b3dd]        # 2e99768 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4038>
    0x235e38b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x235e390: lea    rsi,[rip+0xb3b3e1]        # 2e99778 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4048>
    0x235e397: mov    rdi,rbx
    0x235e39a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x235e39f: lea    rsi,[rip+0xb42f9c]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x235e3a6: mov    rdi,rbx
    0x235e3a9: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235e3ae: lea    rsi,[rip+0xc216a8]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x235e3b5: mov    rdi,rax
    0x235e3b8: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235e3bd: mov    rdi,rax
    0x235e3c0: pop    rbx
    0x235e3c1: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    ::xp2::unimplemented(0x235e380);
}

// XP2 pending 0x2433af0
// XP2 pending 0x2433b20
void AttachModifierEffect::Destruct() {
    /* XP2 assembly
    0x2433af0: push   rbx
    0x2433af1: mov    rbx,rdi
    0x2433af4: mov    rax,QWORD PTR [rip+0x16d52f5]        # 3b08df0 <vtable for GameEffects::Effects::AttachModifierEffect+0xc35c8>
    0x2433afb: add    rax,0x10
    0x2433aff: mov    QWORD PTR [rbx],rax
    0x2433b02: lea    rdi,[rbx+0x28]
    0x2433b06: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x2433b0b: lea    rdi,[rbx+0x10]
    0x2433b0f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2433b14: mov    rdi,rbx
    0x2433b17: pop    rbx
    0x2433b18: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2433b20: push   rbx
    0x2433b21: mov    rbx,rdi
    0x2433b24: call   1edfc60 <GameEffects::Effects::AttachModifierEffect::~AttachModifierEffect()@plt>
    0x2433b29: mov    rdi,rbx
    0x2433b2c: pop    rbx
    0x2433b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2433af0);
}

// XP2 pending 0x24d0d00
void AttachModifierEffect::Construct() {
    /* XP2 assembly
    0x24d0d00: push   rbx
    0x24d0d01: mov    rbx,rdi
    0x24d0d04: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24d0d09: mov    rax,QWORD PTR [rip+0x16380e0]        # 3b08df0 <vtable for GameEffects::Effects::AttachModifierEffect+0xc35c8>
    0x24d0d10: add    rax,0x10
    0x24d0d14: mov    QWORD PTR [rbx],rax
    0x24d0d17: xorps  xmm0,xmm0
    0x24d0d1a: movups XMMWORD PTR [rbx+0x30],xmm0
    0x24d0d1e: movups XMMWORD PTR [rbx+0x20],xmm0
    0x24d0d22: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24d0d26: lea    rdi,[rbx+0x38]
    0x24d0d2a: pop    rbx
    0x24d0d2b: jmp    1fb81b0 <GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::Allocator()@plt>
    */
    ::xp2::unimplemented(0x24d0d00);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x23d8c10
void AttachModifierIfPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8c10: push   rbx
    0x23d8c11: mov    rbx,rdi
    0x23d8c14: lea    rsi,[rip+0xacb37f]        # 2ea3f9a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe86a>
    0x23d8c1b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d8c20: lea    rsi,[rip+0xacb3b1]        # 2ea3fd8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe8a8>
    0x23d8c27: mov    rdi,rbx
    0x23d8c2a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d8c2f: mov    rdi,rbx
    0x23d8c32: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23d8c37: lea    rsi,[rip+0xac8704]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x23d8c3e: mov    rdi,rbx
    0x23d8c41: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d8c46: lea    rsi,[rip+0xba6e10]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23d8c4d: mov    rdi,rax
    0x23d8c50: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d8c55: mov    rdi,rax
    0x23d8c58: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23d8c5d: lea    rsi,[rip+0xac2303]        # 2e9af67 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5837>
    0x23d8c64: mov    rdi,rbx
    0x23d8c67: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d8c6c: lea    rsi,[rip+0xba7879]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d8c73: mov    rdi,rax
    0x23d8c76: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d8c7b: mov    rdi,rax
    0x23d8c7e: pop    rbx
    0x23d8c7f: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    ::xp2::unimplemented(0x23d8c10);
}

// XP2 pending 0x2438740
// XP2 pending 0x2438770
void AttachModifierIfPromotionClassMatches::Destruct() {
    /* XP2 assembly
    0x2438740: push   rbx
    0x2438741: mov    rbx,rdi
    0x2438744: mov    rax,QWORD PTR [rip+0x16d2a9d]        # 3b0b1e8 <vtable for GameEffects::Effects::AttachModifierIfPromotionClassMatches+0xad4f0>
    0x243874b: add    rax,0x10
    0x243874f: mov    QWORD PTR [rbx],rax
    0x2438752: lea    rdi,[rbx+0x18]
    0x2438756: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243875b: mov    rdi,rbx
    0x243875e: pop    rbx
    0x243875f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2438770: push   rbx
    0x2438771: mov    rbx,rdi
    0x2438774: call   1f90360 <GameEffects::Effects::AttachModifierIfPromotionClassMatches::~AttachModifierIfPromotionClassMatches()@plt>
    0x2438779: mov    rdi,rbx
    0x243877c: pop    rbx
    0x243877d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438740);
}

// XP2 pending 0x2616e80
void AttachModifierIfPromotionClassMatches::Construct() {
    /* XP2 assembly
    0x2616e80: push   rbx
    0x2616e81: mov    rbx,rdi
    0x2616e84: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2616e89: mov    rax,QWORD PTR [rip+0x14f4358]        # 3b0b1e8 <vtable for GameEffects::Effects::AttachModifierIfPromotionClassMatches+0xad4f0>
    0x2616e90: add    rax,0x10
    0x2616e94: mov    QWORD PTR [rbx],rax
    0x2616e97: xorps  xmm0,xmm0
    0x2616e9a: movups XMMWORD PTR [rbx+0x18],xmm0
    0x2616e9e: mov    QWORD PTR [rbx+0x28],0x0
    0x2616ea6: pop    rbx
    0x2616ea7: ret
    */
    ::xp2::unimplemented(0x2616e80);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x23d8fe0
void AttachModifierToMinorCivBonusType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8fe0: push   rbx
    0x23d8fe1: mov    rbx,rdi
    0x23d8fe4: lea    rsi,[rip+0xacb07b]        # 2ea4066 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe936>
    0x23d8feb: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d8ff0: lea    rsi,[rip+0xacb094]        # 2ea408b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe95b>
    0x23d8ff7: mov    rdi,rbx
    0x23d8ffa: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d8fff: mov    rdi,rbx
    0x23d9002: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23d9007: lea    rsi,[rip+0xac8334]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x23d900e: mov    rdi,rbx
    0x23d9011: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d9016: lea    rsi,[rip+0xba6a40]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23d901d: mov    rdi,rax
    0x23d9020: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d9025: mov    rdi,rax
    0x23d9028: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23d902d: lea    rsi,[rip+0xacb045]        # 2ea4079 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe949>
    0x23d9034: mov    rdi,rbx
    0x23d9037: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d903c: lea    rsi,[rip+0xba74a9]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d9043: mov    rdi,rax
    0x23d9046: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d904b: mov    rdi,rax
    0x23d904e: pop    rbx
    0x23d904f: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    ::xp2::unimplemented(0x23d8fe0);
}

// XP2 pending 0x2438790
// XP2 pending 0x24387c0
void AttachModifierToMinorCivBonusType::Destruct() {
    /* XP2 assembly
    0x2438790: push   rbx
    0x2438791: mov    rbx,rdi
    0x2438794: mov    rax,QWORD PTR [rip+0x16dd4dd]        # 3b15c78 <vtable for GameEffects::Effects::AttachModifierToMinorCivBonusType+0xb7ee0>
    0x243879b: add    rax,0x10
    0x243879f: mov    QWORD PTR [rbx],rax
    0x24387a2: lea    rdi,[rbx+0x18]
    0x24387a6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24387ab: mov    rdi,rbx
    0x24387ae: pop    rbx
    0x24387af: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24387c0: push   rbx
    0x24387c1: mov    rbx,rdi
    0x24387c4: call   1f52d10 <GameEffects::Effects::AttachModifierToMinorCivBonusType::~AttachModifierToMinorCivBonusType()@plt>
    0x24387c9: mov    rdi,rbx
    0x24387cc: pop    rbx
    0x24387cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438790);
}

// XP2 pending 0x2617400
void AttachModifierToMinorCivBonusType::Construct() {
    /* XP2 assembly
    0x2617400: push   rbx
    0x2617401: mov    rbx,rdi
    0x2617404: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2617409: mov    rax,QWORD PTR [rip+0x14fe868]        # 3b15c78 <vtable for GameEffects::Effects::AttachModifierToMinorCivBonusType+0xb7ee0>
    0x2617410: add    rax,0x10
    0x2617414: mov    QWORD PTR [rbx],rax
    0x2617417: xorps  xmm0,xmm0
    0x261741a: movups XMMWORD PTR [rbx+0x18],xmm0
    0x261741e: mov    QWORD PTR [rbx+0x28],0x0
    0x2617426: pop    rbx
    0x2617427: ret
    */
    ::xp2::unimplemented(0x2617400);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x23d9450
void AttachModifierToPlayerType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d9450: push   rbx
    0x23d9451: mov    rbx,rdi
    0x23d9454: lea    rsi,[rip+0xacac8f]        # 2ea40ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe9ba>
    0x23d945b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d9460: lea    rsi,[rip+0xacaca1]        # 2ea4108 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe9d8>
    0x23d9467: mov    rdi,rbx
    0x23d946a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d946f: mov    rdi,rbx
    0x23d9472: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23d9477: lea    rsi,[rip+0xac7ec4]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x23d947e: mov    rdi,rbx
    0x23d9481: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d9486: lea    rsi,[rip+0xba65d0]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23d948d: mov    rdi,rax
    0x23d9490: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d9495: mov    rdi,rax
    0x23d9498: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23d949d: lea    rsi,[rip+0xacac59]        # 2ea40fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe9cd>
    0x23d94a4: mov    rdi,rbx
    0x23d94a7: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d94ac: lea    rsi,[rip+0xba7039]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d94b3: mov    rdi,rax
    0x23d94b6: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d94bb: mov    rdi,rax
    0x23d94be: pop    rbx
    0x23d94bf: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    ::xp2::unimplemented(0x23d9450);
}

// XP2 pending 0x24387e0
// XP2 pending 0x2438810
void AttachModifierToPlayerType::Destruct() {
    /* XP2 assembly
    0x24387e0: push   rbx
    0x24387e1: mov    rbx,rdi
    0x24387e4: mov    rax,QWORD PTR [rip+0x16d0efd]        # 3b096e8 <vtable for GameEffects::Effects::AttachModifierToPlayerType+0xab8c0>
    0x24387eb: add    rax,0x10
    0x24387ef: mov    QWORD PTR [rbx],rax
    0x24387f2: lea    rdi,[rbx+0x18]
    0x24387f6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24387fb: mov    rdi,rbx
    0x24387fe: pop    rbx
    0x24387ff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2438810: push   rbx
    0x2438811: mov    rbx,rdi
    0x2438814: call   1e5d0b0 <GameEffects::Effects::AttachModifierToPlayerType::~AttachModifierToPlayerType()@plt>
    0x2438819: mov    rdi,rbx
    0x243881c: pop    rbx
    0x243881d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24387e0);
}

// XP2 pending 0x2617980
void AttachModifierToPlayerType::Construct() {
    /* XP2 assembly
    0x2617980: push   rbx
    0x2617981: mov    rbx,rdi
    0x2617984: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2617989: mov    rax,QWORD PTR [rip+0x14f1d58]        # 3b096e8 <vtable for GameEffects::Effects::AttachModifierToPlayerType+0xab8c0>
    0x2617990: add    rax,0x10
    0x2617994: mov    QWORD PTR [rbx],rax
    0x2617997: xorps  xmm0,xmm0
    0x261799a: movups XMMWORD PTR [rbx+0x18],xmm0
    0x261799e: mov    QWORD PTR [rbx+0x28],0x0
    0x26179a6: pop    rbx
    0x26179a7: ret
    */
    ::xp2::unimplemented(0x2617980);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x2327d40
void BaseEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2327d40: ret
    */
    ::xp2::unimplemented(0x2327d40);
}

// XP2 pending 0x2327d50
bool BaseEffect::GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x2327d50: xor    eax,eax
    0x2327d52: ret
    */
    ::xp2::unimplemented(0x2327d50);
}

// XP2 pending 0x2327d60
bool BaseEffect::GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, ::xp2::Type<"std::__1::string"> & value) const {
    /* XP2 assembly
    0x2327d60: xor    eax,eax
    0x2327d62: ret
    */
    ::xp2::unimplemented(0x2327d60);
}

// XP2 pending 0x2430a30
// XP2 pending 0x2431c70
void BaseEffect::Destruct() {
    /* XP2 assembly
    0x2430a30: ud2
    */
    /* XP2 assembly
    0x2431c70: ret
    */
    ::xp2::unimplemented(0x2430a30);
}

// XP2 pending 0x243bc60
void BaseEffect::Construct() {
    /* XP2 assembly
    0x243bc60: push   rbx
    0x243bc61: mov    rbx,rdi
    0x243bc64: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x243bc69: mov    rax,QWORD PTR [rip+0x16d0fe8]        # 3b0cc58 <vtable for GameEffects::Effects::BaseEffect+0xd45d0>
    0x243bc70: add    rax,0x10
    0x243bc74: mov    QWORD PTR [rbx],rax
    0x243bc77: pop    rbx
    0x243bc78: ret
    */
    ::xp2::unimplemented(0x243bc60);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x2433b60
void BeliefEffect::Destruct() {
    /* XP2 assembly
    0x2433b60: ud2
    */
    ::xp2::unimplemented(0x2433b60);
}

// XP2 pending 0x246b030
void BeliefEffect::Construct() {
    /* XP2 assembly
    0x246b030: push   rbx
    0x246b031: mov    rbx,rdi
    0x246b034: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x246b039: mov    rax,QWORD PTR [rip+0x16a8ca0]        # 3b13ce0 <vtable for GameEffects::Effects::BeliefEffect+0xce388>
    0x246b040: add    rax,0x10
    0x246b044: mov    QWORD PTR [rbx],rax
    0x246b047: pop    rbx
    0x246b048: ret
    */
    ::xp2::unimplemented(0x246b030);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x2433b90
void CityEffect::Destruct() {
    /* XP2 assembly
    0x2433b90: ud2
    */
    ::xp2::unimplemented(0x2433b90);
}

// XP2 pending 0x2468510
void CityEffect::Construct() {
    /* XP2 assembly
    0x2468510: push   rbx
    0x2468511: mov    rbx,rdi
    0x2468514: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2468519: mov    rax,QWORD PTR [rip+0x16a39a8]        # 3b0bec8 <vtable for GameEffects::Effects::CityEffect+0xc6440>
    0x2468520: add    rax,0x10
    0x2468524: mov    QWORD PTR [rbx],rax
    0x2468527: pop    rbx
    0x2468528: ret
    */
    ::xp2::unimplemented(0x2468510);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x2434260
void DistrictEffect::Destruct() {
    /* XP2 assembly
    0x2434260: ud2
    */
    ::xp2::unimplemented(0x2434260);
}

// XP2 pending 0x2480e50
void DistrictEffect::Construct() {
    /* XP2 assembly
    0x2480e50: push   rbx
    0x2480e51: mov    rbx,rdi
    0x2480e54: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2480e59: mov    rax,QWORD PTR [rip+0x1689110]        # 3b09f70 <vtable for GameEffects::Effects::DistrictEffect+0xc2818>
    0x2480e60: add    rax,0x10
    0x2480e64: mov    QWORD PTR [rbx],rax
    0x2480e67: pop    rbx
    0x2480e68: ret
    */
    ::xp2::unimplemented(0x2480e50);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x2327d80
void DoNothing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2327d80: ret
    */
    ::xp2::unimplemented(0x2327d80);
}

// XP2 pending 0x2430a40
void DoNothing::Destruct() {
    /* XP2 assembly
    0x2430a40: push   rbx
    0x2430a41: mov    rbx,rdi
    0x2430a44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430a49: mov    rdi,rbx
    0x2430a4c: pop    rbx
    0x2430a4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2430a40);
}

// XP2 pending 0x243fdf0
void DoNothing::Construct() {
    /* XP2 assembly
    0x243fdf0: push   rbx
    0x243fdf1: mov    rbx,rdi
    0x243fdf4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x243fdf9: mov    rax,QWORD PTR [rip+0x16e1070]        # 3b20e70 <vtable for GameEffects::Effects::DoNothing+0xe8758>
    0x243fe00: add    rax,0x10
    0x243fe04: mov    QWORD PTR [rbx],rax
    0x243fe07: pop    rbx
    0x243fe08: ret
    */
    ::xp2::unimplemented(0x243fdf0);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x23adf00
bool GovernorEffect::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23adf00: mov    al,0x1
    0x23adf02: ret
    */
    ::xp2::unimplemented(0x23adf00);
}

// XP2 pending 0x2436d00
void GovernorEffect::Destruct() {
    /* XP2 assembly
    0x2436d00: ud2
    */
    ::xp2::unimplemented(0x2436d00);
}

// XP2 pending 0x25834f0
void GovernorEffect::Construct() {
    /* XP2 assembly
    0x25834f0: push   rbx
    0x25834f1: mov    rbx,rdi
    0x25834f4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25834f9: mov    rax,QWORD PTR [rip+0x1584f90]        # 3b08490 <vtable for GameEffects::Effects::GovernorEffect+0xb3258>
    0x2583500: add    rax,0x10
    0x2583504: mov    QWORD PTR [rbx],rax
    0x2583507: pop    rbx
    0x2583508: ret
    */
    ::xp2::unimplemented(0x25834f0);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x23710a0
void RestoreUnitMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23710a0: ret
    */
    ::xp2::unimplemented(0x23710a0);
}

// XP2 pending 0x2434d50
void RestoreUnitMovement::Destruct() {
    /* XP2 assembly
    0x2434d50: push   rbx
    0x2434d51: mov    rbx,rdi
    0x2434d54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434d59: mov    rdi,rbx
    0x2434d5c: pop    rbx
    0x2434d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2434d50);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x23af6b0
bool TradeRouteEffect::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23af6b0: mov    al,0x1
    0x23af6b2: ret
    */
    ::xp2::unimplemented(0x23af6b0);
}

// XP2 pending 0x2436f10
void TradeRouteEffect::Destruct() {
    /* XP2 assembly
    0x2436f10: ud2
    */
    ::xp2::unimplemented(0x2436f10);
}

// XP2 pending 0x2592790
void TradeRouteEffect::Construct() {
    /* XP2 assembly
    0x2592790: push   rbx
    0x2592791: mov    rbx,rdi
    0x2592794: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2592799: mov    rax,QWORD PTR [rip+0x15774d0]        # 3b09c70 <vtable for GameEffects::Effects::TradeRouteEffect+0xb4378>
    0x25927a0: add    rax,0x10
    0x25927a4: mov    QWORD PTR [rbx],rax
    0x25927a7: pop    rbx
    0x25927a8: ret
    */
    ::xp2::unimplemented(0x2592790);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x2424860
void UnitEffect::Construct() {
    /* XP2 assembly
    0x2424860: push   rbx
    0x2424861: mov    rbx,rdi
    0x2424864: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2424869: mov    rax,QWORD PTR [rip+0x16f1c20]        # 3b16490 <vtable for GameEffects::Effects::UnitEffect+0xcba18>
    0x2424870: add    rax,0x10
    0x2424874: mov    QWORD PTR [rbx],rax
    0x2424877: pop    rbx
    0x2424878: ret
    */
    ::xp2::unimplemented(0x2424860);
}

// XP2 pending 0x2434e30
void UnitEffect::Destruct() {
    /* XP2 assembly
    0x2434e30: ud2
    */
    ::xp2::unimplemented(0x2434e30);
}

} // namespace c6::modifiers
