#include "c6/great_people/great_action_effects.hpp"

#include "c6/district_placement.hpp"
#include "c6/elimination/elimination.hpp"
#include "c6/player_effects/player_effects.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/teleport_operations/teleport_operations.hpp"
#include "c6/training.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::great_people {
namespace {
using Id = std::int32_t;

const plot_yield::Plot* city_state(CityStateAction action, const ActionUnit* unit) {
    const auto& rules = action.objects.plots;
    const auto* plot = unit ? unit->GetPlot(rules.map) : nullptr;
    if (!plot) return nullptr;
    const auto& tile = rules.plots.at(plot->index);
    const auto& players = action.orders.players;
    const auto from = players.find(unit->GetOwner());
    const auto to = players.find(tile.GetOwner());
    if (to == players.end() || from == players.end() || to->second.kind != influence::Kind::minor ||
        from->second.kind != influence::Kind::major) return nullptr;
    return &tile;
}
} // namespace

// Linux XP2 RVA 0x235e740
bool BecomeCitySuzerain::Initialize(bool remove) {
    remove_others = remove;
    return true;
}

// Linux XP2 RVA 0x235e7a0
bool BecomeCitySuzerain::Apply(CityStateAction action, const ActionUnit* unit) const {
    const auto* tile = city_state(action, unit);
    if (!tile) return false;
    const auto target = tile->GetOwner();
    action.orders.GrantPlayerSuzerainship(target, unit->GetOwner());
    if (remove_others) action.orders.RemoveNonSuzerainTokens(target);
    return true;
}

// Linux XP2 RVA 0x235e890
bool BecomeCitySuzerain::Remove() const { return false; }

