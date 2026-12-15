#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/District/Pillage.hpp"

#include <algorithm>

namespace Simulation::PlayerEffects {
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

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2a56620
Bonuses::Bonuses(Simulation::Initialization::Initializer& owner, std::span<const Simulation::PlayerEffects::Hash> rows)
    : game(owner), definitions(rows) {
    ResetPlayer();
}

// Linux XP2 RVA 0x2a56540
void Bonuses::Register(Simulation::Components::PlayerManager& manager, const char* name, Simulation::Components::Factory make) {
    manager.bonuses_index = manager.RegisterComponent(name, std::move(make));
}

// Linux XP2 RVA 0x2a565b0
std::unique_ptr<Bonuses> Bonuses::Create(Simulation::Initialization::Initializer& game,
                                                        std::span<const Simulation::PlayerEffects::Hash> definitions) {
    return std::make_unique<Bonuses>(game, definitions);
}

// Linux XP2 RVA 0x2a56460
const Bonuses* Bonuses::Get(const Simulation::Components::PlayerManager& manager, Simulation::PlayerEffects::Id id) {
    return Get(manager, manager.roster.at(id));
}

// Linux XP2 RVA 0x2a56490
const Bonuses* Bonuses::Get(const Simulation::Components::PlayerManager& manager,
                                          const GameCore::Player::IInstance* player) {
    return dynamic_cast<const Bonuses*>(player->GetComponentByIndex(manager.bonuses_index));
}

// Linux XP2 RVA 0x2a564b0
const Bonuses* Bonuses::Get(const Simulation::Components::PlayerManager& manager,
                                          const GameCore::Player::IInstance& player) {
    return dynamic_cast<const Bonuses*>(player.GetComponentByIndex(manager.bonuses_index));
}

// Linux XP2 RVA 0x2a564d0
Bonuses* Bonuses::Edit(Simulation::Components::PlayerManager& manager, Simulation::PlayerEffects::Id id) {
    return Edit(manager, manager.roster.at(id));
}

// Linux XP2 RVA 0x2a56500
Bonuses* Bonuses::Edit(Simulation::Components::PlayerManager& manager, GameCore::Player::IInstance* player) {
    return dynamic_cast<Bonuses*>(player->EditComponentByIndex(manager.bonuses_index));
}

// Linux XP2 RVA 0x2a56520
Bonuses* Bonuses::Edit(Simulation::Components::PlayerManager& manager, GameCore::Player::IInstance& player) {
    return dynamic_cast<Bonuses*>(player.EditComponentByIndex(manager.bonuses_index));
}

void Bonuses::InitializePlayer(Simulation::PlayerEffects::Id id) {
    auto& owner = *game.GetPlayer(id);
    if (!state || &state->player != &owner) {
        state.emplace(owner);
        state->flat = std::move(initial_flat);
    }
    state->Initialize(definitions);
}

void Bonuses::ResetPlayer() {
    if (state) return state->Reset(definitions);
    Simulation::PlayerEffects::reset_flat(initial_flat, definitions);
}

void Bonuses::Uninitialize() {
    if (state) state->Uninitialize();
}

} // namespace GameCore::Player

