#include "c6/player_bonuses.hpp"
#include "c6/found_city.hpp"
#include "c6/pillage.hpp"

#include <algorithm>

namespace c6::player_effects {
namespace {
Id negative(Id amount) { return static_cast<Id>(0u - amount); }

void change(Id& counter, Id delta) {
    counter = static_cast<Id>(static_cast<Hash>(counter) + delta);
}

Id pillage_amount(Id amount_q8) {
    const auto amount = AsInt(amount_q8);
    return amount > 9 ? amount : static_cast<Id>(100u * amount - 100u);
}

void reset_flat(std::vector<Bonuses::FlatBonus>& flat, std::span<const Hash> definitions) {
    flat.clear();
    flat.reserve(definitions.size());
    for (Hash hash : definitions) flat.push_back({hash, 0});
}
} // namespace

// Linux XP2 RVA 0x2a56620
BonusComponent::BonusComponent(initialization::Initializer& owner, std::span<const Hash> rows)
    : game(owner), definitions(rows) {
    ResetPlayer();
}

// Linux XP2 RVA 0x2a56540
void BonusComponent::Register(components::PlayerManager& manager, const char* name, components::Factory make) {
    manager.bonuses_index = manager.RegisterComponent(name, std::move(make));
}

// Linux XP2 RVA 0x2a565b0
std::unique_ptr<BonusComponent> BonusComponent::Create(initialization::Initializer& game,
                                                        std::span<const Hash> definitions) {
    return std::make_unique<BonusComponent>(game, definitions);
}

// Linux XP2 RVA 0x2a56460
const BonusComponent* BonusComponent::Get(const components::PlayerManager& manager, Id id) {
    return Get(manager, manager.roster.at(id));
}

// Linux XP2 RVA 0x2a56490
const BonusComponent* BonusComponent::Get(const components::PlayerManager& manager,
                                          const components::PlayerComponents* player) {
    return dynamic_cast<const BonusComponent*>(player->GetComponentByIndex(manager.bonuses_index));
}

// Linux XP2 RVA 0x2a564b0
const BonusComponent* BonusComponent::Get(const components::PlayerManager& manager,
                                          const components::PlayerComponents& player) {
    return dynamic_cast<const BonusComponent*>(player.GetComponentByIndex(manager.bonuses_index));
}

// Linux XP2 RVA 0x2a564d0
BonusComponent* BonusComponent::Edit(components::PlayerManager& manager, Id id) {
    return Edit(manager, manager.roster.at(id));
}

// Linux XP2 RVA 0x2a56500
BonusComponent* BonusComponent::Edit(components::PlayerManager& manager, components::PlayerComponents* player) {
    return dynamic_cast<BonusComponent*>(player->EditComponentByIndex(manager.bonuses_index));
}

// Linux XP2 RVA 0x2a56520
BonusComponent* BonusComponent::Edit(components::PlayerManager& manager, components::PlayerComponents& player) {
    return dynamic_cast<BonusComponent*>(player.EditComponentByIndex(manager.bonuses_index));
}

void BonusComponent::InitializePlayer(Id id) {
    auto& owner = *game.GetPlayer(id);
    if (!state || &state->player != &owner) {
        state.emplace(owner);
        state->flat = std::move(initial_flat);
    }
    state->Initialize(definitions);
}

void BonusComponent::ResetPlayer() {
    if (state) return state->Reset(definitions);
    reset_flat(initial_flat, definitions);
}

void BonusComponent::Uninitialize() {
    if (state) state->Uninitialize();
}

// Linux XP2 RVA 0x2a567c0
void Bonuses::Initialize(std::span<const Hash> definitions) {
    archive_id = player.IsScratch() ? UINT32_MAX
        : NotificationTarget{static_cast<std::int16_t>(player.GetID()), 0x13, 0}.GetBits();
    Reset(definitions);
}

// Linux XP2 RVA 0x2a56840
void Bonuses::Uninitialize() { archive_id = UINT32_MAX; }

// Linux XP2 RVA 0x2a56850
void Bonuses::Reset(std::span<const Hash> definitions) {
    reset_flat(flat, definitions);
}

// Linux XP2 RVA 0x2958a70
Id Bonuses::GetTypeIndex(Hash type) const {
    if (type < flat.size()) return static_cast<Id>(type);
    if (!IsHash(type)) return -1;
    const auto row = std::ranges::find(flat, type, &FlatBonus::hash);
    return row == flat.end() ? -1 : static_cast<Id>(row - flat.begin());
}

// Linux XP2 RVA 0x2952cb0
Id Bonuses::GetIndex(Hash type) const { return GetTypeIndex(type); }

// Linux XP2 RVA 0x2a568b0
Id Bonuses::GetFlatBonus(Hash type) const {
    const Id index = GetIndex(type);
    if (index == -1 || (policies && civics::PlayerCulture::IsInAnarchy(*policies))) return 0;
    return flat[index].amount;
}

// Linux XP2 RVA 0x2a56900
Id Bonuses::GetTotalBonus(Hash type) const { return GetFlatBonus(type); }

// Linux XP2 RVA 0x2a56910
void Bonuses::ChangeFlatBonus(Hash type, Id delta) {
    const Id index = GetIndex(type);
    if (index != -1) change(flat[index].amount, delta);
}

// Linux XP2 RVA 0x234c2b0
bool AdjustFlatBonus::Initialize(Id amount_q8, const std::string& bonus_type) {
    amount = AsInt(amount_q8);
    bonus = initialization::MakeHash(bonus_type.c_str());
    return true;
}

// Linux XP2 RVA 0x234c3a0
bool AdjustFlatBonus::Apply(Bonuses& target) const {
    target.ChangeFlatBonus(bonus, amount);
    return true;
}

// Linux XP2 RVA 0x234c3c0
bool AdjustFlatBonus::Remove(Bonuses& target) const {
    target.ChangeFlatBonus(bonus, negative(amount));
    return true;
}

// Linux XP2 RVA 0x24215a0
void Bonuses::ChangeNumberOfModifiedCityTiles(Id amount) {
    change(player.modifiers.tiles, amount);
}

// Linux XP2 RVA 0x2429020
void Bonuses::ChangePillageDistrictModifiers(Id amount) {
    change(player.modifiers.pillage_district, amount);
}

// Linux XP2 RVA 0x2429050
void Bonuses::ChangePillageImprovementModifiers(Id amount) {
    change(player.modifiers.pillage_improvement, amount);
}

// Linux XP2 RVA 0x242c4f0
void Bonuses::ChangeHealingFromDispersal(Id amount) {
    change(player.modifiers.healing_from_dispersal, amount);
}

// Linux XP2 RVA 0x242d410
void Bonuses::ChangeFoundForeignContinentCityTradeRoute(Id amount) {
    change(player.modifiers.foreign_continent_routes, amount);
}

// Linux XP2 RVA 0x242d440
void Bonuses::ChangeGoldenAgeAddTradeRoute(Id amount) {
    change(player.modifiers.golden_age_routes, amount);
}

// Linux XP2 RVA 0x242d490
void Bonuses::ChangeModifiedLevyTokens(Id amount) {
    change(player.modifiers.levy_tokens, amount);
}

// Linux XP2 RVA 0x242cf30
void Bonuses::ChangeIgnoreStrategicResourceLevied(Id amount) {
    change(player.modifiers.ignore_strategic_resource_levied, amount);
}

// Linux XP2 RVA 0x2882d20
Id Bonuses::GetNumberOfModifiedCityTiles() const {
    return player.modifiers.tiles;
}

// Linux XP2 RVA 0x28e0b60
Id Bonuses::GetPillageDistrictModifiers() const {
    return player.modifiers.pillage_district;
}

// Linux XP2 RVA 0x28e0b70
Id Bonuses::GetPillageImprovementModifiers() const {
    return player.modifiers.pillage_improvement;
}

// Linux XP2 RVA 0x2c49690
bool Bonuses::GetIgnoreStrategicResourceLevied() const {
    return player.modifiers.ignore_strategic_resource_levied > 0;
}

// Linux XP2 RVA 0x2423c00
void Bonuses::SetCombatAdjacency(bool enable) {
    player.military_combat_adjacency = enable;
}

// Linux XP2 RVA 0x242c280
void Bonuses::SetMoveCapitalDistrict(Id district) {
    player.move_capital_district = district;
}

// Linux XP2 RVA 0x242c2a0
void Bonuses::SetMoveCapitalProject(Id project) {
    player.move_capital_project = project;
}

// Linux XP2 RVA 0x285fdb0
Id Bonuses::GetMoveCapitalProject() const {
    return player.move_capital_project;
}

// Linux XP2 RVA 0x28607b0
Id Bonuses::GetMoveCapitalDistict() const {
    return player.move_capital_district;
}

// Linux XP2 RVA 0x242c4c0
void Bonuses::ChangGreatPersonFavorModifier(Id amount) {
    change(great_person_favor, amount);
}

// Linux XP2 RVA 0x2b352b0
Id Bonuses::GetGreatPersonFavorModifier() const {
    return great_person_favor;
}

// Linux XP2 RVA 0x242cc50
void Bonuses::SetFoundForeignContinentCityAddUnitClasses(Id type) {
    player.foreign_continent_units.push_back(type);
}

// Linux XP2 RVA 0x2b32640
void Bonuses::RemoveFoundForeignContinentCityAddUnitClasses(Id type) {
    auto& list = player.foreign_continent_units;
    if (std::ranges::find(list, type) != list.end()) list.pop_back();
}

// Linux XP2 RVA 0x2b35270
std::vector<Id> Bonuses::GetFoundForeignContinentCityAddUnitClasses() const {
    return player.foreign_continent_units;
}

// Linux XP2 RVA 0x242b600
void Bonuses::SetDistrictAddNavalUnits(Id type) {
    player.naval_districts.push_back(type);
}

// Linux XP2 RVA 0x2b326b0
void Bonuses::RemoveDistrictAddNavalUnits(Id type) {
    auto& list = player.naval_districts;
    if (std::ranges::find(list, type) != list.end()) list.pop_back();
}

// Linux XP2 RVA 0x2b35290
std::vector<Id> Bonuses::GetDistrictAddNavalUnitsArray() const {
    return player.naval_districts;
}

// Linux XP2 RVA 0x2b31290
bool Bonuses::GetDistrictAddNavalUnits(Id district) const {
    const auto& list = player.naval_districts;
    return std::ranges::find(list, district) != list.end();
}

// Linux XP2 RVA 0x212a220
Id PlayerEvents::GetHomeContinent() const { return cities.home_continent; }

// Linux XP2 RVA 0x2b31280
Id PlayerEvents::GetCapitalContinent() const { return GetHomeContinent(); }

// Linux XP2 RVA 0x2bf1450
void PlayerEvents::CityDestroyed(Id, const CitySite*) const {
    // The rules entry point only queries the editor and ignores the result.
    if (world_builder_active) (void)world_builder_active();
}

// Linux XP2 RVA 0x2b30110
void PlayerEvents::OnCityDestroyed(const CitySite* city) const {
    CityDestroyed(bonuses.player.id, city);
}

// Linux XP2 RVA 0x2b301a0
void PlayerEvents::OnPlayerLevyMilitary(Id sender, Id target) const {
    if (sender != bonuses.player.id) return;
    for (Id i = 0; i < bonuses.player.modifiers.levy_tokens; ++i) give_token(target);
}

// Linux XP2 RVA 0x2b301f0
void PlayerEvents::OnPlayerGoldenAgeChanged(Id owner, bool started) const {
    const auto amount = bonuses.player.modifiers.golden_age_routes;
    if (amount > 0 && started && owner == bonuses.player.id)
        trade.ChangeOutgoingRouteCapacity(amount);
}

// Linux XP2 RVA 0x2b30220
void PlayerEvents::OnCityFoundedNewContinent(const CitySite* site, Id continent) const {
    if (!site || GetCapitalContinent() == continent || site->owner != bonuses.player.id) return;
    const auto amount = bonuses.player.modifiers.foreign_continent_routes;
    if (amount > 0) trade.ChangeOutgoingRouteCapacity(amount);
    const auto classes = bonuses.GetFoundForeignContinentCityAddUnitClasses();
    for (Id promotion : classes) {
        const auto type = stats.GetBestUnitOfPromotionClass(promotion, training);
        create_unit(site->city, type, site->location, 0, false);
    }
}

// Linux XP2 RVA 0x2b30340
void PlayerEvents::OnDistrictConstructed(const DistrictSite* site, bool constructed) const {
    if (!site || site->owner != bonuses.player.id || !constructed) return;
    if (bonuses.GetDistrictAddNavalUnitsArray().empty() ||
        !bonuses.GetDistrictAddNavalUnits(site->district)) return;
    const auto type = stats.GetBestUnitOfDomain(0, training);
    create_unit(site->city, type, site->location, 0, false);
}

// Linux XP2 RVA 0x2b30400
void PlayerEvents::OnGreatPersonCreated(const Id* owner) const {
    if (!owner || *owner != bonuses.player.id || bonuses.GetGreatPersonFavorModifier() <= 0) return;
    const Id raw = static_cast<Id>(static_cast<Hash>(bonuses.GetGreatPersonFavorModifier()) << 8);
    stats.congress.ChangeDiplomaticFavor(speed.AdjustForGameSpeed(raw) >> 8, 8);
}

// Linux XP2 RVA 0x234e2a0
bool AdjustPlayerCityTiles::Initialize(const BonusArguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234e320
bool AdjustPlayerCityTiles::Apply(Bonuses& target) const {
    target.ChangeNumberOfModifiedCityTiles(amount);
    return true;
}

// Linux XP2 RVA 0x234e340
bool AdjustPlayerCityTiles::Remove(Bonuses& target) const {
    target.ChangeNumberOfModifiedCityTiles(negative(amount));
    return true;
}

// Linux XP2 RVA 0x23a96e0
bool AdjustUnitPillageDistrictModifier::Initialize(const BonusArguments& args) {
    context = args.context;
    amount = pillage_amount(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a97c0
bool AdjustUnitPillageDistrictModifier::Apply(Bonuses& target) const {
    target.ChangePillageDistrictModifiers(amount);
    return true;
}

// Linux XP2 RVA 0x23a97e0
bool AdjustUnitPillageDistrictModifier::Remove(Bonuses& target) const {
    target.ChangePillageDistrictModifiers(negative(amount));
    return true;
}

// Linux XP2 RVA 0x23a9820
bool AdjustUnitPillageImprovementModifier::Initialize(const BonusArguments& args) {
    amount = pillage_amount(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a98b0
bool AdjustUnitPillageImprovementModifier::Apply(Bonuses& target) const {
    target.ChangePillageImprovementModifiers(amount);
    return true;
}

// Linux XP2 RVA 0x23a98d0
bool AdjustUnitPillageImprovementModifier::Remove(Bonuses& target) const {
    target.ChangePillageImprovementModifiers(negative(amount));
    return true;
}

// Linux XP2 RVA 0x23d3c80
bool AdjustPlayerHealingFromDispersal::Initialize(const BonusArguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d3d00
bool AdjustPlayerHealingFromDispersal::Apply(Bonuses& target) const {
    target.ChangeHealingFromDispersal(amount);
    return false;
}

// Linux XP2 RVA 0x23d3d20
bool AdjustPlayerHealingFromDispersal::Remove(Bonuses& target) const {
    target.ChangeHealingFromDispersal(negative(amount));
    return true;
}

// Linux XP2 RVA 0x23dc860
bool FoundForeignContinentCityTradeRouteCapacity::Initialize(const BonusArguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23dc8e0
bool FoundForeignContinentCityTradeRouteCapacity::Apply(Bonuses& target) const {
    target.ChangeFoundForeignContinentCityTradeRoute(amount);
    return true;
}

// Linux XP2 RVA 0x23dc900
bool FoundForeignContinentCityTradeRouteCapacity::Remove(Bonuses& target) const {
    target.ChangeFoundForeignContinentCityTradeRoute(negative(amount));
    return true;
}

// Linux XP2 RVA 0x23dc920
bool FoundForeignContinentCityTradeRouteCapacity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23dc970
bool GoldenAgeTradeRouteCapacity::Initialize(const BonusArguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23dc9f0
bool GoldenAgeTradeRouteCapacity::Apply(Bonuses& target) const {
    target.ChangeGoldenAgeAddTradeRoute(amount);
    return true;
}

// Linux XP2 RVA 0x23dca10
bool GoldenAgeTradeRouteCapacity::Remove(Bonuses& target) const {
    target.ChangeGoldenAgeAddTradeRoute(negative(amount));
    return true;
}

// Linux XP2 RVA 0x23dca30
bool GoldenAgeTradeRouteCapacity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23dce30
bool GrantInfluenceTokenLevyMilitary::Initialize(const BonusArguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23dceb0
bool GrantInfluenceTokenLevyMilitary::Apply(Bonuses& target) const {
    target.ChangeModifiedLevyTokens(amount);
    return false;
}

// Linux XP2 RVA 0x23dced0
bool GrantInfluenceTokenLevyMilitary::Remove(Bonuses&) const {
    return false;
}

// Linux XP2 RVA 0x23dcee0
bool GrantInfluenceTokenLevyMilitary::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x23d3b70
bool AdjustPlayerGreatPersonFavorModifier::Initialize(const BonusArguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d3bf0
bool AdjustPlayerGreatPersonFavorModifier::Apply(Bonuses& target) const {
    target.ChangGreatPersonFavorModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d3c20
bool AdjustPlayerGreatPersonFavorModifier::Remove(Bonuses& target) const {
    target.ChangGreatPersonFavorModifier(negative(amount));
    return true;
}

// Linux XP2 RVA 0x23d3c50
bool AdjustPlayerGreatPersonFavorModifier::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x236a0b0
bool GrantCombatAdjacency::Initialize(const BonusArguments& args) {
    enable = args.enable;
    return true;
}

// Linux XP2 RVA 0x236a110
bool GrantCombatAdjacency::Apply(Bonuses& target) const {
    target.SetCombatAdjacency(enable);
    return true;
}

// Linux XP2 RVA 0x236a130
bool GrantCombatAdjacency::Remove(Bonuses&) const {
    return false;
}

// Linux XP2 RVA 0x236a140
bool GrantCombatAdjacency::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x23cfc00
bool AdjustDistrictAddNavalUnit::Initialize(const BonusArguments& args) {
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x23cfc70
bool AdjustDistrictAddNavalUnit::Apply(Bonuses& target) const {
    target.SetDistrictAddNavalUnits(district);
    return true;
}

// Linux XP2 RVA 0x23cfc90
bool AdjustDistrictAddNavalUnit::Remove(Bonuses& target) const {
    target.RemoveDistrictAddNavalUnits(district);
    return true;
}

// Linux XP2 RVA 0x23cfcb0
bool AdjustDistrictAddNavalUnit::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d6b60
bool AdjustSettledForeignContinentUnitClass::Initialize(const BonusArguments& args) {
    promotion = args.promotion_class;
    return true;
}

// Linux XP2 RVA 0x23d6bd0
bool AdjustSettledForeignContinentUnitClass::Apply(Bonuses& target) const {
    target.SetFoundForeignContinentCityAddUnitClasses(promotion);
    return true;
}

// Linux XP2 RVA 0x23d6bf0
bool AdjustSettledForeignContinentUnitClass::Remove(Bonuses& target) const {
    target.RemoveFoundForeignContinentCityAddUnitClasses(promotion);
    return true;
}

// Linux XP2 RVA 0x23d6c10
bool AdjustSettledForeignContinentUnitClass::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d31a0
bool AdjustPlayerCapital::Initialize(const BonusArguments& args) {
    district = args.district;
    project = args.project;
    return true;
}

// Linux XP2 RVA 0x23d3250
bool AdjustPlayerCapital::Apply(Bonuses& target) const {
    if (district != -1) target.SetMoveCapitalDistrict(district);
    if (project != -1) target.SetMoveCapitalProject(project);
    return true;
}

// Linux XP2 RVA 0x23d3290
bool AdjustPlayerCapital::Remove(Bonuses& target) const {
    if (district != -1) target.SetMoveCapitalDistrict(-1);
    if (project != -1) target.SetMoveCapitalProject(-1);
    return true;
}

// Linux XP2 RVA 0x23d8030
bool AdjustUnitIgnoreStrategicResourceLevied::Initialize(const BonusArguments& args) {
    ignore = args.ignore;
    return true;
}

// Linux XP2 RVA 0x23d8090
bool AdjustUnitIgnoreStrategicResourceLevied::Apply(Bonuses& target) const {
    target.ChangeIgnoreStrategicResourceLevied(ignore ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d80c0
bool AdjustUnitIgnoreStrategicResourceLevied::Remove(Bonuses& target) const {
    target.ChangeIgnoreStrategicResourceLevied(ignore ? -1 : 1);
    return true;
}

} // namespace c6::player_effects

#if 0 // XP2 scaffold
// GameCore::Player::Bonuses
// XP2 pending 0x2a56710
c6::player_effects::BonusComponent::~BonusComponent() {
    /* XP2 assembly
    0x2a56710: push   r14
    0x2a56712: push   rbx
    0x2a56713: push   rax
    0x2a56714: mov    rbx,rdi
    0x2a56717: mov    rax,QWORD PTR [rip+0x10c8932]        # 3b1f050 <vtable for GameCore::Player::Bonuses+0x49620>
    0x2a5671e: add    rax,0x10
    0x2a56722: mov    QWORD PTR [rbx],rax
    0x2a56725: call   1f0ae60 <GameCore::Player::Bonuses::Uninitialize()@plt>
    0x2a5672a: lea    rdi,[rbx+0xb0]
    0x2a56731: call   1f66c20 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Bonuses>::~FAutoVariable()@plt>
    0x2a56736: lea    rdi,[rbx+0x18]
    0x2a5673a: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a5673f: mov    rdi,rbx
    0x2a56742: add    rsp,0x8
    0x2a56746: pop    rbx
    0x2a56747: pop    r14
    0x2a56749: jmp    1e51380 <GameCore::Player::Component::IInstance::~IInstance()@plt>
    0x2a5674e: mov    r14,rax
    0x2a56751: lea    rdi,[rbx+0xb0]
    0x2a56758: call   1f66c20 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Bonuses>::~FAutoVariable()@plt>
    0x2a5675d: lea    rdi,[rbx+0x18]
    0x2a56761: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a56766: mov    rdi,rbx
    0x2a56769: call   1e51380 <GameCore::Player::Component::IInstance::~IInstance()@plt>
    0x2a5676e: mov    rdi,r14
    0x2a56771: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2a56710";
}
// XP2 pending 0x2a56780
c6::player_effects::BonusComponent::~BonusComponent() {
    /* XP2 assembly
    0x2a56780: push   rbx
    0x2a56781: mov    rbx,rdi
    0x2a56784: call   1f81690 <GameCore::Player::Bonuses::~Bonuses()@plt>
    0x2a56789: mov    rdi,rbx
    0x2a5678c: pop    rbx
    0x2a5678d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2a56780";
}
// XP2 pending 0x2a567a0
GameCore::Player::Bonuses & c6::player_effects::BonusComponent::operator=(const GameCore::Player::Bonuses & rhs) {
    /* XP2 assembly
    0x2a567a0: push   rbx
    0x2a567a1: mov    rbx,rdi
    0x2a567a4: lea    rdi,[rbx+0xb0]
    0x2a567ab: add    rsi,0xc0
    0x2a567b2: call   1f563c0 <void CopyAssignment<eastl::vector<int, eastl::allocator>, FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Bonuses> >(FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Bonuses>&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2a567b7: mov    rax,rbx
    0x2a567ba: pop    rbx
    0x2a567bb: ret
    */
    throw "TODO: reconstruct 0x2a567a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAddNavalUnit
// XP2 pending 0x2437830
c6::player_effects::AdjustDistrictAddNavalUnit::~AdjustDistrictAddNavalUnit() {
    /* XP2 assembly
    0x2437830: push   rbx
    0x2437831: mov    rbx,rdi
    0x2437834: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437839: mov    rdi,rbx
    0x243783c: pop    rbx
    0x243783d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437830";
}
// XP2 pending 0x25f0000
c6::player_effects::AdjustDistrictAddNavalUnit::AdjustDistrictAddNavalUnit() {
    /* XP2 assembly
    0x25f0000: push   rbx
    0x25f0001: mov    rbx,rdi
    0x25f0004: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f0009: mov    rax,QWORD PTR [rip+0x1528908]        # 3b18918 <vtable for GameEffects::Effects::AdjustDistrictAddNavalUnit+0xbf410>
    0x25f0010: add    rax,0x10
    0x25f0014: mov    QWORD PTR [rbx],rax
    0x25f0017: pop    rbx
    0x25f0018: ret
    */
    throw "TODO: reconstruct 0x25f0000";
}
// XP2 pending 0x23cfbe0
const char * c6::player_effects::AdjustDistrictAddNavalUnit::GetTypeName() {
    /* XP2 assembly
    0x23cfbe0: lea    rax,[rip+0xad29b2]        # 2ea2599 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce69>
    0x23cfbe7: ret
    */
    throw "TODO: reconstruct 0x23cfbe0";
}
// XP2 pending 0x23cfbf0
void c6::player_effects::AdjustDistrictAddNavalUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cfbf0: ret
    */
    throw "TODO: reconstruct 0x23cfbf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFlatBonus
// XP2 pending 0x2431c50
c6::player_effects::AdjustFlatBonus::~AdjustFlatBonus() {
    /* XP2 assembly
    0x2431c50: push   rbx
    0x2431c51: mov    rbx,rdi
    0x2431c54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431c59: mov    rdi,rbx
    0x2431c5c: pop    rbx
    0x2431c5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431c50";
}
// XP2 pending 0x2489fa0
c6::player_effects::AdjustFlatBonus::AdjustFlatBonus() {
    /* XP2 assembly
    0x2489fa0: push   rbx
    0x2489fa1: mov    rbx,rdi
    0x2489fa4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2489fa9: mov    rax,QWORD PTR [rip+0x1696aa0]        # 3b20a50 <vtable for GameEffects::Effects::AdjustFlatBonus+0xe33e8>
    0x2489fb0: add    rax,0x10
    0x2489fb4: mov    QWORD PTR [rbx],rax
    0x2489fb7: pop    rbx
    0x2489fb8: ret
    */
    throw "TODO: reconstruct 0x2489fa0";
}
// XP2 pending 0x234c290
const char * c6::player_effects::AdjustFlatBonus::GetTypeName() {
    /* XP2 assembly
    0x234c290: lea    rax,[rip+0xac63a8]        # 2e1263f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb8f>
    0x234c297: ret
    */
    throw "TODO: reconstruct 0x234c290";
}
// XP2 pending 0x234c2a0
void c6::player_effects::AdjustFlatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c2a0: ret
    */
    throw "TODO: reconstruct 0x234c2a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerCapital
// XP2 pending 0x2437d60
c6::player_effects::AdjustPlayerCapital::~AdjustPlayerCapital() {
    /* XP2 assembly
    0x2437d60: push   rbx
    0x2437d61: mov    rbx,rdi
    0x2437d64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437d69: mov    rdi,rbx
    0x2437d6c: pop    rbx
    0x2437d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437d60";
}
// XP2 pending 0x25fd9d0
c6::player_effects::AdjustPlayerCapital::AdjustPlayerCapital() {
    /* XP2 assembly
    0x25fd9d0: push   rbx
    0x25fd9d1: mov    rbx,rdi
    0x25fd9d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fd9d9: mov    rax,QWORD PTR [rip+0x150faf8]        # 3b0d4d8 <vtable for GameEffects::Effects::AdjustPlayerCapital+0xb26d0>
    0x25fd9e0: add    rax,0x10
    0x25fd9e4: mov    QWORD PTR [rbx],rax
    0x25fd9e7: pop    rbx
    0x25fd9e8: ret
    */
    throw "TODO: reconstruct 0x25fd9d0";
}
// XP2 pending 0x23d3180
const char * c6::player_effects::AdjustPlayerCapital::GetTypeName() {
    /* XP2 assembly
    0x23d3180: lea    rax,[rip+0xacfefd]        # 2ea3084 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd954>
    0x23d3187: ret
    */
    throw "TODO: reconstruct 0x23d3180";
}
// XP2 pending 0x23d3190
void c6::player_effects::AdjustPlayerCapital::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3190: ret
    */
    throw "TODO: reconstruct 0x23d3190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerCityTiles
// XP2 pending 0x2431fe0
c6::player_effects::AdjustPlayerCityTiles::~AdjustPlayerCityTiles() {
    /* XP2 assembly
    0x2431fe0: push   rbx
    0x2431fe1: mov    rbx,rdi
    0x2431fe4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431fe9: mov    rdi,rbx
    0x2431fec: pop    rbx
    0x2431fed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431fe0";
}
// XP2 pending 0x24936c0
c6::player_effects::AdjustPlayerCityTiles::AdjustPlayerCityTiles() {
    /* XP2 assembly
    0x24936c0: push   rbx
    0x24936c1: mov    rbx,rdi
    0x24936c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24936c9: mov    rax,QWORD PTR [rip+0x167dae8]        # 3b111b8 <vtable for GameEffects::Effects::AdjustPlayerCityTiles+0xd29c0>
    0x24936d0: add    rax,0x10
    0x24936d4: mov    QWORD PTR [rbx],rax
    0x24936d7: pop    rbx
    0x24936d8: ret
    */
    throw "TODO: reconstruct 0x24936c0";
}
// XP2 pending 0x234e280
const char * c6::player_effects::AdjustPlayerCityTiles::GetTypeName() {
    /* XP2 assembly
    0x234e280: lea    rax,[rip+0xb49c28]        # 2e97eaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x277f>
    0x234e287: ret
    */
    throw "TODO: reconstruct 0x234e280";
}
// XP2 pending 0x234e290
void c6::player_effects::AdjustPlayerCityTiles::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e290: ret
    */
    throw "TODO: reconstruct 0x234e290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier
// XP2 pending 0x2437e60
c6::player_effects::AdjustPlayerGreatPersonFavorModifier::~AdjustPlayerGreatPersonFavorModifier() {
    /* XP2 assembly
    0x2437e60: push   rbx
    0x2437e61: mov    rbx,rdi
    0x2437e64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437e69: mov    rdi,rbx
    0x2437e6c: pop    rbx
    0x2437e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437e60";
}
// XP2 pending 0x2600030
c6::player_effects::AdjustPlayerGreatPersonFavorModifier::AdjustPlayerGreatPersonFavorModifier() {
    /* XP2 assembly
    0x2600030: push   rbx
    0x2600031: mov    rbx,rdi
    0x2600034: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2600039: mov    rax,QWORD PTR [rip+0x150b2a8]        # 3b0b2e8 <vtable for GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier+0xb0060>
    0x2600040: add    rax,0x10
    0x2600044: mov    QWORD PTR [rbx],rax
    0x2600047: pop    rbx
    0x2600048: ret
    */
    throw "TODO: reconstruct 0x2600030";
}
// XP2 pending 0x23d3b50
const char * c6::player_effects::AdjustPlayerGreatPersonFavorModifier::GetTypeName() {
    /* XP2 assembly
    0x23d3b50: lea    rax,[rip+0xacf652]        # 2ea31a9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xda79>
    0x23d3b57: ret
    */
    throw "TODO: reconstruct 0x23d3b50";
}
// XP2 pending 0x23d3b60
void c6::player_effects::AdjustPlayerGreatPersonFavorModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3b60: ret
    */
    throw "TODO: reconstruct 0x23d3b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerHealingFromDispersal
// XP2 pending 0x2437e80
c6::player_effects::AdjustPlayerHealingFromDispersal::~AdjustPlayerHealingFromDispersal() {
    /* XP2 assembly
    0x2437e80: push   rbx
    0x2437e81: mov    rbx,rdi
    0x2437e84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437e89: mov    rdi,rbx
    0x2437e8c: pop    rbx
    0x2437e8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437e80";
}
// XP2 pending 0x2600590
c6::player_effects::AdjustPlayerHealingFromDispersal::AdjustPlayerHealingFromDispersal() {
    /* XP2 assembly
    0x2600590: push   rbx
    0x2600591: mov    rbx,rdi
    0x2600594: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2600599: mov    rax,QWORD PTR [rip+0x1515468]        # 3b15a08 <vtable for GameEffects::Effects::AdjustPlayerHealingFromDispersal+0xba6e0>
    0x26005a0: add    rax,0x10
    0x26005a4: mov    QWORD PTR [rbx],rax
    0x26005a7: pop    rbx
    0x26005a8: ret
    */
    throw "TODO: reconstruct 0x2600590";
}
// XP2 pending 0x23d3c60
const char * c6::player_effects::AdjustPlayerHealingFromDispersal::GetTypeName() {
    /* XP2 assembly
    0x23d3c60: lea    rax,[rip+0xa3edd2]        # 2e12a39 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf89>
    0x23d3c67: ret
    */
    throw "TODO: reconstruct 0x23d3c60";
}
// XP2 pending 0x23d3c70
void c6::player_effects::AdjustPlayerHealingFromDispersal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3c70: ret
    */
    throw "TODO: reconstruct 0x23d3c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSettledForeignContinentUnitClass
// XP2 pending 0x2438300
c6::player_effects::AdjustSettledForeignContinentUnitClass::~AdjustSettledForeignContinentUnitClass() {
    /* XP2 assembly
    0x2438300: push   rbx
    0x2438301: mov    rbx,rdi
    0x2438304: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438309: mov    rdi,rbx
    0x243830c: pop    rbx
    0x243830d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438300";
}
// XP2 pending 0x260c7c0
c6::player_effects::AdjustSettledForeignContinentUnitClass::AdjustSettledForeignContinentUnitClass() {
    /* XP2 assembly
    0x260c7c0: push   rbx
    0x260c7c1: mov    rbx,rdi
    0x260c7c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x260c7c9: mov    rax,QWORD PTR [rip+0x1510e30]        # 3b1d600 <vtable for GameEffects::Effects::AdjustSettledForeignContinentUnitClass+0xc0c58>
    0x260c7d0: add    rax,0x10
    0x260c7d4: mov    QWORD PTR [rbx],rax
    0x260c7d7: pop    rbx
    0x260c7d8: ret
    */
    throw "TODO: reconstruct 0x260c7c0";
}
// XP2 pending 0x23d6b40
const char * c6::player_effects::AdjustSettledForeignContinentUnitClass::GetTypeName() {
    /* XP2 assembly
    0x23d6b40: lea    rax,[rip+0xacce4d]        # 2ea3994 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe264>
    0x23d6b47: ret
    */
    throw "TODO: reconstruct 0x23d6b40";
}
// XP2 pending 0x23d6b50
void c6::player_effects::AdjustSettledForeignContinentUnitClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6b50: ret
    */
    throw "TODO: reconstruct 0x23d6b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied
// XP2 pending 0x24385d0
c6::player_effects::AdjustUnitIgnoreStrategicResourceLevied::~AdjustUnitIgnoreStrategicResourceLevied() {
    /* XP2 assembly
    0x24385d0: push   rbx
    0x24385d1: mov    rbx,rdi
    0x24385d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24385d9: mov    rdi,rbx
    0x24385dc: pop    rbx
    0x24385dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24385d0";
}
// XP2 pending 0x26138a0
c6::player_effects::AdjustUnitIgnoreStrategicResourceLevied::AdjustUnitIgnoreStrategicResourceLevied() {
    /* XP2 assembly
    0x26138a0: push   rbx
    0x26138a1: mov    rbx,rdi
    0x26138a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26138a9: mov    rax,QWORD PTR [rip+0x14f5a30]        # 3b092e0 <vtable for GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied+0xabc18>
    0x26138b0: add    rax,0x10
    0x26138b4: mov    QWORD PTR [rbx],rax
    0x26138b7: pop    rbx
    0x26138b8: ret
    */
    throw "TODO: reconstruct 0x26138a0";
}
// XP2 pending 0x23d8010
const char * c6::player_effects::AdjustUnitIgnoreStrategicResourceLevied::GetTypeName() {
    /* XP2 assembly
    0x23d8010: lea    rax,[rip+0xacbd3e]        # 2ea3d55 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe625>
    0x23d8017: ret
    */
    throw "TODO: reconstruct 0x23d8010";
}
// XP2 pending 0x23d8020
void c6::player_effects::AdjustUnitIgnoreStrategicResourceLevied::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8020: ret
    */
    throw "TODO: reconstruct 0x23d8020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPillageDistrictModifier
// XP2 pending 0x24365a0
c6::player_effects::AdjustUnitPillageDistrictModifier::~AdjustUnitPillageDistrictModifier() {
    /* XP2 assembly
    0x24365a0: push   rbx
    0x24365a1: mov    rbx,rdi
    0x24365a4: mov    rax,QWORD PTR [rip+0x16d0e05]        # 3b073b0 <vtable for GameEffects::Effects::AdjustUnitPillageDistrictModifier+0xb3628>
    0x24365ab: add    rax,0x10
    0x24365af: mov    QWORD PTR [rbx],rax
    0x24365b2: lea    rdi,[rbx+0x8]
    0x24365b6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24365bb: mov    rdi,rbx
    0x24365be: pop    rbx
    0x24365bf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24365a0";
}
// XP2 pending 0x24365d0
c6::player_effects::AdjustUnitPillageDistrictModifier::~AdjustUnitPillageDistrictModifier() {
    /* XP2 assembly
    0x24365d0: push   rbx
    0x24365d1: mov    rbx,rdi
    0x24365d4: call   1fb60f0 <GameEffects::Effects::AdjustUnitPillageDistrictModifier::~AdjustUnitPillageDistrictModifier()@plt>
    0x24365d9: mov    rdi,rbx
    0x24365dc: pop    rbx
    0x24365dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24365d0";
}
// XP2 pending 0x2595e00
c6::player_effects::AdjustUnitPillageDistrictModifier::AdjustUnitPillageDistrictModifier() {
    /* XP2 assembly
    0x2595e00: push   rbx
    0x2595e01: mov    rbx,rdi
    0x2595e04: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2595e09: mov    rax,QWORD PTR [rip+0x15715a0]        # 3b073b0 <vtable for GameEffects::Effects::AdjustUnitPillageDistrictModifier+0xb3628>
    0x2595e10: add    rax,0x10
    0x2595e14: mov    QWORD PTR [rbx],rax
    0x2595e17: xorps  xmm0,xmm0
    0x2595e1a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2595e1e: pop    rbx
    0x2595e1f: ret
    */
    throw "TODO: reconstruct 0x2595e00";
}
// XP2 pending 0x23a96c0
const char * c6::player_effects::AdjustUnitPillageDistrictModifier::GetTypeName() {
    /* XP2 assembly
    0x23a96c0: lea    rax,[rip+0xa697d8]        # 2e12e9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x13ef>
    0x23a96c7: ret
    */
    throw "TODO: reconstruct 0x23a96c0";
}
// XP2 pending 0x23a96d0
void c6::player_effects::AdjustUnitPillageDistrictModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a96d0: ret
    */
    throw "TODO: reconstruct 0x23a96d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPillageImprovementModifier
// XP2 pending 0x24365f0
c6::player_effects::AdjustUnitPillageImprovementModifier::~AdjustUnitPillageImprovementModifier() {
    /* XP2 assembly
    0x24365f0: push   rbx
    0x24365f1: mov    rbx,rdi
    0x24365f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24365f9: mov    rdi,rbx
    0x24365fc: pop    rbx
    0x24365fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24365f0";
}
// XP2 pending 0x2596360
c6::player_effects::AdjustUnitPillageImprovementModifier::AdjustUnitPillageImprovementModifier() {
    /* XP2 assembly
    0x2596360: push   rbx
    0x2596361: mov    rbx,rdi
    0x2596364: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2596369: mov    rax,QWORD PTR [rip+0x1581488]        # 3b177f8 <vtable for GameEffects::Effects::AdjustUnitPillageImprovementModifier+0xc39d0>
    0x2596370: add    rax,0x10
    0x2596374: mov    QWORD PTR [rbx],rax
    0x2596377: pop    rbx
    0x2596378: ret
    */
    throw "TODO: reconstruct 0x2596360";
}
// XP2 pending 0x23a9800
const char * c6::player_effects::AdjustUnitPillageImprovementModifier::GetTypeName() {
    /* XP2 assembly
    0x23a9800: lea    rax,[rip+0xa69afe]        # 2e13305 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1855>
    0x23a9807: ret
    */
    throw "TODO: reconstruct 0x23a9800";
}
// XP2 pending 0x23a9810
void c6::player_effects::AdjustUnitPillageImprovementModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9810: ret
    */
    throw "TODO: reconstruct 0x23a9810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity
// XP2 pending 0x2438b00
c6::player_effects::FoundForeignContinentCityTradeRouteCapacity::~FoundForeignContinentCityTradeRouteCapacity() {
    /* XP2 assembly
    0x2438b00: push   rbx
    0x2438b01: mov    rbx,rdi
    0x2438b04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438b09: mov    rdi,rbx
    0x2438b0c: pop    rbx
    0x2438b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438b00";
}
// XP2 pending 0x261da60
c6::player_effects::FoundForeignContinentCityTradeRouteCapacity::FoundForeignContinentCityTradeRouteCapacity() {
    /* XP2 assembly
    0x261da60: push   rbx
    0x261da61: mov    rbx,rdi
    0x261da64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261da69: mov    rax,QWORD PTR [rip+0x14edca8]        # 3b0b718 <vtable for GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity+0xaccc0>
    0x261da70: add    rax,0x10
    0x261da74: mov    QWORD PTR [rbx],rax
    0x261da77: pop    rbx
    0x261da78: ret
    */
    throw "TODO: reconstruct 0x261da60";
}
// XP2 pending 0x23dc820
const char * c6::player_effects::FoundForeignContinentCityTradeRouteCapacity::GetTypeName() {
    /* XP2 assembly
    0x23dc820: lea    rax,[rip+0xac7c62]        # 2ea4489 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed59>
    0x23dc827: ret
    */
    throw "TODO: reconstruct 0x23dc820";
}
// XP2 pending 0x23dc830
void c6::player_effects::FoundForeignContinentCityTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dc830: push   rax
    0x23dc831: lea    rsi,[rip+0xabc37e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23dc838: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23dc83d: lea    rsi,[rip+0xba3ca8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23dc844: mov    rdi,rax
    0x23dc847: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23dc84c: mov    rdi,rax
    0x23dc84f: pop    rax
    0x23dc850: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23dc830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GoldenAgeTradeRouteCapacity
// XP2 pending 0x2438b20
c6::player_effects::GoldenAgeTradeRouteCapacity::~GoldenAgeTradeRouteCapacity() {
    /* XP2 assembly
    0x2438b20: push   rbx
    0x2438b21: mov    rbx,rdi
    0x2438b24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438b29: mov    rdi,rbx
    0x2438b2c: pop    rbx
    0x2438b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438b20";
}
// XP2 pending 0x261dfc0
c6::player_effects::GoldenAgeTradeRouteCapacity::GoldenAgeTradeRouteCapacity() {
    /* XP2 assembly
    0x261dfc0: push   rbx
    0x261dfc1: mov    rbx,rdi
    0x261dfc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261dfc9: mov    rax,QWORD PTR [rip+0x14e88f0]        # 3b068c0 <vtable for GameEffects::Effects::GoldenAgeTradeRouteCapacity+0xa7dc8>
    0x261dfd0: add    rax,0x10
    0x261dfd4: mov    QWORD PTR [rbx],rax
    0x261dfd7: pop    rbx
    0x261dfd8: ret
    */
    throw "TODO: reconstruct 0x261dfc0";
}
// XP2 pending 0x23dc930
const char * c6::player_effects::GoldenAgeTradeRouteCapacity::GetTypeName() {
    /* XP2 assembly
    0x23dc930: lea    rax,[rip+0xac7b87]        # 2ea44be <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed8e>
    0x23dc937: ret
    */
    throw "TODO: reconstruct 0x23dc930";
}
// XP2 pending 0x23dc940
void c6::player_effects::GoldenAgeTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dc940: push   rax
    0x23dc941: lea    rsi,[rip+0xabc26e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23dc948: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23dc94d: lea    rsi,[rip+0xba3b98]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23dc954: mov    rdi,rax
    0x23dc957: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23dc95c: mov    rdi,rax
    0x23dc95f: pop    rax
    0x23dc960: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23dc940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCombatAdjacency
// XP2 pending 0x2434430
c6::player_effects::GrantCombatAdjacency::~GrantCombatAdjacency() {
    /* XP2 assembly
    0x2434430: push   rbx
    0x2434431: mov    rbx,rdi
    0x2434434: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434439: mov    rdi,rbx
    0x243443c: pop    rbx
    0x243443d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434430";
}
// XP2 pending 0x24e4460
c6::player_effects::GrantCombatAdjacency::GrantCombatAdjacency() {
    /* XP2 assembly
    0x24e4460: push   rbx
    0x24e4461: mov    rbx,rdi
    0x24e4464: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e4469: mov    rax,QWORD PTR [rip+0x1635020]        # 3b19490 <vtable for GameEffects::Effects::GrantCombatAdjacency+0xd1498>
    0x24e4470: add    rax,0x10
    0x24e4474: mov    QWORD PTR [rbx],rax
    0x24e4477: pop    rbx
    0x24e4478: ret
    */
    throw "TODO: reconstruct 0x24e4460";
}
// XP2 pending 0x236a090
const char * c6::player_effects::GrantCombatAdjacency::GetTypeName() {
    /* XP2 assembly
    0x236a090: lea    rax,[rip+0xaa98f2]        # 2e13989 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ed9>
    0x236a097: ret
    */
    throw "TODO: reconstruct 0x236a090";
}
// XP2 pending 0x236a0a0
void c6::player_effects::GrantCombatAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236a0a0: ret
    */
    throw "TODO: reconstruct 0x236a0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantInfluenceTokenLevyMilitary
// XP2 pending 0x2438b80
c6::player_effects::GrantInfluenceTokenLevyMilitary::~GrantInfluenceTokenLevyMilitary() {
    /* XP2 assembly
    0x2438b80: push   rbx
    0x2438b81: mov    rbx,rdi
    0x2438b84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438b89: mov    rdi,rbx
    0x2438b8c: pop    rbx
    0x2438b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438b80";
}
// XP2 pending 0x261efc0
c6::player_effects::GrantInfluenceTokenLevyMilitary::GrantInfluenceTokenLevyMilitary() {
    /* XP2 assembly
    0x261efc0: push   rbx
    0x261efc1: mov    rbx,rdi
    0x261efc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261efc9: mov    rax,QWORD PTR [rip+0x14f19d0]        # 3b109a0 <vtable for GameEffects::Effects::GrantInfluenceTokenLevyMilitary+0xb1cc8>
    0x261efd0: add    rax,0x10
    0x261efd4: mov    QWORD PTR [rbx],rax
    0x261efd7: pop    rbx
    0x261efd8: ret
    */
    throw "TODO: reconstruct 0x261efc0";
}
// XP2 pending 0x23dcdf0
const char * c6::player_effects::GrantInfluenceTokenLevyMilitary::GetTypeName() {
    /* XP2 assembly
    0x23dcdf0: lea    rax,[rip+0xac76f4]        # 2ea44eb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xedbb>
    0x23dcdf7: ret
    */
    throw "TODO: reconstruct 0x23dcdf0";
}
// XP2 pending 0x23dce00
void c6::player_effects::GrantInfluenceTokenLevyMilitary::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dce00: push   rax
    0x23dce01: lea    rsi,[rip+0xabbdae]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23dce08: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23dce0d: lea    rsi,[rip+0xba36d8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23dce14: mov    rdi,rax
    0x23dce17: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23dce1c: mov    rdi,rax
    0x23dce1f: pop    rax
    0x23dce20: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23dce00";
}
#endif // XP2 scaffold
