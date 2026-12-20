#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/AI/Religious.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x1fe4c10
GameCore::UnitTypes UnitRequestContract::GetUnit() const {
    return m_desiredUnit.m_value;
}

// Linux XP2 RVA 0x1fe4c40
GameCore::BuildingTypes UnitRequestContract::GetBuilding() const {
    return m_desiredBuilding.m_value;
}

// Linux XP2 RVA 0x1fe4c60
GameCore::DistrictTypes UnitRequestContract::GetDistrict() const {
    return m_desiredDistrict.m_value;
}

// Linux XP2 RVA 0x2009890
UnitRequestContract::UnitRequestContract()
    : m_desiredUnit("m_desiredUnit", m_syncArchive, UnitTypes{-1}),
      m_desiredBuilding("m_desiredBuilding", m_syncArchive, BuildingTypes{-1}),
      m_desiredDistrict("m_desiredDistrict", m_syncArchive, DistrictTypes{-1}),
      m_desiredLocation("m_desiredLocation", m_syncArchive, PlotCoord::Default()),
      m_requiredCity("m_requiredCity", m_syncArchive, UINT32_MAX),
      m_keepControl("m_keepControl", m_syncArchive, false) {}

// Linux XP2 RVA 0x2009cf0
// Linux XP2 RVA 0x2009b70
UnitRequestContract::~UnitRequestContract() {
    m_buildingCreatedHandle.Unsubscribe();
    m_districtCreatedHandle.Unsubscribe();
    m_unitCreatedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2009d10
void UnitRequestContract::InitializePostLoad() {
    if (m_requiredCity.m_value != UINT32_MAX && GetProgress() == ContractProgress::CP_IN_PROGRESS) {
        auto& player = Context::Globals::GetPlayer(GetPlayer());
        instance = &player;
        auto& signals = player.GetSignals();
        if (GetBuilding() != BuildingTypes{-1} && !m_buildingCreatedHandle.get())
            m_buildingCreatedHandle = signals.building_created_in_city.SubscribeHandle(
                [this](int type, unsigned city) { BuildingCreated(BuildingTypes(type), city); });
        if (GetUnit() != UnitTypes{-1} && !m_unitCreatedHandle.get())
            m_unitCreatedHandle = signals.unit_created_in_city.SubscribeHandle(
                [this](Unit::Instance* unit, unsigned city) { UnitCreated(unit, city); });
        if (GetDistrict() != DistrictTypes{-1} && !m_districtCreatedHandle.get())
            m_districtCreatedHandle = signals.district_created_in_city.SubscribeHandle(
                [this](int type, unsigned city) { DistrictCreated(DistrictTypes(type), city); });
    }
    Contract::InitializePostLoad();
}

// Linux XP2 RVA 0x2009f70
void UnitRequestContract::BuildingCreated(GameCore::BuildingTypes building, unsigned cityId) {
    if (GetBuilding() == building && m_requiredCity.m_value == cityId) CompleteContract();
}

// Linux XP2 RVA 0x2009fb0
void UnitRequestContract::UnitCreated(GameCore::Unit::Instance * unit, unsigned cityId) {
    using Simulation::AICities::Progress;
    if (unit->GetType() != static_cast<int>(GetUnit()) ||
        (m_requiredCity.m_value != UINT32_MAX && m_requiredCity.m_value != cityId) ||
        (GetProgress() != Progress::CP_IN_PROGRESS && GetProgress() != Progress::CP_ACCEPTED)) return;
    CompleteContract();
    auto& control = instance->GetAiControlManager();
    if (control.Find(GetOwner()) && m_keepControl.m_value) {
        unit->controller = GetOwner();
        if (auto* view = control.findUnit(unit->GetID())) view->controller = GetOwner();
    }
}

// Linux XP2 RVA 0x200a0a0
void UnitRequestContract::DistrictCreated(GameCore::DistrictTypes district, unsigned cityId) {
    if (GetDistrict() == district && m_requiredCity.m_value == cityId) CompleteContract();
}

// Linux XP2 RVA 0x200a0e0
GameCore::AI::Control::Handle UnitRequestContract::Initialize(GameCore::UnitTypes unit, GameCore::Player::Instance& player, unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity, bool keepControl) {
    m_desiredUnit.edit() = unit;
    m_requiredCity.edit() = requiredCity;
    m_keepControl.edit() = keepControl;
    FixedPointT<8> value;
    value = presentValue;
    SetPresentValue(value);
    instance = &player;
    const auto& bound = std::as_const(player);
    const auto boost = bound.GetGrandStrategicAI().GetUnitPriorityBoost(unit);
    const int adjusted = static_cast<int>(static_cast<unsigned>(priority) + boost);
    if (!bound.GetMilitaryAI().CanConstructUnits()) m_desiredUnit.edit() = UnitTypes{-1};
    return InitializeBase(PlayerTypes(player.GetID()), owner, adjusted);
}

// Linux XP2 RVA 0x200a210
GameCore::AI::Control::Handle UnitRequestContract::Initialize(GameCore::BuildingTypes building, Simulation::PlotCoord location, GameCore::Player::Instance& player, unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity) {
    m_desiredBuilding.edit() = building;
    m_desiredLocation.edit() = location;
    m_requiredCity.edit() = requiredCity;
    FixedPointT<8> value;
    value = presentValue;
    SetPresentValue(value);
    instance = &player;
    return InitializeBase(PlayerTypes(player.GetID()), owner, static_cast<int>(priority));
}

// Linux XP2 RVA 0x200a2e0
GameCore::AI::Control::Handle UnitRequestContract::Initialize(GameCore::DistrictTypes district, Simulation::PlotCoord location, GameCore::Player::Instance& player, unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity) {
    m_desiredDistrict.edit() = district;
    m_desiredLocation.edit() = location;
    m_requiredCity.edit() = requiredCity;
    FixedPointT<8> value;
    value = presentValue;
    SetPresentValue(value);
    instance = &player;
    return InitializeBase(PlayerTypes(player.GetID()), owner, static_cast<int>(priority));
}

// Linux XP2 RVA 0x200a3b0
bool UnitRequestContract::Execute(GameCore::AI::CityBuild & controller) {
    using Simulation::AICities::Progress;
    SetStatus(Progress::CP_IN_PROGRESS);
    const auto reserved = controller.GetReservedPlot(GetOwner(), 0);
    const bool started =
        (GetUnit() != UnitTypes{-1} && controller.BuildUnit(int(GetUnit()), GetPresentValue().GetRaw())) ||
        (GetBuilding() != BuildingTypes{-1} &&
         controller.BuildBuilding(int(GetBuilding()), GetPresentValue().GetRaw(), m_desiredLocation.m_value)) ||
        (GetDistrict() != DistrictTypes{-1} &&
         controller.BuildDistrict(GetDistrict(), GetPresentValue().GetRaw(), reserved));
    if (!started) {
        SetStatus(Progress::CP_FAILED);
        return false;
    }
    const auto& city = *controller.GetCity();
    m_requiredCity.edit() = city.GetID();
    // 0x200a537 skips all three subscriptions when the host returns no file.
    // Standalone games without a host use the connected production path.
    if (auto* logging = Context::Globals::GetLogging(); logging && !logging->GetLogFile(0xcbf885acu))
        return true;
    auto& owner = controller.manager().roster().player.world.cities.grants.game.players.at(city.GetOwner());
    auto& signals = owner.GetSignals();
    if (GetUnit() != UnitTypes{-1}) {
        m_unitCreatedHandle.Unsubscribe();
        m_unitCreatedHandle = signals.unit_created_in_city.SubscribeHandle(
            [this](Unit::Instance* unit, unsigned city) { UnitCreated(unit, city); });
    } else if (GetBuilding() != BuildingTypes{-1}) {
        m_buildingCreatedHandle.Unsubscribe();
        m_buildingCreatedHandle = signals.building_created_in_city.SubscribeHandle(
            [this](int type, unsigned city) { BuildingCreated(BuildingTypes(type), city); });
    } else {
        m_districtCreatedHandle.Unsubscribe();
        m_districtCreatedHandle = signals.district_created_in_city.SubscribeHandle(
            [this](int type, unsigned city) { DistrictCreated(DistrictTypes(type), city); });
    }
    return true;
}

namespace {
int structureTurns(const CityBuild& build, Simulation::ProductionItem item) {
    const auto& queue = build.city().queue;
    if (item.kind == Simulation::ProductionKind::building)
        return queue.GetTurnsLeft(item, queue.effects.buildings->definitions[item.index].rules,
                                  build.yields->GetProductionYield(0xd8a30267u));
    return queue.GetTurnsLeft(item, {}, build.yields->GetProductionYield(0x080d3734u));
}

int unitTurns(const CityBuild& build, int unit) {
    const auto& queue = build.city().queue;
    const auto rate = build.yields->GetProductionYield(0x15d11e18u);
    const auto cost = queue.GetUnitProductionCost(unit, 0);
    return queue.GetTurnsLeft({Simulation::ProductionKind::unit, unit}, {.cost = cost}, rate);
}
} // namespace

// Linux XP2 RVA 0x200aa00
bool UnitRequestContract::Update(const GameCore::AI::CityBuild & controller) {
    if (GetBuilding() != BuildingTypes{-1} || GetDistrict() != DistrictTypes{-1}) {
        const auto* site = instance->game->map->GetPlot(m_desiredLocation.m_value);
        const bool building = GetBuilding() != BuildingTypes{-1};
        const int type = building ? int(GetBuilding()) : int(GetDistrict());
        const auto kind = building ? Simulation::ProductionKind::building : Simulation::ProductionKind::district;
        const int value = building ? controller.BuildingValue(type, site)
                                   : controller.DistrictValue(type, site);
        SetPresentValue(FixedPointT<8>::FromRaw(std::max(GetPresentValue().GetRaw(), value)));
        SetEstimate(structureTurns(controller, {kind, type}));
        // XP2 only checks current production for buildings and units here.
        return !building || controller.city().queue.GetCurrentProduction(kind) == type;
    }
    const int unit = static_cast<int>(GetUnit());
    if (unit == -1) return true;
    SetPresentValue(FixedPointT<8>::FromRaw(std::max(GetPresentValue().GetRaw(), controller.UnitValue(unit))));
    SetEstimate(unitTurns(controller, unit));
    return controller.city().queue.GetCurrentProduction(Simulation::ProductionKind::unit) == unit;
}

// Linux XP2 RVA 0x200ad20
bool UnitRequestContract::Validate(const GameCore::AI::CityBuild & controller) const {
    using Simulation::AICities::Progress;
    const auto& city = *controller.GetCity();
    if (m_requiredCity.m_value != UINT32_MAX && m_requiredCity.m_value != city.GetID()) return false;
    const auto& queue = city.queue;
    // As in GetBestBuilding, evaluated cities use the active definition repository.
    const bool live = controller.hasPlotAnalyzers();
    if (GetBuilding() != BuildingTypes{-1} || GetDistrict() != DistrictTypes{-1}) {
        const bool building = GetBuilding() != BuildingTypes{-1};
        const int type = building ? int(GetBuilding()) : int(GetDistrict());
        const auto kind = building ? Simulation::ProductionKind::building : Simulation::ProductionKind::district;
        const auto* row = live && building ? Definitions::GetBuildingDefinitions().At(type) : nullptr;
        if (live && building && !row) return false;
        if (controller.DefensiveBuildsOnly()) {
            if (row) {
                if (!row->GetDefenseModifier() && !row->GetOuterDefenseStrength()) return false;
            } else if (building) {
                const auto& extra = controller.manager().buildings.at(type);
                if (!extra.defense && !extra.outer_defense) return false;
            } else if (live) {
                const auto* zone = Definitions::GetDistrictDefinitions().At(type);
                if (!zone || !zone->GetHitPoints().value_or(0)) return false;
            } else if (!queue.effects.districts->Roster().definitions[type].hit_points.value_or(0)) return false;
        }
        if (GetProgress() == Progress::CP_IN_PROGRESS && queue.GetCurrentProduction(kind) != type) return false;
        if (GetTimeLimit() > 0 && structureTurns(controller, {kind, type}) > GetTimeLimit()) return false;
        if (building) {
            Simulation::ConstructionResults results;
            (void)queue.CanConstruct(type, results);
            if (GetProgress() == Progress::CP_COMPLETED) return true;
            return !results.blocked && !(row ? row->IsMustPurchase() : controller.manager().buildings.at(type).must_purchase);
        }
        Simulation::ZoningResults results;
        const auto* plot = instance->game->map->GetPlot(m_desiredLocation.m_value);
        (void)queue.CanZoneFront(type, plot ? plot->index : -1, &results);
        return GetProgress() == Progress::CP_COMPLETED || (!results.blocked && !results.population);
    }
    const int unit = static_cast<int>(GetUnit());
    if (unit == -1) return false;
    const auto* row = live ? Definitions::GetUnitDefinitions().At(unit) : nullptr;
    if (live && !row) return false;
    const auto* training = queue.effects.units;
    if (!training || unsigned(unit) >= training->definitions.size()) return false;
    const auto& definition = training->definitions[unit];
    const int combat = row ? row->GetCombat() : definition.combat;
    if (GetProgress() == Progress::CP_SUBMITTED && !combat &&
        queue.GetCurrentProduction(Simulation::ProductionKind::unit) == unit) return false;
    if (controller.DefensiveBuildsOnly()) {
        if (!combat || (row ? row->GetBombard() : definition.bombard) > 0) return false;
        const auto* tags = live ? Context::Globals::GetTags() : training->tags;
        if (tags && tags->HasTag(row ? row->GetTypeHash() : definition.hash, "CLASS_RECON")) return false;
    }
    const int domain = row ? Simulation::NameToDomainType(row->GetDomainHash()) : definition.domain;
    if (domain == 0) {
        const auto* terrain = controller.manager().roster().player.world.cities.terrain_builder;
        if (!terrain) return false;
        const auto& land = terrain->land;
        const auto& rules = land.builder.yields;
        bool access = false;
        // Linux XP2 RVA 0x200d460
        auto checkWater = [&](const GameCore::Map::IInstance::Plot* plot) {
            if (rules.plots.at(plot->index).IsWater(rules.defs) && !land.IsLake(*plot)) access = true;
        };
        rules.map.IterateNeighbors(city.GetLocation(), 1, checkWater);
        if (!access) {
            const auto& districts = city.GetDistricts();
            for (auto id : districts) {
                const auto* district = districts.Find(id);
                if (!district || !district->IsComplete()) continue;
                const auto type = district->GetType();
                if (live) {
                    const auto* zone = Definitions::GetDistrictDefinitions().At(type);
                    if (!zone || Simulation::NameToDomainType(zone->GetMilitaryDomainHash()) != 0) continue;
                } else if (district->GetMilitaryDomain(&districts.GetOwnerDistricts().definitions[type]) != 0) {
                    continue;
                }
                checkWater(rules.map.GetPlot(district->GetLocation(rules.map)));
            }
        }
        if (!access) return false;
    }
    if (GetProgress() == Progress::CP_IN_PROGRESS &&
        queue.GetCurrentProduction(Simulation::ProductionKind::unit) != unit) return false;
    if (GetTimeLimit() > 0 && unitTurns(controller, unit) > GetTimeLimit()) return false;
    if (GetProgress() == Progress::CP_COMPLETED) return true;
    if (row ? row->IsMustPurchase() : controller.manager().units.at(unit).must_purchase) return false;
    return queue.CanTrain(unit, 0, false);
}

// Linux XP2 RVA 0x200b480
bool UnitRequestContract::Execute(GameCore::AI::Economic & controller) {
    if (GetUnit() == UnitTypes{-1} && GetBuilding() == BuildingTypes{-1}) return false;
    City::Instance* city = nullptr;
    if (m_requiredCity.m_value != UINT32_MAX) {
        auto* cities = controller.m_player->EditCities();
        if (cities) {
            auto it = cities->cities.find(m_requiredCity.m_value);
            if (it != cities->End()) city = &it->second;
        }
    }
    // A missing required city leaves units unrestricted, but buildings require a city.
    if (GetUnit() != UnitTypes{-1}) {
        if (!controller.TryPurchaseUnit(city, GetUnit(), MilitaryFormationTypes{0})) return false;
    } else if (!controller.TryPurchaseBuilding(city, GetBuilding())) return false;
    SetStatus(Simulation::AICities::Progress::CP_COMPLETED);
    return true;
}

// Linux XP2 RVA 0x200b7f0
bool UnitRequestContract::Update(const GameCore::AI::Economic &) { return true; }

// Linux XP2 RVA 0x200b800
bool UnitRequestContract::Validate(const GameCore::AI::Economic & controller) const {
    if (GetDistrict() != DistrictTypes{-1} || !Context::Globals::GetContext() ||
        !Context::Globals::GetDefinitions()) return false;
    constexpr unsigned gold = 0xb761634a;
    if (GetUnit() != UnitTypes{-1}) {
        const auto* unit = Definitions::GetUnitDefinitions().At(unsigned(GetUnit()));
        return unit && unit->GetPurchaseYieldHash() == gold;
    }
    if (GetBuilding() == BuildingTypes{-1}) return false;
    const auto* building = Definitions::GetBuildingDefinitions().At(unsigned(GetBuilding()));
    return building && !building->IsRequiresPlacement() && building->GetPurchaseYieldHash() == gold;
}

// Linux XP2 RVA 0x200b8d0
bool UnitRequestContract::Execute(GameCore::AI::Religious & controller) {
    auto* player = controller.player();
    const auto resolveCity = [&]() -> City::Instance* {
        if (!player || m_requiredCity.m_value == UINT32_MAX) return nullptr;
        auto* cities = player->EditCities();
        if (!cities) return nullptr;
        auto it = cities->cities.find(m_requiredCity.m_value);
        return it != cities->End() ? &it->second : nullptr;
    };
    if (GetUnit() != UnitTypes{-1}) {
        if (!player) return false;
        City::Instance* city = resolveCity();
        Message::Handle unitCreatedHandle = player->GetSignals().unit_created.SubscribeHandle(
            // Linux XP2 RVA 0x200d560
            [this](Unit::Instance* unit) { UnitCreated(unit, UINT32_MAX); });
        const bool purchased = controller.TryPurchaseUnit(city, GetUnit(), MilitaryFormationTypes{0});
        if (!purchased) {
            unitCreatedHandle.Unsubscribe();
            return false;
        }
        SetStatus(Simulation::AICities::Progress::CP_COMPLETED);
        unitCreatedHandle.Unsubscribe();
        return true;
    }
    if (GetBuilding() != BuildingTypes{-1}) {
        City::Instance* city = resolveCity();
        if (!controller.TryPurchaseBuilding(city, GetBuilding())) return false;
        SetStatus(Simulation::AICities::Progress::CP_COMPLETED);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x200bd40
bool UnitRequestContract::Update(const GameCore::AI::Religious &) { return true; }

// Linux XP2 RVA 0x200bd50
bool UnitRequestContract::Validate(const GameCore::AI::Religious & controller) const {
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions()) return false;
    constexpr unsigned faith = 0x7f0f8e76u;
    const auto* player = controller.player();
    if (GetUnit() != UnitTypes{-1}) {
        const auto* unit = Definitions::GetUnitDefinitions().At(unsigned(GetUnit()));
        if (!unit) return false;
        if (unit->GetPurchaseYieldHash() == faith) return true;
        if (unit->m_BuildCharges > 0 || unit->m_MakeTradeRoute) return false;
        const auto* cities = player ? player->GetCities() : nullptr;
        if (!cities) return false;
        for (auto it = cities->Begin(); it != cities->End(); ++it) {
            if (it->second.GetGold().IsUnitFaithPurchaseEnabled(GetUnit())) return true;
        }
        return false;
    }
    if (GetBuilding() != BuildingTypes{-1}) {
        const auto* building = Definitions::GetBuildingDefinitions().At(unsigned(GetBuilding()));
        if (!building) return false;
        if (building->GetPurchaseYieldHash() == faith) return true;
        const auto* cities = player ? player->GetCities() : nullptr;
        if (!cities) return false;
        for (auto it = cities->Begin(); it != cities->End(); ++it) {
            if (it->second.GetGold().IsBuildingFaithPurchaseEnabled(GetBuilding())) return true;
        }
        return false;
    }
    return false;
}

// XP2 pending 0x200bf70
void UnitRequestContract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const {
    /* XP2 assembly
    0x200bf70: push   rbp
    0x200bf71: push   r15
    0x200bf73: push   r14
    0x200bf75: push   r13
    0x200bf77: push   r12
    0x200bf79: push   rbx
    0x200bf7a: sub    rsp,0x48
    0x200bf7e: mov    r14,rsi
    0x200bf81: mov    r13,rdi
    0x200bf84: test   r14,r14
    0x200bf87: je     200c191
    0x200bf8d: mov    rdi,rdx
    0x200bf90: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200bf95: mov    rbp,rax
    0x200bf98: test   rbp,rbp
    0x200bf9b: je     200c191
    0x200bfa1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x200bfa6: mov    rbx,rax
    0x200bfa9: mov    rdi,rbp
    0x200bfac: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x200bfb1: mov    rdi,rbx
    0x200bfb4: mov    esi,eax
    0x200bfb6: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x200bfbb: test   rax,rax
    0x200bfbe: je     200c191
    0x200bfc4: mov    rdi,rax
    0x200bfc7: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x200bfcc: mov    rbx,rax
    0x200bfcf: mov    rdi,r13
    0x200bfd2: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200bfd7: mov    rdi,rbx
    0x200bfda: mov    esi,eax
    0x200bfdc: call   1e74ba0 <GameCore::AI::Control::Manager::Find(unsigned int) const@plt>
    0x200bfe1: mov    r12,rax
    0x200bfe4: test   r12,r12
    0x200bfe7: je     200c191
    0x200bfed: mov    rax,QWORD PTR [r14]
    0x200bff0: mov    rax,QWORD PTR [rax+0x10]
    0x200bff4: mov    QWORD PTR [rsp+0x38],rax
    0x200bff9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200bffe: mov    rdi,rax
    0x200c001: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200c006: mov    DWORD PTR [rsp+0x8],eax
    0x200c00a: mov    rdi,rbp
    0x200c00d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x200c012: mov    DWORD PTR [rsp+0x4],eax
    0x200c016: mov    rax,QWORD PTR [rbp+0x0]
    0x200c01a: mov    rdi,rbp
    0x200c01d: call   QWORD PTR [rax+0x30]
    0x200c020: mov    QWORD PTR [rsp+0x30],rax
    0x200c025: mov    rdi,r13
    0x200c028: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200c02d: mov    DWORD PTR [rsp],eax
    0x200c030: mov    rdi,r13
    0x200c033: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200c038: mov    rdi,r13
    0x200c03b: mov    esi,eax
    0x200c03d: call   1f50860 <GameCore::AI::Control::Contract::GetStatusString(GameCore::AI::Control::Contract::ContractProgress) const@plt>
    0x200c042: mov    QWORD PTR [rsp+0x28],rax
    0x200c047: lea    rdi,[r13+0x170]
    0x200c04e: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x200c056: lea    rsi,[rsp+0x14]
    0x200c05b: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200c060: test   al,al
    0x200c062: je     200c082
    0x200c064: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200c069: mov    esi,DWORD PTR [r13+0x180]
    0x200c070: mov    rdi,rax
    0x200c073: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200c078: mov    rdi,rax
    0x200c07b: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x200c080: jmp    200c089
    0x200c082: lea    rax,[rip+0xdf1f85]        # 2dfe00e <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4de>
    0x200c089: mov    QWORD PTR [rsp+0x18],rax
    0x200c08e: lea    rdi,[r13+0x188]
    0x200c095: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x200c09d: lea    rsi,[rsp+0x10]
    0x200c0a2: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200c0a7: test   al,al
    0x200c0a9: je     200c0cc
    0x200c0ab: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200c0b0: mov    esi,DWORD PTR [r13+0x198]
    0x200c0b7: mov    rdi,rax
    0x200c0ba: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200c0bf: mov    rdi,rax
    0x200c0c2: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x200c0c7: mov    r15,rax
    0x200c0ca: jmp    200c0d3
    0x200c0cc: lea    r15,[rip+0xdf1f43]        # 2dfe016 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4e6>
    0x200c0d3: lea    rdi,[r13+0x1a0]
    0x200c0da: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200c0e2: lea    rsi,[rsp+0xc]
    0x200c0e7: call   1f32830 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::DistrictTypes const&) const@plt>
    0x200c0ec: test   al,al
    0x200c0ee: je     200c111
    0x200c0f0: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x200c0f5: mov    esi,DWORD PTR [r13+0x1b0]
    0x200c0fc: mov    rdi,rax
    0x200c0ff: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x200c104: mov    rdi,rax
    0x200c107: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x200c10c: mov    rbp,rax
    0x200c10f: jmp    200c118
    0x200c111: lea    rbp,[rip+0xdf1f0a]        # 2dfe022 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4f2>
    0x200c118: lea    rbx,[rsp+0x40]
    0x200c11d: mov    rdi,rbx
    0x200c120: mov    rsi,r13
    0x200c123: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200c128: mov    rdi,rbx
    0x200c12b: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x200c130: cvtss2sd xmm0,xmm0
    0x200c134: movsd  QWORD PTR [rsp+0x20],xmm0
    0x200c13a: mov    rdi,r12
    0x200c13d: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200c142: mov    rcx,QWORD PTR [rax]
    0x200c145: mov    rdi,rax
    0x200c148: call   QWORD PTR [rcx]
    0x200c14a: mov    rdi,rax
    0x200c14d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200c152: mov    rbx,rax
    0x200c155: sub    rsp,0x8
    0x200c159: lea    rsi,[rip+0xdf1e73]        # 2dfdfd3 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4a3>
    0x200c160: mov    al,0x1
    0x200c162: mov    rdi,r14
    0x200c165: mov    edx,DWORD PTR [rsp+0x10]
    0x200c169: mov    ecx,DWORD PTR [rsp+0xc]
    0x200c16d: mov    r8,QWORD PTR [rsp+0x38]
    0x200c172: mov    r9d,DWORD PTR [rsp+0x8]
    0x200c177: movsd  xmm0,QWORD PTR [rsp+0x28]
    0x200c17d: push   rbx
    0x200c17e: push   rbp
    0x200c17f: push   r15
    0x200c181: push   QWORD PTR [rsp+0x38]
    0x200c185: push   QWORD PTR [rsp+0x50]
    0x200c189: call   QWORD PTR [rsp+0x68]
    0x200c18d: add    rsp,0x30
    0x200c191: add    rsp,0x48
    0x200c195: pop    rbx
    0x200c196: pop    r12
    0x200c198: pop    r13
    0x200c19a: pop    r14
    0x200c19c: pop    r15
    0x200c19e: pop    rbp
    0x200c19f: ret
    */
    xp2::unimplemented(0x200bf70);
}

// Linux XP2 RVA 0x200c1a0
void UnitRequestContract::Read(Serialization::IStream & stream) {
    Contract::Read(stream);
    auto& in = stream.bytes;
    unsigned version;
    Simulation::MessageStream::Read(in, version);
    if (version != 1) throw std::invalid_argument("unsupported XP2 unit request version");
    readPayload(in);
}

void UnitRequestContract::loadArchiveFields(Serialization::IStream& stream) {
    Contract::loadArchiveFields(stream);
    readPayload(stream.bytes);
}

void UnitRequestContract::readPayload(std::istream& in) {
    m_desiredUnit.edit() = UnitTypes(Serialization::ReadHashToIndex(in, Definitions::GetUnitDefinitions()));
    m_desiredBuilding.edit() = BuildingTypes(Serialization::ReadHashToIndex(in, Definitions::GetBuildingDefinitions()));
    m_desiredDistrict.edit() = DistrictTypes(Serialization::ReadHashToIndex(in, Definitions::GetDistrictDefinitions()));
    Simulation::MessageStream::Read(in, m_desiredLocation.m_value);
    Simulation::MessageStream::Read(in, m_requiredCity.m_value);
    Simulation::MessageStream::Read(in, m_keepControl.m_value);
}

// Linux XP2 RVA 0x200c260
void UnitRequestContract::Write(Serialization::OStream & stream) const {
    Contract::Write(stream);
    auto& out = stream.bytes;
    Simulation::MessageStream::Write(out, 1u);
    Serialization::WriteIndexToHash(out, unsigned(m_desiredUnit.m_value), Definitions::GetUnitDefinitions());
    Serialization::WriteIndexToHash(out, unsigned(m_desiredBuilding.m_value), Definitions::GetBuildingDefinitions());
    Serialization::WriteIndexToHash(out, unsigned(m_desiredDistrict.m_value), Definitions::GetDistrictDefinitions());
    Simulation::MessageStream::Write(out, m_desiredLocation.m_value);
    Simulation::MessageStream::Write(out, m_requiredCity.m_value);
    Simulation::MessageStream::Write(out, m_keepControl.m_value);
}

} // namespace GameCore::AI::Control
