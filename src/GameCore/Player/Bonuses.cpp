#include "Simulation/FoundCity/Player.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Components/PlayerManager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Pillage.hpp"

#include <algorithm>
#include "GameEffects/Effects/Bonuses.hpp"

namespace Simulation::PlayerEffects {
namespace {
void change(Id& counter, Id delta) {
    counter = static_cast<Id>(static_cast<Hash>(counter) + delta);
}

} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x242cf30
void Instance::ChangeIgnoreStrategicResourceLevied(int amount) {
    Simulation::PlayerEffects::change(modifiers.ignore_strategic_resource_levied, amount);
}

// Linux XP2 RVA 0x2c49690
bool Instance::GetIgnoreStrategicResourceLevied() const {
    return modifiers.ignore_strategic_resource_levied > 0;
}

// Linux XP2 RVA 0x2a56620
Bonuses::Bonuses() : m_syncArchive(*this, "PlayerBonuses") {
    Reset();
}

Bonuses::Bonuses(Instance& owner) : Bonuses() { Initialize(owner); }

Bonuses::Bonuses(std::span<const unsigned int> definitions, Simulation::ArchiveSync* sync)
    : m_syncArchive(*this, "PlayerBonuses", sync) {
    Reset(definitions);
}

// Linux XP2 RVA 0x2a56710
// Linux XP2 RVA 0x2a56780
Bonuses::~Bonuses() { Uninitialize(); }

// Linux XP2 RVA 0x2a567a0
Bonuses& Bonuses::operator=(const Bonuses& rhs) {
    if (this != &rhs) m_iFlatBonuses.edit() = rhs.m_iFlatBonuses.m_value;
    return *this;
}

// Linux XP2 RVA 0x2a56540
void Bonuses::Register(Simulation::Components::PlayerManager& manager, const char* name, GameCore::Player::CreateComponentFunc make) {
    manager.bonuses_index = manager.RegisterComponent(name, std::move(make));
}

// Linux XP2 RVA 0x2a565b0
Bonuses* Bonuses::Create() { return new Bonuses; }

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

void Bonuses::Initialize(Instance& owner) { Initialize(&owner); }

// Linux XP2 RVA 0x2a567c0
void Bonuses::Initialize(GameCore::Player::IInstance* playerInterface) {
    auto& owner = *static_cast<Instance*>(playerInterface);
    m_pPlayer = &owner;
    m_syncArchive.SetID(owner.IsScratch() ? UINT32_MAX
        : ComponentID{GameCore::PlayerTypes(owner.GetID()), 0, ComponentID::PLAYER_BONUSES}.GetBits());
    Reset();
}

// Linux XP2 RVA 0x2a56840
void Bonuses::Uninitialize() { m_syncArchive.SetID(UINT32_MAX); }

// Linux XP2 RVA 0x2a56850
void Bonuses::Reset() {
    m_iFlatBonuses.edit().clear();
    auto& amounts = m_iFlatBonuses.edit();
    if (suppliedDefinitions) amounts.resize(suppliedDefinitions->size(), 0);
    else if (Context::Globals::GetContext() && Context::Globals::GetDefinitions())
        amounts.resize(Definitions::GetGovernmentBonusNameDefinitions().size(), 0);
}

void Bonuses::ResetPlayer() { Reset(); }

void Bonuses::Reset(std::span<const unsigned int> definitions) {
    suppliedDefinitions.emplace(definitions.begin(), definitions.end());
    Reset();
}

const eastl::vector<int>& Bonuses::FlatBonuses() const { return m_iFlatBonuses.m_value; }
eastl::vector<int>& Bonuses::EditFlatBonuses() { return m_iFlatBonuses.edit(); }

unsigned int Bonuses::GetTypeHash(unsigned int index) const {
    if (suppliedDefinitions) return suppliedDefinitions->at(index);
    return Types::GetHash(GovernmentBonusTypes(index));
}

// Linux XP2 RVA 0x2958a70
int Bonuses::GetTypeIndex(unsigned int type) const {
    if (!suppliedDefinitions) {
        if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions()) return -1;
        return int(Types::GetIndex(GovernmentBonusTypes(type)));
    }
    const auto& rows = *suppliedDefinitions;
    if (type < rows.size()) return int(type);
    if (!Simulation::IsHash(type)) return -1;
    const auto row = std::ranges::find(rows, type);
    return row == rows.end() ? -1 : int(row - rows.begin());
}

