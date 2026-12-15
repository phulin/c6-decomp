#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Components/PlayerManager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/District/Pillage.hpp"

#include <algorithm>
#include "GameEffects/Effects/Bonuses.hpp"

namespace Simulation::PlayerEffects {
namespace {
void change(Id& counter, Id delta) {
    counter = static_cast<Id>(static_cast<Hash>(counter) + delta);
}

void reset_flat(std::vector<Bonuses::FlatBonus>& flat, std::span<const Hash> definitions) {
    flat.clear();
    flat.reserve(definitions.size());
    for (Hash hash : definitions) flat.push_back({hash, 0});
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

} // namespace Simulation::PlayerEffects

namespace GameCore::Player {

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
    naval_districts.push_back(int(type));
}

// Linux XP2 RVA 0x2b326b0
void Instance::RemoveDistrictAddNavalUnits(DistrictTypes type) {
    if (std::ranges::find(naval_districts, int(type)) != naval_districts.end())
        naval_districts.pop_back();
}

} // namespace GameCore::Player

namespace Simulation::PlayerEffects {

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
    const auto classes = bonuses.player.GetFoundForeignContinentCityAddUnitClasses();
    for (auto promotion : classes) {
        const auto type = stats.GetBestUnitOfPromotionClass(static_cast<Id>(promotion), training);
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