// Linux XP2 RVA 0x235e8a0
bool BecomeCitySuzerain::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236a9b0
bool GrantFreeEnvoysHere::Initialize(Id amount_q8) {
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x236aa30
bool GrantFreeEnvoysHere::Apply(CityStateAction action, const ActionUnit* unit) const {
    const auto* tile = city_state(action, unit);
    if (!tile) return false;
    const auto sender = unit->GetOwner(), recipient = tile->GetOwner();
    auto& orders = action.orders;
    auto& influence = orders.players.at(sender).influence;
    for (Id i = 0; i < amount; ++i)
        (void)influence.GiveFreeTokenToPlayer(orders.Owner(sender), orders.Target(recipient, sender), orders);
    return true;
}

// Linux XP2 RVA 0x236ab20
bool GrantFreeEnvoysHere::Remove() const { return false; }

// Linux XP2 RVA 0x236ab30
bool GrantFreeEnvoysHere::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236d900
bool GrantUnitByClassAndApplyAbility::Initialize(modifiers::ModifierSystem& effects,
                                               modifiers::Object context, Id type, std::string modifier) {
    promotion_class = type;
    system = &effects;
    owner = std::move(context);
    modifier_id = std::move(modifier);
    return true;
}

// Linux XP2 RVA 0x236da80
bool GrantUnitByClassAndApplyAbility::Apply(ActionObjects& objects, const modifiers::Object& target) const {
    const auto* city_view = dynamic_cast<const modifiers::events::CityInterface*>(target.get());
    const auto* unit_view = dynamic_cast<const modifiers::events::UnitInterface*>(target.get());
    const auto* city = city_view ? city_view->GetCity() : nullptr;
    auto location = found_city::World::GetLocation(city);
    Id player = city ? city->GetOwner() : -1;
    if (const auto* unit = unit_view ? unit_view->GetUnit() : nullptr) {
        location = unit->GetLocation();
        player = unit->GetOwner();
        const auto& game = objects.world.grants.game;
        city = player == -1 ? nullptr :
            elimination::World::GetCapitalCity(game.players.at(player), objects.world, player);
    }
    if (!city || !location.IsValid() || player == -1) return false;

    const auto& effects = city->queue.effects;
    const auto* source = effects.units;
    if (!source || !source->creation) throw std::logic_error("missing Great Person city training");
    const auto& live = *source->creation;
    const stats::Training training{live.grants.techs, live.grants.civics,
                                   [source](Id type) { return source->CanEverTrain(type); }};
    Id selected = live.stats.GetBestUnitOfPromotionClass(promotion_class, training);
    const auto definitions = live.stats.definitions;
    if (static_cast<std::size_t>(selected) >= definitions.size()) {
        // The fallback picks the first weakest trainable definition, without prerequisite checks.
        Id lowest = INT32_MAX;
        for (std::size_t i = 0; i < definitions.size(); ++i) {
            const auto& row = definitions[i];
            if (!source->CanEverTrain(Id(i)) || row.promotion_class == -1 ||
                row.promotion_class != promotion_class) continue;
            const Id strength = std::max(row.combat, row.ranged);
            if (strength >= lowest) continue;
            lowest = strength;
            selected = Id(i);
        }
    }
    if (selected == -1) return true;
    const auto* created = live.CreateUnit(source, effects.districts, selected, location, 0, false);
    if (!created) return false;
    const auto object = objects.MakeObject(created);
    if (!object) return false;
    system->AttachModifier(object, modifier_id, true);
    return true;
}

// Linux XP2 RVA 0x236dd60
bool GrantUnitByClassAndApplyAbility::Remove() const { return false; }

// Linux XP2 RVA 0x236dd70
bool GrantUnitByClassAndApplyAbility::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236e060
bool GrantUnitInEachDistrict::Initialize(Id type, bool ignore, bool unique) {
    ignore_defensible = ignore;
    unit_type = type;
    unique_override = unique;
    return true;
}

// Linux XP2 RVA 0x236e130
bool GrantUnitInEachDistrict::Apply(const DistrictGrant& data, const ActionUnit& unit) const {
    auto& grants = data.objects.world.grants;
    const auto owner = unit.GetOwner();
    const auto type = owner != -1 && unique_override ? grants.State(owner).GetBuildUnit(unit_type) : unit_type;
    const auto& rules = data.objects.plots;
    const auto* plot = unit.GetPlot(rules.map);
    if (!plot) return true;
    const auto key = teleport_operations::GetOwningCity(rules.plots.at(plot->index));
    if (!key.IsValid()) return true;
    const auto* city = data.objects.FindCity(key);
    if (!city) return true;
    for (auto id : city->districts) {
        const auto* district = city->districts.GetDistrictByID(id);
        const bool own = city->GetOwner() == unit.GetOwner();
        if (!district || !district->IsComplete()) continue;
        const bool defensible = district->combat ? district_placement::IsDefensible(*district)
                                                  : district->state.defensible;
        if (defensible && ignore_defensible) continue;
        if (data.garrisoned(*district) || own) continue;
        const auto* site = district->GetPlot(rules.map);
        if (!site || !site->location.IsValid() || rules.plots.at(site->index).GetWonderType() != -1) continue;
        auto* created = grants.InitUnit(owner, type, site->location);
        grants.game.GetSignals().unit_initialized.Emit(created, nullptr);
        data.unit_constructed(owner, created);
    }
    return true;
}

// Linux XP2 RVA 0x236e370
bool GrantUnitInEachDistrict::Remove() const { return false; }

// Linux XP2 RVA 0x236e380
bool GrantUnitInEachDistrict::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2372120
bool UnitTransferCityAsGiftAndApplyModifier::Initialize(modifiers::ModifierSystem* effects, std::string modifier) {
    system = effects;
    modifier_id = std::move(modifier);
    return true;
}

// Linux XP2 RVA 0x2372220
bool UnitTransferCityAsGiftAndApplyModifier::Apply(CityStateAction action, const ActionUnit* unit,
                                                   const Transfer& transfer) const {
    const auto* tile = city_state(action, unit);
    if (!tile) return false;
    auto* city = action.objects.FindCity(teleport_operations::GetOwningCity(*tile));
    if (!city) return false;
    auto* manager = action.objects.world.transfers;
    if (!transfer && !manager) throw std::logic_error("missing city transfer manager");
    auto* result = transfer ? transfer(*city, unit->GetOwner(), city_transfer::rejected)
                            : manager->Transfer(*city, unit->GetOwner(), city_transfer::rejected);
    if (!result) return false;
    if (!modifier_id.empty() && system)
        system->AttachModifier(action.objects.MakeObject(result), modifier_id, true);
    return true;
}

// Linux XP2 RVA 0x23723b0
bool UnitTransferCityAsGiftAndApplyModifier::Remove() const { return false; }

// Linux XP2 RVA 0x23723c0
bool UnitTransferCityAsGiftAndApplyModifier::SupportsRemove() const { return false; }

} // namespace c6::great_people

