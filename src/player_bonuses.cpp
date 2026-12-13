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
    throw "TODO: reconstruct 0x2a56710";
}
// XP2 pending 0x2a56780
c6::player_effects::BonusComponent::~BonusComponent() {
    throw "TODO: reconstruct 0x2a56780";
}
// XP2 pending 0x2a567a0
GameCore::Player::Bonuses & c6::player_effects::BonusComponent::operator=(const GameCore::Player::Bonuses & rhs) {
    throw "TODO: reconstruct 0x2a567a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAddNavalUnit
// XP2 pending 0x2437830
c6::player_effects::AdjustDistrictAddNavalUnit::~AdjustDistrictAddNavalUnit() {
    throw "TODO: reconstruct 0x2437830";
}
// XP2 pending 0x25f0000
c6::player_effects::AdjustDistrictAddNavalUnit::AdjustDistrictAddNavalUnit() {
    throw "TODO: reconstruct 0x25f0000";
}
// XP2 pending 0x23cfbe0
const char * c6::player_effects::AdjustDistrictAddNavalUnit::GetTypeName() {
    throw "TODO: reconstruct 0x23cfbe0";
}
// XP2 pending 0x23cfbf0
void c6::player_effects::AdjustDistrictAddNavalUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cfbf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFlatBonus
// XP2 pending 0x2431c50
c6::player_effects::AdjustFlatBonus::~AdjustFlatBonus() {
    throw "TODO: reconstruct 0x2431c50";
}
// XP2 pending 0x2489fa0
c6::player_effects::AdjustFlatBonus::AdjustFlatBonus() {
    throw "TODO: reconstruct 0x2489fa0";
}
// XP2 pending 0x234c290
const char * c6::player_effects::AdjustFlatBonus::GetTypeName() {
    throw "TODO: reconstruct 0x234c290";
}
// XP2 pending 0x234c2a0
void c6::player_effects::AdjustFlatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234c2a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerCapital
// XP2 pending 0x2437d60
c6::player_effects::AdjustPlayerCapital::~AdjustPlayerCapital() {
    throw "TODO: reconstruct 0x2437d60";
}
// XP2 pending 0x25fd9d0
c6::player_effects::AdjustPlayerCapital::AdjustPlayerCapital() {
    throw "TODO: reconstruct 0x25fd9d0";
}
// XP2 pending 0x23d3180
const char * c6::player_effects::AdjustPlayerCapital::GetTypeName() {
    throw "TODO: reconstruct 0x23d3180";
}
// XP2 pending 0x23d3190
void c6::player_effects::AdjustPlayerCapital::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d3190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerCityTiles
// XP2 pending 0x2431fe0
c6::player_effects::AdjustPlayerCityTiles::~AdjustPlayerCityTiles() {
    throw "TODO: reconstruct 0x2431fe0";
}
// XP2 pending 0x24936c0
c6::player_effects::AdjustPlayerCityTiles::AdjustPlayerCityTiles() {
    throw "TODO: reconstruct 0x24936c0";
}
// XP2 pending 0x234e280
const char * c6::player_effects::AdjustPlayerCityTiles::GetTypeName() {
    throw "TODO: reconstruct 0x234e280";
}
// XP2 pending 0x234e290
void c6::player_effects::AdjustPlayerCityTiles::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234e290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier
// XP2 pending 0x2437e60
c6::player_effects::AdjustPlayerGreatPersonFavorModifier::~AdjustPlayerGreatPersonFavorModifier() {
    throw "TODO: reconstruct 0x2437e60";
}
// XP2 pending 0x2600030
c6::player_effects::AdjustPlayerGreatPersonFavorModifier::AdjustPlayerGreatPersonFavorModifier() {
    throw "TODO: reconstruct 0x2600030";
}
// XP2 pending 0x23d3b50
const char * c6::player_effects::AdjustPlayerGreatPersonFavorModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23d3b50";
}
// XP2 pending 0x23d3b60
void c6::player_effects::AdjustPlayerGreatPersonFavorModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d3b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerHealingFromDispersal
// XP2 pending 0x2437e80
c6::player_effects::AdjustPlayerHealingFromDispersal::~AdjustPlayerHealingFromDispersal() {
    throw "TODO: reconstruct 0x2437e80";
}
// XP2 pending 0x2600590
c6::player_effects::AdjustPlayerHealingFromDispersal::AdjustPlayerHealingFromDispersal() {
    throw "TODO: reconstruct 0x2600590";
}
// XP2 pending 0x23d3c60
const char * c6::player_effects::AdjustPlayerHealingFromDispersal::GetTypeName() {
    throw "TODO: reconstruct 0x23d3c60";
}
// XP2 pending 0x23d3c70
void c6::player_effects::AdjustPlayerHealingFromDispersal::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d3c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSettledForeignContinentUnitClass
// XP2 pending 0x2438300
c6::player_effects::AdjustSettledForeignContinentUnitClass::~AdjustSettledForeignContinentUnitClass() {
    throw "TODO: reconstruct 0x2438300";
}
// XP2 pending 0x260c7c0
c6::player_effects::AdjustSettledForeignContinentUnitClass::AdjustSettledForeignContinentUnitClass() {
    throw "TODO: reconstruct 0x260c7c0";
}
// XP2 pending 0x23d6b40
const char * c6::player_effects::AdjustSettledForeignContinentUnitClass::GetTypeName() {
    throw "TODO: reconstruct 0x23d6b40";
}
// XP2 pending 0x23d6b50
void c6::player_effects::AdjustSettledForeignContinentUnitClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d6b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied
// XP2 pending 0x24385d0
c6::player_effects::AdjustUnitIgnoreStrategicResourceLevied::~AdjustUnitIgnoreStrategicResourceLevied() {
    throw "TODO: reconstruct 0x24385d0";
}
// XP2 pending 0x26138a0
c6::player_effects::AdjustUnitIgnoreStrategicResourceLevied::AdjustUnitIgnoreStrategicResourceLevied() {
    throw "TODO: reconstruct 0x26138a0";
}
// XP2 pending 0x23d8010
const char * c6::player_effects::AdjustUnitIgnoreStrategicResourceLevied::GetTypeName() {
    throw "TODO: reconstruct 0x23d8010";
}
// XP2 pending 0x23d8020
void c6::player_effects::AdjustUnitIgnoreStrategicResourceLevied::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d8020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPillageDistrictModifier
// XP2 pending 0x24365a0
c6::player_effects::AdjustUnitPillageDistrictModifier::~AdjustUnitPillageDistrictModifier() {
    throw "TODO: reconstruct 0x24365a0";
}
// XP2 pending 0x24365d0
c6::player_effects::AdjustUnitPillageDistrictModifier::~AdjustUnitPillageDistrictModifier() {
    throw "TODO: reconstruct 0x24365d0";
}
// XP2 pending 0x2595e00
c6::player_effects::AdjustUnitPillageDistrictModifier::AdjustUnitPillageDistrictModifier() {
    throw "TODO: reconstruct 0x2595e00";
}
// XP2 pending 0x23a96c0
const char * c6::player_effects::AdjustUnitPillageDistrictModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23a96c0";
}
// XP2 pending 0x23a96d0
void c6::player_effects::AdjustUnitPillageDistrictModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a96d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPillageImprovementModifier
// XP2 pending 0x24365f0
c6::player_effects::AdjustUnitPillageImprovementModifier::~AdjustUnitPillageImprovementModifier() {
    throw "TODO: reconstruct 0x24365f0";
}
// XP2 pending 0x2596360
c6::player_effects::AdjustUnitPillageImprovementModifier::AdjustUnitPillageImprovementModifier() {
    throw "TODO: reconstruct 0x2596360";
}
// XP2 pending 0x23a9800
const char * c6::player_effects::AdjustUnitPillageImprovementModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23a9800";
}
// XP2 pending 0x23a9810
void c6::player_effects::AdjustUnitPillageImprovementModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a9810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity
// XP2 pending 0x2438b00
c6::player_effects::FoundForeignContinentCityTradeRouteCapacity::~FoundForeignContinentCityTradeRouteCapacity() {
    throw "TODO: reconstruct 0x2438b00";
}
// XP2 pending 0x261da60
c6::player_effects::FoundForeignContinentCityTradeRouteCapacity::FoundForeignContinentCityTradeRouteCapacity() {
    throw "TODO: reconstruct 0x261da60";
}
// XP2 pending 0x23dc820
const char * c6::player_effects::FoundForeignContinentCityTradeRouteCapacity::GetTypeName() {
    throw "TODO: reconstruct 0x23dc820";
}
// XP2 pending 0x23dc830
void c6::player_effects::FoundForeignContinentCityTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dc830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GoldenAgeTradeRouteCapacity
// XP2 pending 0x2438b20
c6::player_effects::GoldenAgeTradeRouteCapacity::~GoldenAgeTradeRouteCapacity() {
    throw "TODO: reconstruct 0x2438b20";
}
// XP2 pending 0x261dfc0
c6::player_effects::GoldenAgeTradeRouteCapacity::GoldenAgeTradeRouteCapacity() {
    throw "TODO: reconstruct 0x261dfc0";
}
// XP2 pending 0x23dc930
const char * c6::player_effects::GoldenAgeTradeRouteCapacity::GetTypeName() {
    throw "TODO: reconstruct 0x23dc930";
}
// XP2 pending 0x23dc940
void c6::player_effects::GoldenAgeTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dc940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCombatAdjacency
// XP2 pending 0x2434430
c6::player_effects::GrantCombatAdjacency::~GrantCombatAdjacency() {
    throw "TODO: reconstruct 0x2434430";
}
// XP2 pending 0x24e4460
c6::player_effects::GrantCombatAdjacency::GrantCombatAdjacency() {
    throw "TODO: reconstruct 0x24e4460";
}
// XP2 pending 0x236a090
const char * c6::player_effects::GrantCombatAdjacency::GetTypeName() {
    throw "TODO: reconstruct 0x236a090";
}
// XP2 pending 0x236a0a0
void c6::player_effects::GrantCombatAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236a0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantInfluenceTokenLevyMilitary
// XP2 pending 0x2438b80
c6::player_effects::GrantInfluenceTokenLevyMilitary::~GrantInfluenceTokenLevyMilitary() {
    throw "TODO: reconstruct 0x2438b80";
}
// XP2 pending 0x261efc0
c6::player_effects::GrantInfluenceTokenLevyMilitary::GrantInfluenceTokenLevyMilitary() {
    throw "TODO: reconstruct 0x261efc0";
}
// XP2 pending 0x23dcdf0
const char * c6::player_effects::GrantInfluenceTokenLevyMilitary::GetTypeName() {
    throw "TODO: reconstruct 0x23dcdf0";
}
// XP2 pending 0x23dce00
void c6::player_effects::GrantInfluenceTokenLevyMilitary::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dce00";
}
#endif // XP2 scaffold