namespace Simulation::PlayerEffects {

// Linux XP2 RVA 0x2a567c0
void Bonuses::Initialize(std::span<const Hash> definitions) {
    archive_id = player.IsScratch() ? UINT32_MAX
        : GameCore::Player::ComponentID{static_cast<std::int16_t>(player.GetID()), 0x13, 0}.GetBits();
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

Id Bonuses::GetIndex(Hash type) const { return GetTypeIndex(type); }

// Linux XP2 RVA 0x2a568b0
Id Bonuses::GetFlatBonus(Hash type) const {
    const Id index = GetIndex(type);
    if (index == -1 || (policies && GameCore::Player::Culture::IsInAnarchy(*policies))) return 0;
    return flat[index].amount;
}

// Linux XP2 RVA 0x2a56900
Id Bonuses::GetTotalBonus(Hash type) const { return GetFlatBonus(type); }

// Linux XP2 RVA 0x2a56910
void Bonuses::ChangeFlatBonus(Hash type, Id delta) {
    const Id index = GetIndex(type);
    if (index != -1) change(flat[index].amount, delta);
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c2b0
bool AdjustFlatBonus::Initialize(Simulation::PlayerEffects::Id amount_q8, const std::string& bonus_type) {
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    bonus = GameCore::Utilities::MakeHash(bonus_type.c_str());
    return true;
}

// Linux XP2 RVA 0x234c3a0
bool AdjustFlatBonus::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeFlatBonus(bonus, amount);
    return true;
}

// Linux XP2 RVA 0x234c3c0
bool AdjustFlatBonus::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeFlatBonus(bonus, Simulation::PlayerEffects::negative(amount));
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::PlayerEffects {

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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e2a0
bool AdjustPlayerCityTiles::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234e320
bool AdjustPlayerCityTiles::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeNumberOfModifiedCityTiles(amount);
    return true;
}

// Linux XP2 RVA 0x234e340
bool AdjustPlayerCityTiles::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeNumberOfModifiedCityTiles(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23a96e0
bool AdjustUnitPillageDistrictModifier::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    context = args.context;
    amount = Simulation::PlayerEffects::pillage_amount(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a97c0
bool AdjustUnitPillageDistrictModifier::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangePillageDistrictModifiers(amount);
    return true;
}

// Linux XP2 RVA 0x23a97e0
bool AdjustUnitPillageDistrictModifier::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangePillageDistrictModifiers(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23a9820
bool AdjustUnitPillageImprovementModifier::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::pillage_amount(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a98b0
bool AdjustUnitPillageImprovementModifier::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangePillageImprovementModifiers(amount);
    return true;
}

// Linux XP2 RVA 0x23a98d0
bool AdjustUnitPillageImprovementModifier::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangePillageImprovementModifiers(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23d3c80
bool AdjustPlayerHealingFromDispersal::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d3d00
bool AdjustPlayerHealingFromDispersal::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeHealingFromDispersal(amount);
    return false;
}

// Linux XP2 RVA 0x23d3d20
bool AdjustPlayerHealingFromDispersal::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeHealingFromDispersal(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23dc860
bool FoundForeignContinentCityTradeRouteCapacity::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23dc8e0
bool FoundForeignContinentCityTradeRouteCapacity::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeFoundForeignContinentCityTradeRoute(amount);
    return true;
}

// Linux XP2 RVA 0x23dc900
bool FoundForeignContinentCityTradeRouteCapacity::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeFoundForeignContinentCityTradeRoute(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23dc920
bool FoundForeignContinentCityTradeRouteCapacity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23dc970
bool GoldenAgeTradeRouteCapacity::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23dc9f0
bool GoldenAgeTradeRouteCapacity::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeGoldenAgeAddTradeRoute(amount);
    return true;
}

// Linux XP2 RVA 0x23dca10
bool GoldenAgeTradeRouteCapacity::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeGoldenAgeAddTradeRoute(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23dca30
bool GoldenAgeTradeRouteCapacity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23dce30
bool GrantInfluenceTokenLevyMilitary::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23dceb0
bool GrantInfluenceTokenLevyMilitary::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeModifiedLevyTokens(amount);
    return false;
}

// Linux XP2 RVA 0x23dced0
bool GrantInfluenceTokenLevyMilitary::Remove(Simulation::PlayerEffects::Bonuses&) const {
    return false;
}

// Linux XP2 RVA 0x23dcee0
bool GrantInfluenceTokenLevyMilitary::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x23d3b70
bool AdjustPlayerGreatPersonFavorModifier::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d3bf0
bool AdjustPlayerGreatPersonFavorModifier::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangGreatPersonFavorModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d3c20
bool AdjustPlayerGreatPersonFavorModifier::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangGreatPersonFavorModifier(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23d3c50
bool AdjustPlayerGreatPersonFavorModifier::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x236a0b0
bool GrantCombatAdjacency::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    enable = args.enable;
    return true;
}

// Linux XP2 RVA 0x236a110
bool GrantCombatAdjacency::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.SetCombatAdjacency(enable);
    return true;
}

// Linux XP2 RVA 0x236a130
bool GrantCombatAdjacency::Remove(Simulation::PlayerEffects::Bonuses&) const {
    return false;
}

// Linux XP2 RVA 0x236a140
bool GrantCombatAdjacency::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x23cfc00
bool AdjustDistrictAddNavalUnit::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x23cfc70
bool AdjustDistrictAddNavalUnit::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.SetDistrictAddNavalUnits(district);
    return true;
}

// Linux XP2 RVA 0x23cfc90
bool AdjustDistrictAddNavalUnit::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.RemoveDistrictAddNavalUnits(district);
    return true;
}

// Linux XP2 RVA 0x23cfcb0
bool AdjustDistrictAddNavalUnit::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d6b60
bool AdjustSettledForeignContinentUnitClass::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    promotion = args.promotion_class;
    return true;
}