namespace c6::great_people {

// XP2 pending 0x235e720
const char * BecomeCitySuzerain::GetTypeName() {
    /* XP2 assembly
    0x235e720: lea    rax,[rip+0xb3b086]        # 2e997ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x407d>
    0x235e727: ret
    */
    ::xp2::unimplemented(0x235e720);
}

// XP2 pending 0x235e730
void BecomeCitySuzerain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235e730: ret
    */
    ::xp2::unimplemented(0x235e730);
}

// XP2 pending 0x2433b40
void BecomeCitySuzerain::Destruct() {
    /* XP2 assembly
    0x2433b40: push   rbx
    0x2433b41: mov    rbx,rdi
    0x2433b44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433b49: mov    rdi,rbx
    0x2433b4c: pop    rbx
    0x2433b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2433b40);
}

// XP2 pending 0x24d14d0
void BecomeCitySuzerain::Construct() {
    /* XP2 assembly
    0x24d14d0: push   rbx
    0x24d14d1: mov    rbx,rdi
    0x24d14d4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24d14d9: mov    rax,QWORD PTR [rip+0x1643bf8]        # 3b150d8 <vtable for GameEffects::Effects::BecomeCitySuzerain+0xcf820>
    0x24d14e0: add    rax,0x10
    0x24d14e4: mov    QWORD PTR [rbx],rax
    0x24d14e7: pop    rbx
    0x24d14e8: ret
    */
    ::xp2::unimplemented(0x24d14d0);
}

} // namespace c6::great_people

namespace c6::great_people {

// XP2 pending 0x236a990
const char * GrantFreeEnvoysHere::GetTypeName() {
    /* XP2 assembly
    0x236a990: lea    rax,[rip+0xb3054a]        # 2e9aee1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x57b1>
    0x236a997: ret
    */
    ::xp2::unimplemented(0x236a990);
}

// XP2 pending 0x236a9a0
void GrantFreeEnvoysHere::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236a9a0: ret
    */
    ::xp2::unimplemented(0x236a9a0);
}

// XP2 pending 0x24344b0
void GrantFreeEnvoysHere::Destruct() {
    /* XP2 assembly
    0x24344b0: push   rbx
    0x24344b1: mov    rbx,rdi
    0x24344b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24344b9: mov    rdi,rbx
    0x24344bc: pop    rbx
    0x24344bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24344b0);
}

// XP2 pending 0x24e5ad0
void GrantFreeEnvoysHere::Construct() {
    /* XP2 assembly
    0x24e5ad0: push   rbx
    0x24e5ad1: mov    rbx,rdi
    0x24e5ad4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e5ad9: mov    rax,QWORD PTR [rip+0x162de10]        # 3b138f0 <vtable for GameEffects::Effects::GrantFreeEnvoysHere+0xcb678>
    0x24e5ae0: add    rax,0x10
    0x24e5ae4: mov    QWORD PTR [rbx],rax
    0x24e5ae7: pop    rbx
    0x24e5ae8: ret
    */
    ::xp2::unimplemented(0x24e5ad0);
}

} // namespace c6::great_people

namespace c6::great_people {

// XP2 pending 0x236d8e0
const char * GrantUnitByClassAndApplyAbility::GetTypeName() {
    /* XP2 assembly
    0x236d8e0: lea    rax,[rip+0xb2d9a7]        # 2e9b28e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b5e>
    0x236d8e7: ret
    */
    ::xp2::unimplemented(0x236d8e0);
}

// XP2 pending 0x236d8f0
void GrantUnitByClassAndApplyAbility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236d8f0: ret
    */
    ::xp2::unimplemented(0x236d8f0);
}