// Linux XP2 RVA 0x2a568b0
int Bonuses::GetFlatBonus(GovernmentBonusTypes type) const {
    const int index = GetTypeIndex(static_cast<unsigned int>(type));
    if (index == -1 || (policies && Culture::IsInAnarchy(*policies))) return 0;
    return m_iFlatBonuses.m_value[index];
}

// Linux XP2 RVA 0x2a56900
int Bonuses::GetTotalBonus(GovernmentBonusTypes type) const { return GetFlatBonus(type); }

// Linux XP2 RVA 0x2a56910
void Bonuses::ChangeFlatBonus(GovernmentBonusTypes type, int delta) {
    const int index = GetTypeIndex(static_cast<unsigned int>(type));
    if (index != -1) Simulation::PlayerEffects::change(m_iFlatBonuses.edit()[index], delta);
}

// Linux XP2 RVA 0x24215a0
void Instance::ChangeNumberOfModifiedCityTiles(int amount) {
    Simulation::PlayerEffects::change(modifiers.tiles, amount);
}

// Linux XP2 RVA 0x2429020
void Instance::ChangePillageDistrictModifiers(int amount) {
    Simulation::PlayerEffects::change(modifiers.pillage_district, amount);
}

// Linux XP2 RVA 0x2429050
void Instance::ChangePillageImprovementModifiers(int amount) {
    Simulation::PlayerEffects::change(modifiers.pillage_improvement, amount);
}

// Linux XP2 RVA 0x242c4f0
void Instance::ChangeHealingFromDispersal(int amount) {
    Simulation::PlayerEffects::change(modifiers.healing_from_dispersal, amount);
}

// Linux XP2 RVA 0x242d410
void Instance::ChangeFoundForeignContinentCityTradeRoute(int amount) {
    Simulation::PlayerEffects::change(modifiers.foreign_continent_routes, amount);
}

// Linux XP2 RVA 0x242d440
void Instance::ChangeGoldenAgeAddTradeRoute(int amount) {
    Simulation::PlayerEffects::change(modifiers.golden_age_routes, amount);
}

// Linux XP2 RVA 0x242d490
void Instance::ChangeModifiedLevyTokens(int amount) {
    Simulation::PlayerEffects::change(modifiers.levy_tokens, amount);
}

// Linux XP2 RVA 0x2882d20
int Instance::GetNumberOfModifiedCityTiles() const {
    return modifiers.tiles;
}

// Linux XP2 RVA 0x28e0b60
int Instance::GetPillageDistrictModifiers() const {
    return modifiers.pillage_district;
}

// Linux XP2 RVA 0x28e0b70
int Instance::GetPillageImprovementModifiers() const {
    return modifiers.pillage_improvement;
}

// Linux XP2 RVA 0x2423c00
void Instance::SetCombatAdjacency(bool enable) {
    military_combat_adjacency = enable;
}

// Linux XP2 RVA 0x242c280
void Instance::SetMoveCapitalDistrict(DistrictTypes district) {
    move_capital_district = int(district);
}

// Linux XP2 RVA 0x242c2a0
void Instance::SetMoveCapitalProject(ProjectTypes project) {
    move_capital_project = int(project);
}

// Linux XP2 RVA 0x285fdb0
ProjectTypes Instance::GetMoveCapitalProject() const {
    return ProjectTypes(move_capital_project);
}

// Linux XP2 RVA 0x28607b0
DistrictTypes Instance::GetMoveCapitalDistict() const {
    return DistrictTypes(move_capital_district);
}