// Linux XP2 RVA 0x23d6bd0
bool AdjustSettledForeignContinentUnitClass::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.SetFoundForeignContinentCityAddUnitClasses(promotion);
    return true;
}

// Linux XP2 RVA 0x23d6bf0
bool AdjustSettledForeignContinentUnitClass::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.RemoveFoundForeignContinentCityAddUnitClasses(promotion);
    return true;
}

// Linux XP2 RVA 0x23d6c10
bool AdjustSettledForeignContinentUnitClass::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d31a0
bool AdjustPlayerCapital::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    district = args.district;
    project = args.project;
    return true;
}

// Linux XP2 RVA 0x23d3250
bool AdjustPlayerCapital::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    if (district != -1) target.SetMoveCapitalDistrict(district);
    if (project != -1) target.SetMoveCapitalProject(project);
    return true;
}

// Linux XP2 RVA 0x23d3290
bool AdjustPlayerCapital::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    if (district != -1) target.SetMoveCapitalDistrict(-1);
    if (project != -1) target.SetMoveCapitalProject(-1);
    return true;
}

// Linux XP2 RVA 0x23d8030
bool AdjustUnitIgnoreStrategicResourceLevied::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    ignore = args.ignore;
    return true;
}

// Linux XP2 RVA 0x23d8090
bool AdjustUnitIgnoreStrategicResourceLevied::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeIgnoreStrategicResourceLevied(ignore ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d80c0
bool AdjustUnitIgnoreStrategicResourceLevied::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeIgnoreStrategicResourceLevied(ignore ? -1 : 1);
    return true;
}

} // namespace GameEffects::Effects