// XP2 pending 0x2434920
// XP2 pending 0x2434950
void GrantUnitByClassAndApplyAbility::Destruct() {
    /* XP2 assembly
    0x2434920: push   rbx
    0x2434921: mov    rbx,rdi
    0x2434924: mov    rax,QWORD PTR [rip+0x16db2ad]        # 3b0fbd8 <vtable for GameEffects::Effects::GrantUnitByClassAndApplyAbility+0xc6700>
    0x243492b: add    rax,0x10
    0x243492f: mov    QWORD PTR [rbx],rax
    0x2434932: lea    rdi,[rbx+0x28]
    0x2434936: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243493b: lea    rdi,[rbx+0x18]
    0x243493f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2434944: mov    rdi,rbx
    0x2434947: pop    rbx
    0x2434948: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2434950: push   rbx
    0x2434951: mov    rbx,rdi
    0x2434954: call   1ef6e30 <GameEffects::Effects::GrantUnitByClassAndApplyAbility::~GrantUnitByClassAndApplyAbility()@plt>
    0x2434959: mov    rdi,rbx
    0x243495c: pop    rbx
    0x243495d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2434920);
}

// XP2 pending 0x24effa0
void GrantUnitByClassAndApplyAbility::Construct() {
    /* XP2 assembly
    0x24effa0: push   rbx
    0x24effa1: mov    rbx,rdi
    0x24effa4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24effa9: mov    rax,QWORD PTR [rip+0x161fc28]        # 3b0fbd8 <vtable for GameEffects::Effects::GrantUnitByClassAndApplyAbility+0xc6700>
    0x24effb0: add    rax,0x10
    0x24effb4: mov    QWORD PTR [rbx],rax
    0x24effb7: xorps  xmm0,xmm0
    0x24effba: movups XMMWORD PTR [rbx+0x28],xmm0
    0x24effbe: movups XMMWORD PTR [rbx+0x18],xmm0
    0x24effc2: mov    QWORD PTR [rbx+0x38],0x0
    0x24effca: pop    rbx
    0x24effcb: ret
    */
    ::xp2::unimplemented(0x24effa0);
}

} // namespace c6::great_people

namespace c6::great_people {

// XP2 pending 0x236dfa0
const char * GrantUnitInEachDistrict::GetTypeName() {
    /* XP2 assembly
    0x236dfa0: lea    rax,[rip+0xb2d33e]        # 2e9b2e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5bb5>
    0x236dfa7: ret
    */
    ::xp2::unimplemented(0x236dfa0);
}

// XP2 pending 0x236dfb0
void GrantUnitInEachDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236dfb0: push   r14
    0x236dfb2: push   rbx
    0x236dfb3: push   rax
    0x236dfb4: mov    rbx,rdi
    0x236dfb7: lea    rsi,[rip+0xb2d34a]        # 2e9b308 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5bd8>
    0x236dfbe: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236dfc3: lea    r14,[rip+0xb2a019]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x236dfca: mov    rdi,rax
    0x236dfcd: mov    rsi,r14
    0x236dfd0: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236dfd5: lea    rsi,[rip+0xac1882]        # 2e2f85e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1ce>
    0x236dfdc: mov    rdi,rax
    0x236dfdf: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x236dfe4: lea    rsi,[rip+0xb9ba8f]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x236dfeb: mov    rdi,rbx
    0x236dfee: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236dff3: lea    rsi,[rip+0xb2a6e3]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236dffa: mov    rdi,rax
    0x236dffd: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236e002: lea    rsi,[rip+0xb2d310]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x236e009: mov    rdi,rax
    0x236e00c: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236e011: mov    rdi,rax
    0x236e014: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236e019: lea    rsi,[rip+0xb2cf7f]        # 2e9af9f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x586f>
    0x236e020: mov    rdi,rbx
    0x236e023: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236e028: lea    rsi,[rip+0xb2d2f4]        # 2e9b323 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5bf3>
    0x236e02f: mov    rdi,rax
    0x236e032: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x236e037: mov    rdi,rax
    0x236e03a: mov    rsi,r14
    0x236e03d: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236e042: lea    rsi,[rip+0xac181a]        # 2e2f863 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1d3>
    0x236e049: mov    rdi,rax
    0x236e04c: add    rsp,0x8
    0x236e050: pop    rbx
    0x236e051: pop    r14
    0x236e053: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    ::xp2::unimplemented(0x236dfb0);
}