// Linux XP2 RVA 0x2b35270
::Types::Vector<UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0>> Instance::GetFoundForeignContinentCityAddUnitClasses() const {
    return foreign_continent_units;
}

// Linux XP2 RVA 0x242cc50
void Instance::SetFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes type) {
    foreign_continent_units.push_back(type);
}

// Linux XP2 RVA 0x2b32640
void Instance::RemoveFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes type) {
    if (std::ranges::find(foreign_continent_units, type) != foreign_continent_units.end())
        foreign_continent_units.resize(foreign_continent_units.size() - 1);
}

// Linux XP2 RVA 0x242b600
void Instance::SetDistrictAddNavalUnits(DistrictTypes type) {
    naval_districts.push_back(type);
}

// Linux XP2 RVA 0x2b326b0
void Instance::RemoveDistrictAddNavalUnits(DistrictTypes type) {
    if (GetDistrictAddNavalUnits(type)) naval_districts.resize(naval_districts.size() - 1);
}

// Linux XP2 RVA 0x2b35290
::Types::Vector<DistrictTypes, ::Types::LinearAlloc::Default<1, 0>> Instance::GetDistrictAddNavalUnitsArray() const {
    return naval_districts;
}

// Linux XP2 RVA 0x2b31290
bool Instance::GetDistrictAddNavalUnits(DistrictTypes district) const {
    return std::ranges::find(naval_districts, district) != naval_districts.end();
}

} // namespace GameCore::Player

namespace Simulation::PlayerEffects {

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
    CityDestroyed(player.id, city);
}

// Linux XP2 RVA 0x2b301a0
void PlayerEvents::OnPlayerLevyMilitary(Id sender, Id target) const {
    if (sender != player.id) return;
    for (Id i = 0; i < player.modifiers.levy_tokens; ++i) give_token(target);
}

// Linux XP2 RVA 0x2b301f0
void PlayerEvents::OnPlayerGoldenAgeChanged(Id owner, bool started) const {
    const auto amount = player.modifiers.golden_age_routes;
    if (amount > 0 && started && owner == player.id)
        trade.ChangeOutgoingRouteCapacity(amount);
}

// Linux XP2 RVA 0x2b30220
void PlayerEvents::OnCityFoundedNewContinent(const CitySite* site, Id continent) const {
    if (!site || GetCapitalContinent() == continent || site->owner != player.id) return;
    const auto amount = player.modifiers.foreign_continent_routes;
    if (amount > 0) trade.ChangeOutgoingRouteCapacity(amount);
    const auto classes = player.GetFoundForeignContinentCityAddUnitClasses();
    for (auto promotion : classes) {
        const auto type = stats.GetBestUnitOfPromotionClass(static_cast<Id>(promotion), training);
        create_unit(site->city, type, site->location, 0, false);
    }
}

// Linux XP2 RVA 0x2b30340
void PlayerEvents::OnDistrictConstructed(const DistrictSite* site, bool constructed) const {
    if (!site || site->owner != player.id || !constructed) return;
    if (player.GetDistrictAddNavalUnitsArray().empty() ||
        !player.GetDistrictAddNavalUnits(GameCore::DistrictTypes(site->district))) return;
    const auto type = stats.GetBestUnitOfDomain(0, training);
    create_unit(site->city, type, site->location, 0, false);
}

// Linux XP2 RVA 0x2b30400
void PlayerEvents::OnGreatPersonCreated(const Id* owner) const {
    if (!owner || *owner != player.id || stats.congress.GetGreatPersonFavorModifier() <= 0) return;
    const Id raw = static_cast<Id>(static_cast<Hash>(stats.congress.GetGreatPersonFavorModifier()) << 8);
    stats.congress.ChangeDiplomaticFavor(speed.AdjustForGameSpeed(raw) >> 8, 8);
}

} // namespace Simulation::PlayerEffects