namespace GameCore::Player {

// XP2 pending 0x2a56710
// XP2 pending 0x2a56780
void Bonuses::Destruct() {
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
    /* XP2 assembly
    0x2a56780: push   rbx
    0x2a56781: mov    rbx,rdi
    0x2a56784: call   1f81690 <GameCore::Player::Bonuses::~Bonuses()@plt>
    0x2a56789: mov    rdi,rbx
    0x2a5678c: pop    rbx
    0x2a5678d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2a56710);
}

// XP2 pending 0x2a567a0
GameCore::Player::Bonuses & Bonuses::Assign(const GameCore::Player::Bonuses & rhs) {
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
    ::xp2::unimplemented(0x2a567a0);
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cfbe0
const char* AdjustDistrictAddNavalUnit::GetTypeName() { return "EFFECT_DISTRICT_ADD_NAVAL_UNIT"; }

// Linux XP2 RVA 0x23cfbf0
void AdjustDistrictAddNavalUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f0000
void AdjustDistrictAddNavalUnit::Construct() {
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
    ::xp2::unimplemented(0x25f0000);
}

// Linux XP2 RVA 0x234c290
const char* AdjustFlatBonus::GetTypeName() { return "EFFECT_ADJUST_FLAT_BONUS"; }

// Linux XP2 RVA 0x234c2a0
void AdjustFlatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2489fa0
void AdjustFlatBonus::Construct() {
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
    ::xp2::unimplemented(0x2489fa0);
}

// Linux XP2 RVA 0x23d3180
const char* AdjustPlayerCapital::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CAPITAL"; }

// Linux XP2 RVA 0x23d3190
void AdjustPlayerCapital::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25fd9d0
void AdjustPlayerCapital::Construct() {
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
    ::xp2::unimplemented(0x25fd9d0);
}

// Linux XP2 RVA 0x234e280
const char* AdjustPlayerCityTiles::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CITY_TILES"; }

// Linux XP2 RVA 0x234e290
void AdjustPlayerCityTiles::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24936c0
void AdjustPlayerCityTiles::Construct() {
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
    ::xp2::unimplemented(0x24936c0);
}

// Linux XP2 RVA 0x23d3b50
const char* AdjustPlayerGreatPersonFavorModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GREATPERSON_FAVOR_MODIFIER"; }

// Linux XP2 RVA 0x23d3b60
void AdjustPlayerGreatPersonFavorModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2600030
void AdjustPlayerGreatPersonFavorModifier::Construct() {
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
    ::xp2::unimplemented(0x2600030);
}

// Linux XP2 RVA 0x23d3c60
const char* AdjustPlayerHealingFromDispersal::GetTypeName() { return "EFFECT_ADJUST_PLAYER_HEALING_FROM_DISPERSAL"; }

// Linux XP2 RVA 0x23d3c70
void AdjustPlayerHealingFromDispersal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2600590
void AdjustPlayerHealingFromDispersal::Construct() {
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
    ::xp2::unimplemented(0x2600590);
}

// Linux XP2 RVA 0x23d6b40
const char* AdjustSettledForeignContinentUnitClass::GetTypeName() { return "EFFECT_SETTLED_FOREIGN_CONTINENT_UNIT_CLASS"; }

// Linux XP2 RVA 0x23d6b50
void AdjustSettledForeignContinentUnitClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260c7c0
void AdjustSettledForeignContinentUnitClass::Construct() {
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
    ::xp2::unimplemented(0x260c7c0);
}

// Linux XP2 RVA 0x23d8010
const char* AdjustUnitIgnoreStrategicResourceLevied::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_STRATEGIC_RESOURCE_LEVIED"; }

// Linux XP2 RVA 0x23d8020
void AdjustUnitIgnoreStrategicResourceLevied::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26138a0
void AdjustUnitIgnoreStrategicResourceLevied::Construct() {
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
    ::xp2::unimplemented(0x26138a0);
}

// Linux XP2 RVA 0x23a96c0
const char* AdjustUnitPillageDistrictModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PILLAGE_DISTRICT_MODIFIER"; }

// Linux XP2 RVA 0x23a96d0
void AdjustUnitPillageDistrictModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2595e00
void AdjustUnitPillageDistrictModifier::Construct() {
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
    ::xp2::unimplemented(0x2595e00);
}

// Linux XP2 RVA 0x23a9800
const char* AdjustUnitPillageImprovementModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PILLAGE_IMPROVEMENT_MODIFIER"; }

// Linux XP2 RVA 0x23a9810
void AdjustUnitPillageImprovementModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2596360
void AdjustUnitPillageImprovementModifier::Construct() {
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
    ::xp2::unimplemented(0x2596360);
}

// Linux XP2 RVA 0x23dc820
const char* FoundForeignContinentCityTradeRouteCapacity::GetTypeName() { return "EFFECT_GRANT_FOUND_FOREIGN_CITY_TRADE_ROUTE_CAPACITY"; }

// Linux XP2 RVA 0x23dc830
void FoundForeignContinentCityTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x261da60
void FoundForeignContinentCityTradeRouteCapacity::Construct() {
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
    ::xp2::unimplemented(0x261da60);
}

// Linux XP2 RVA 0x23dc930
const char* GoldenAgeTradeRouteCapacity::GetTypeName() { return "EFFECT_GRANT_GOLDEN_AGE_TRADE_ROUTE_CAPACITY"; }

// Linux XP2 RVA 0x23dc940
void GoldenAgeTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x261dfc0
void GoldenAgeTradeRouteCapacity::Construct() {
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
    ::xp2::unimplemented(0x261dfc0);
}

// Linux XP2 RVA 0x236a090
const char* GrantCombatAdjacency::GetTypeName() { return "EFFECT_GRANT_COMBAT_ADJACENCY"; }

// Linux XP2 RVA 0x236a0a0
void GrantCombatAdjacency::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e4460
void GrantCombatAdjacency::Construct() {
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
    ::xp2::unimplemented(0x24e4460);
}

// Linux XP2 RVA 0x23dcdf0
const char* GrantInfluenceTokenLevyMilitary::GetTypeName() { return "EFFECT_GRANT_INFLUENCE_TOKEN_LEVY_MILITARY"; }

// Linux XP2 RVA 0x23dce00
void GrantInfluenceTokenLevyMilitary::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x261efc0
void GrantInfluenceTokenLevyMilitary::Construct() {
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
    ::xp2::unimplemented(0x261efc0);
}

} // namespace GameEffects::Effects