// XP2 pending 0x2434990
void GrantUnitInEachDistrict::Destruct() {
    /* XP2 assembly
    0x2434990: push   rbx
    0x2434991: mov    rbx,rdi
    0x2434994: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434999: mov    rdi,rbx
    0x243499c: pop    rbx
    0x243499d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2434990);
}

// XP2 pending 0x24f0a70
void GrantUnitInEachDistrict::Construct() {
    /* XP2 assembly
    0x24f0a70: push   rbx
    0x24f0a71: mov    rbx,rdi
    0x24f0a74: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24f0a79: mov    rax,QWORD PTR [rip+0x161e500]        # 3b0ef80 <vtable for GameEffects::Effects::GrantUnitInEachDistrict+0xc5978>
    0x24f0a80: add    rax,0x10
    0x24f0a84: mov    QWORD PTR [rbx],rax
    0x24f0a87: pop    rbx
    0x24f0a88: ret
    */
    ::xp2::unimplemented(0x24f0a70);
}

} // namespace c6::great_people

namespace c6::great_people {

// XP2 pending 0x2372100
const char * UnitTransferCityAsGiftAndApplyModifier::GetTypeName() {
    /* XP2 assembly
    0x2372100: lea    rax,[rip+0xb2985d]        # 2e9b964 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6234>
    0x2372107: ret
    */
    ::xp2::unimplemented(0x2372100);
}

// XP2 pending 0x2372110
void UnitTransferCityAsGiftAndApplyModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2372110: ret
    */
    ::xp2::unimplemented(0x2372110);
}

// XP2 pending 0x2434e60
// XP2 pending 0x2434e90
void UnitTransferCityAsGiftAndApplyModifier::Destruct() {
    /* XP2 assembly
    0x2434e60: push   rbx
    0x2434e61: mov    rbx,rdi
    0x2434e64: mov    rax,QWORD PTR [rip+0x16e914d]        # 3b1dfb8 <vtable for GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier+0xd34a0>
    0x2434e6b: add    rax,0x10
    0x2434e6f: mov    QWORD PTR [rbx],rax
    0x2434e72: lea    rdi,[rbx+0x10]
    0x2434e76: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2434e7b: mov    rdi,rbx
    0x2434e7e: pop    rbx
    0x2434e7f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2434e90: push   rbx
    0x2434e91: mov    rbx,rdi
    0x2434e94: call   1ec67d0 <GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier::~UnitTransferCityAsGiftAndApplyModifier()@plt>
    0x2434e99: mov    rdi,rbx
    0x2434e9c: pop    rbx
    0x2434e9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2434e60);
}

// XP2 pending 0x24fbfd0
void UnitTransferCityAsGiftAndApplyModifier::Construct() {
    /* XP2 assembly
    0x24fbfd0: push   rbx
    0x24fbfd1: mov    rbx,rdi
    0x24fbfd4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24fbfd9: mov    rax,QWORD PTR [rip+0x1621fd8]        # 3b1dfb8 <vtable for GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier+0xd34a0>
    0x24fbfe0: add    rax,0x10
    0x24fbfe4: mov    QWORD PTR [rbx],rax
    0x24fbfe7: xorps  xmm0,xmm0
    0x24fbfea: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24fbfee: mov    QWORD PTR [rbx+0x20],0x0
    0x24fbff6: pop    rbx
    0x24fbff7: ret
    */
    ::xp2::unimplemented(0x24fbfd0);
}

} // namespace c6::great_people
