#include "GameCore/City/Training.hpp"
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
UnitRequestContract::UnitRequestContract() {
    auto bind = [this](auto& field, const char* name, auto initial) {
        field.m_owner = &archive;
        field.m_value = initial;
        archive.Register(name, &field.m_value);
    };
    bind(m_desiredUnit, "m_desiredUnit", UnitTypes{-1});
    bind(m_desiredBuilding, "m_desiredBuilding", BuildingTypes{-1});
    bind(m_desiredDistrict, "m_desiredDistrict", DistrictTypes{-1});
    bind(m_desiredLocation, "m_desiredLocation", PlotCoord::Default());
    bind(m_requiredCity, "m_requiredCity", UINT32_MAX);
    bind(m_keepControl, "m_keepControl", false);
}

// Linux XP2 RVA 0x2009cf0
// Linux XP2 RVA 0x2009b70
UnitRequestContract::~UnitRequestContract() {
    m_buildingCreatedHandle.Unsubscribe();
    m_districtCreatedHandle.Unsubscribe();
    m_unitCreatedHandle.Unsubscribe();
    for (int i = 0; i < 6; ++i) archive.ReleaseLast();
}

// XP2 pending 0x2009d10
void UnitRequestContract::InitializePostLoad() {
    /* XP2 assembly
    0x2009d10: push   r15
    0x2009d12: push   r14
    0x2009d14: push   r13
    0x2009d16: push   r12
    0x2009d18: push   rbx
    0x2009d19: sub    rsp,0xa0
    0x2009d20: mov    rbx,rdi
    0x2009d23: lea    rdi,[rbx+0x1d0]
    0x2009d2a: lea    rsi,[rip+0xdf438f]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x2009d31: call   1f21ab0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator!=(unsigned int const&) const@plt>
    0x2009d36: test   al,al
    0x2009d38: je     2009ee4
    0x2009d3e: mov    rdi,rbx
    0x2009d41: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x2009d46: cmp    eax,0x5
    0x2009d49: jne    2009ee4
    0x2009d4f: mov    rdi,rbx
    0x2009d52: call   1f6e810 <GameCore::AI::Control::Contract::GetPlayer() const@plt>
    0x2009d57: mov    edi,eax
    0x2009d59: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2009d5e: mov    r14,rax
    0x2009d61: lea    rdi,[rbx+0x188]
    0x2009d68: mov    DWORD PTR [rsp],0xffffffff
    0x2009d6f: mov    rsi,rsp
    0x2009d72: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x2009d77: test   al,al
    0x2009d79: je     2009de2
    0x2009d7b: lea    r15,[rbx+0x210]
    0x2009d82: mov    rdi,r15
    0x2009d85: call   1eac260 <GameCore::Message::Handle::get() const@plt>
    0x2009d8a: test   rax,rax
    0x2009d8d: jne    2009de2
    0x2009d8f: mov    rdi,r14
    0x2009d92: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2009d97: lea    r12,[rax+0x90]
    0x2009d9e: mov    rdx,QWORD PTR [rip+0x1b0683b]        # 3b105e0 <GameCore::AI::Control::UnitRequestContract::BuildingCreated(GameCore::BuildingTypes, unsigned int)+0x1b06670>
    0x2009da5: lea    r13,[rsp+0x70]
    0x2009daa: xor    ecx,ecx
    0x2009dac: mov    rdi,r13
    0x2009daf: mov    rsi,rbx
    0x2009db2: call   1ec36c0 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)> GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::BuildingTypes, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::BuildingTypes, unsigned int))@plt>
    0x2009db7: mov    rdi,rsp
    0x2009dba: mov    rsi,r12
    0x2009dbd: mov    rdx,r13
    0x2009dc0: call   1eaba30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::BuildingTypes, unsigned int)>)@plt>
    0x2009dc5: mov    rsi,rsp
    0x2009dc8: mov    rdi,r15
    0x2009dcb: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2009dd0: mov    rdi,rsp
    0x2009dd3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009dd8: lea    rdi,[rsp+0x70]
    0x2009ddd: call   1f47120 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)>::~function()@plt>
    0x2009de2: lea    rdi,[rbx+0x170]
    0x2009de9: mov    DWORD PTR [rsp],0xffffffff
    0x2009df0: mov    rsi,rsp
    0x2009df3: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x2009df8: test   al,al
    0x2009dfa: je     2009e63
    0x2009dfc: lea    r15,[rbx+0x200]
    0x2009e03: mov    rdi,r15
    0x2009e06: call   1eac260 <GameCore::Message::Handle::get() const@plt>
    0x2009e0b: test   rax,rax
    0x2009e0e: jne    2009e63
    0x2009e10: mov    rdi,r14
    0x2009e13: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2009e18: lea    r12,[rax+0xc0]
    0x2009e1f: mov    rdx,QWORD PTR [rip+0x1b00efa]        # 3b0ad20 <GameCore::AI::Control::UnitRequestContract::UnitCreated(GameCore::Unit::Instance*, unsigned int)+0x1b00d70>
    0x2009e26: lea    r13,[rsp+0x40]
    0x2009e2b: xor    ecx,ecx
    0x2009e2d: mov    rdi,r13
    0x2009e30: mov    rsi,rbx
    0x2009e33: call   1f22230 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)> GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::Unit::Instance*, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::Unit::Instance*, unsigned int))@plt>
    0x2009e38: mov    rdi,rsp
    0x2009e3b: mov    rsi,r12
    0x2009e3e: mov    rdx,r13
    0x2009e41: call   1e761f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>)@plt>
    0x2009e46: mov    rsi,rsp
    0x2009e49: mov    rdi,r15
    0x2009e4c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2009e51: mov    rdi,rsp
    0x2009e54: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009e59: lea    rdi,[rsp+0x40]
    0x2009e5e: call   1fa8710 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::~function()@plt>
    0x2009e63: lea    rdi,[rbx+0x1a0]
    0x2009e6a: mov    DWORD PTR [rsp],0xffffffff
    0x2009e71: mov    rsi,rsp
    0x2009e74: call   1f32830 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::DistrictTypes const&) const@plt>
    0x2009e79: test   al,al
    0x2009e7b: je     2009ee4
    0x2009e7d: lea    r15,[rbx+0x220]
    0x2009e84: mov    rdi,r15
    0x2009e87: call   1eac260 <GameCore::Message::Handle::get() const@plt>
    0x2009e8c: test   rax,rax
    0x2009e8f: jne    2009ee4
    0x2009e91: mov    rdi,r14
    0x2009e94: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2009e99: lea    r14,[rax+0xa8]
    0x2009ea0: mov    rdx,QWORD PTR [rip+0x1b03251]        # 3b0d0f8 <GameCore::AI::Control::UnitRequestContract::DistrictCreated(GameCore::DistrictTypes, unsigned int)+0x1b03058>
    0x2009ea7: lea    r12,[rsp+0x10]
    0x2009eac: xor    ecx,ecx
    0x2009eae: mov    rdi,r12
    0x2009eb1: mov    rsi,rbx
    0x2009eb4: call   1f1bd20 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)> GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::DistrictTypes, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::DistrictTypes, unsigned int))@plt>
    0x2009eb9: mov    rdi,rsp
    0x2009ebc: mov    rsi,r14
    0x2009ebf: mov    rdx,r12
    0x2009ec2: call   1e2dbf0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::DistrictTypes, unsigned int)>)@plt>
    0x2009ec7: mov    rsi,rsp
    0x2009eca: mov    rdi,r15
    0x2009ecd: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2009ed2: mov    rdi,rsp
    0x2009ed5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009eda: lea    rdi,[rsp+0x10]
    0x2009edf: call   1fa3210 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)>::~function()@plt>
    0x2009ee4: mov    rdi,rbx
    0x2009ee7: call   1f26400 <GameCore::AI::Control::Contract::InitializePostLoad()@plt>
    0x2009eec: add    rsp,0xa0
    0x2009ef3: pop    rbx
    0x2009ef4: pop    r12
    0x2009ef6: pop    r13
    0x2009ef8: pop    r14
    0x2009efa: pop    r15
    0x2009efc: ret
    0x2009efd: mov    rbx,rax
    0x2009f00: mov    rdi,rsp
    0x2009f03: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009f08: jmp    2009f0d
    0x2009f0a: mov    rbx,rax
    0x2009f0d: lea    rdi,[rsp+0x10]
    0x2009f12: call   1fa3210 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)>::~function()@plt>
    0x2009f17: mov    rdi,rbx
    0x2009f1a: call   1f76d40 <_Unwind_Resume@plt>
    0x2009f1f: mov    rbx,rax
    0x2009f22: mov    rdi,rsp
    0x2009f25: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009f2a: jmp    2009f2f
    0x2009f2c: mov    rbx,rax
    0x2009f2f: lea    rdi,[rsp+0x40]
    0x2009f34: call   1fa8710 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::~function()@plt>
    0x2009f39: mov    rdi,rbx
    0x2009f3c: call   1f76d40 <_Unwind_Resume@plt>
    0x2009f41: mov    rbx,rax
    0x2009f44: mov    rdi,rsp
    0x2009f47: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009f4c: jmp    2009f51
    0x2009f4e: mov    rbx,rax
    0x2009f51: lea    rdi,[rsp+0x70]
    0x2009f56: call   1f47120 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)>::~function()@plt>
    0x2009f5b: mov    rdi,rbx
    0x2009f5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2009d10);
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
        (GetProgress() != Progress::active && GetProgress() != Progress::accepted)) return;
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
    m_desiredUnit.m_value = unit;
    m_requiredCity.m_value = requiredCity;
    m_keepControl.m_value = keepControl;
    FixedPointT<8> value;
    value = presentValue;
    SetPresentValue(value);
    instance = &player;
    const auto& bound = std::as_const(player);
    const auto boost = bound.GetGrandStrategicAI().GetUnitPriorityBoost(unit);
    const int adjusted = static_cast<int>(static_cast<unsigned>(priority) + boost);
    if (!bound.GetMilitaryAI().CanConstructUnits()) m_desiredUnit.m_value = UnitTypes{-1};
    return InitializeBase(PlayerTypes(player.GetID()), owner, adjusted);
}

// Linux XP2 RVA 0x200a210
GameCore::AI::Control::Handle UnitRequestContract::Initialize(GameCore::BuildingTypes building, Simulation::PlotCoord location, GameCore::Player::Instance& player, unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity) {
    m_desiredBuilding.m_value = building;
    m_desiredLocation.m_value = location;
    m_requiredCity.m_value = requiredCity;
    FixedPointT<8> value;
    value = presentValue;
    SetPresentValue(value);
    instance = &player;
    return InitializeBase(PlayerTypes(player.GetID()), owner, static_cast<int>(priority));
}

// Linux XP2 RVA 0x200a2e0
GameCore::AI::Control::Handle UnitRequestContract::Initialize(GameCore::DistrictTypes district, Simulation::PlotCoord location, GameCore::Player::Instance& player, unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity) {
    m_desiredDistrict.m_value = district;
    m_desiredLocation.m_value = location;
    m_requiredCity.m_value = requiredCity;
    FixedPointT<8> value;
    value = presentValue;
    SetPresentValue(value);
    instance = &player;
    return InitializeBase(PlayerTypes(player.GetID()), owner, static_cast<int>(priority));
}

// Linux XP2 RVA 0x200a3b0
bool UnitRequestContract::Execute(GameCore::AI::CityBuild & controller) {
    using Simulation::AICities::Progress;
    SetStatus(Progress::active);
    const auto reserved = controller.GetReservedPlot(GetOwner(), 0);
    const bool started =
        (GetUnit() != UnitTypes{-1} && controller.BuildUnit(int(GetUnit()), GetPresentValue().GetRaw())) ||
        (GetBuilding() != BuildingTypes{-1} &&
         controller.BuildBuilding(int(GetBuilding()), GetPresentValue().GetRaw(), m_desiredLocation.m_value)) ||
        (GetDistrict() != DistrictTypes{-1} &&
         controller.BuildDistrict(GetDistrict(), GetPresentValue().GetRaw(), reserved));
    if (!started) {
        SetStatus(Progress::failed);
        return false;
    }
    const auto& city = *controller.GetCity();
    m_requiredCity.m_value = city.GetID();
    // 0x200a537 skips all three subscriptions when the host returns no file.
    // Standalone games without a host use the connected production path.
    if (auto* logging = Context::Globals::GetLogging(); logging && !logging->GetLogFile(0xcbf885acu))
        return true;
    auto& owner = controller.manager.roster.player.world.cities.grants.game.players.at(city.GetOwner());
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
    const bool live = !controller.evaluators.empty();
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
                const auto& extra = controller.manager.buildings.at(type);
                if (!extra.defense && !extra.outer_defense) return false;
            } else if (live) {
                const auto* zone = Definitions::GetDistrictDefinitions().At(type);
                if (!zone || !zone->GetHitPoints().value_or(0)) return false;
            } else if (!queue.effects.districts->player.definitions[type].hit_points.value_or(0)) return false;
        }
        if (GetProgress() == Progress::active && queue.GetCurrentProduction(kind) != type) return false;
        if (GetTimeLimit() > 0 && structureTurns(controller, {kind, type}) > GetTimeLimit()) return false;
        if (building) {
            Simulation::ConstructionResults results;
            (void)queue.CanConstruct(type, results);
            if (GetProgress() == Progress::completed) return true;
            return !results.blocked && !(row ? row->IsMustPurchase() : controller.manager.buildings.at(type).must_purchase);
        }
        Simulation::ZoningResults results;
        const auto* plot = instance->game->map->GetPlot(m_desiredLocation.m_value);
        (void)queue.CanZoneFront(type, plot ? plot->index : -1, &results);
        return GetProgress() == Progress::completed || (!results.blocked && !results.population);
    }
    const int unit = static_cast<int>(GetUnit());
    if (unit == -1) return false;
    const auto* row = live ? Definitions::GetUnitDefinitions().At(unit) : nullptr;
    if (live && !row) return false;
    const auto* training = queue.effects.units;
    if (!training || unsigned(unit) >= training->definitions.size()) return false;
    const auto& definition = training->definitions[unit];
    const int combat = row ? row->GetCombat() : definition.combat;
    if (GetProgress() == Progress::submitted && !combat &&
        queue.GetCurrentProduction(Simulation::ProductionKind::unit) == unit) return false;
    if (controller.DefensiveBuildsOnly()) {
        if (!combat || (row ? row->GetBombard() : definition.bombard) > 0) return false;
        const auto* tags = live ? Context::Globals::GetTags() : training->tags;
        if (tags && tags->HasTag(row ? row->GetTypeHash() : definition.hash, "CLASS_RECON")) return false;
    }
    const int domain = row ? Simulation::NameToDomainType(row->GetDomainHash()) : definition.domain;
    if (domain == 0) {
        const auto* terrain = controller.manager.roster.player.world.cities.terrain_builder;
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
    if (GetProgress() == Progress::active &&
        queue.GetCurrentProduction(Simulation::ProductionKind::unit) != unit) return false;
    if (GetTimeLimit() > 0 && unitTurns(controller, unit) > GetTimeLimit()) return false;
    if (GetProgress() == Progress::completed) return true;
    if (row ? row->IsMustPurchase() : controller.manager.units.at(unit).must_purchase) return false;
    return queue.CanTrain(unit, 0, false);
}

// XP2 pending 0x200b480
bool UnitRequestContract::Execute(GameCore::AI::Economic & controller) {
    /* XP2 assembly
    0x200b480: push   rbp
    0x200b481: push   r15
    0x200b483: push   r14
    0x200b485: push   r13
    0x200b487: push   r12
    0x200b489: push   rbx
    0x200b48a: sub    rsp,0x28
    0x200b48e: mov    r12,rsi
    0x200b491: mov    rbx,rdi
    0x200b494: lea    rbp,[rbx+0x170]
    0x200b49b: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200b4a3: lea    rsi,[rsp+0x8]
    0x200b4a8: mov    rdi,rbp
    0x200b4ab: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200b4b0: test   al,al
    0x200b4b2: je     200b4f9
    0x200b4b4: lea    rdi,[rbx+0x1d0]
    0x200b4bb: lea    rsi,[rip+0xdf2bfe]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x200b4c2: call   1f21ab0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator!=(unsigned int const&) const@plt>
    0x200b4c7: test   al,al
    0x200b4c9: je     200b565
    0x200b4cf: mov    rdi,r12
    0x200b4d2: call   1f06fb0 <GameCore::AI::Economic::GetOwner() const@plt>
    0x200b4d7: mov    edi,eax
    0x200b4d9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b4de: mov    rdi,rax
    0x200b4e1: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x200b4e6: mov    esi,DWORD PTR [rbx+0x1e0]
    0x200b4ec: mov    rdi,rax
    0x200b4ef: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x200b4f4: mov    rsi,rax
    0x200b4f7: jmp    200b567
    0x200b4f9: lea    rbp,[rbx+0x188]
    0x200b500: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200b508: lea    rsi,[rsp+0x8]
    0x200b50d: mov    rdi,rbp
    0x200b510: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200b515: test   al,al
    0x200b517: je     200b76e
    0x200b51d: lea    rdi,[rbx+0x1d0]
    0x200b524: lea    rsi,[rip+0xdf2b95]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x200b52b: call   1f21ab0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator!=(unsigned int const&) const@plt>
    0x200b530: test   al,al
    0x200b532: je     200b676
    0x200b538: mov    rdi,r12
    0x200b53b: call   1f06fb0 <GameCore::AI::Economic::GetOwner() const@plt>
    0x200b540: mov    edi,eax
    0x200b542: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b547: mov    rdi,rax
    0x200b54a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x200b54f: mov    esi,DWORD PTR [rbx+0x1e0]
    0x200b555: mov    rdi,rax
    0x200b558: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x200b55d: mov    rsi,rax
    0x200b560: jmp    200b678
    0x200b565: xor    esi,esi
    0x200b567: mov    edx,DWORD PTR [rbx+0x180]
    0x200b56d: xor    r14d,r14d
    0x200b570: xor    ecx,ecx
    0x200b572: mov    rdi,r12
    0x200b575: call   1e21960 <GameCore::AI::Economic::TryPurchaseUnit(GameCore::City::Instance*, GameCore::UnitTypes, GameCore::MilitaryFormationTypes)@plt>
    0x200b57a: test   al,al
    0x200b57c: je     200b771
    0x200b582: mov    esi,0x7
    0x200b587: mov    rdi,rbx
    0x200b58a: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200b58f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200b594: mov    rcx,QWORD PTR [rax]
    0x200b597: mov    esi,0xcbf885ac
    0x200b59c: mov    rdi,rax
    0x200b59f: call   QWORD PTR [rcx+0x48]
    0x200b5a2: mov    r15,rax
    0x200b5a5: mov    r14b,0x1
    0x200b5a8: test   r15,r15
    0x200b5ab: je     200b771
    0x200b5b1: mov    rdi,r12
    0x200b5b4: call   1f06fb0 <GameCore::AI::Economic::GetOwner() const@plt>
    0x200b5b9: mov    edi,eax
    0x200b5bb: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b5c0: mov    rdi,rax
    0x200b5c3: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x200b5c8: mov    r13,rax
    0x200b5cb: mov    rdi,rbx
    0x200b5ce: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200b5d3: mov    rdi,r13
    0x200b5d6: mov    esi,eax
    0x200b5d8: call   1e74ba0 <GameCore::AI::Control::Manager::Find(unsigned int) const@plt>
    0x200b5dd: mov    r13,rax
    0x200b5e0: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200b5e8: lea    rsi,[rsp+0x8]
    0x200b5ed: mov    rdi,rbp
    0x200b5f0: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200b5f5: test   al,al
    0x200b5f7: je     200b771
    0x200b5fd: mov    rax,QWORD PTR [r15]
    0x200b600: mov    rax,QWORD PTR [rax+0x10]
    0x200b604: mov    QWORD PTR [rsp+0x10],rax
    0x200b609: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200b60e: mov    rdi,rax
    0x200b611: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200b616: mov    DWORD PTR [rsp+0xc],eax
    0x200b61a: mov    rdi,r12
    0x200b61d: call   1f06fb0 <GameCore::AI::Economic::GetOwner() const@plt>
    0x200b622: mov    ebp,eax
    0x200b624: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200b629: mov    esi,DWORD PTR [rbx+0x180]
    0x200b62f: mov    rdi,rax
    0x200b632: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200b637: mov    rdi,rax
    0x200b63a: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x200b63f: test   r13,r13
    0x200b642: mov    DWORD PTR [rsp+0x20],ebp
    0x200b646: mov    QWORD PTR [rsp+0x18],rax
    0x200b64b: je     200b783
    0x200b651: mov    r12d,DWORD PTR [rsp+0xc]
    0x200b656: mov    rdi,r13
    0x200b659: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200b65e: mov    rcx,QWORD PTR [rax]
    0x200b661: mov    rdi,rax
    0x200b664: call   QWORD PTR [rcx]
    0x200b666: mov    rdi,rax
    0x200b669: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200b66e: mov    r13,rax
    0x200b671: jmp    200b78f
    0x200b676: xor    esi,esi
    0x200b678: mov    edx,DWORD PTR [rbx+0x198]
    0x200b67e: mov    rdi,r12
    0x200b681: call   1e7f070 <GameCore::AI::Economic::TryPurchaseBuilding(GameCore::City::Instance*, GameCore::BuildingTypes)@plt>
    0x200b686: test   al,al
    0x200b688: je     200b76e
    0x200b68e: mov    esi,0x7
    0x200b693: mov    rdi,rbx
    0x200b696: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200b69b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200b6a0: mov    rcx,QWORD PTR [rax]
    0x200b6a3: mov    esi,0xcbf885ac
    0x200b6a8: mov    rdi,rax
    0x200b6ab: call   QWORD PTR [rcx+0x48]
    0x200b6ae: mov    r15,rax
    0x200b6b1: mov    r14b,0x1
    0x200b6b4: test   r15,r15
    0x200b6b7: je     200b771
    0x200b6bd: mov    rdi,r12
    0x200b6c0: call   1f06fb0 <GameCore::AI::Economic::GetOwner() const@plt>
    0x200b6c5: mov    edi,eax
    0x200b6c7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b6cc: mov    rdi,rax
    0x200b6cf: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x200b6d4: mov    r13,rax
    0x200b6d7: mov    rdi,rbx
    0x200b6da: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200b6df: mov    rdi,r13
    0x200b6e2: mov    esi,eax
    0x200b6e4: call   1e74ba0 <GameCore::AI::Control::Manager::Find(unsigned int) const@plt>
    0x200b6e9: mov    r13,rax
    0x200b6ec: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200b6f4: lea    rsi,[rsp+0x8]
    0x200b6f9: mov    rdi,rbp
    0x200b6fc: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200b701: test   al,al
    0x200b703: je     200b771
    0x200b705: mov    rax,QWORD PTR [r15]
    0x200b708: mov    rax,QWORD PTR [rax+0x10]
    0x200b70c: mov    QWORD PTR [rsp+0x20],rax
    0x200b711: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200b716: mov    rdi,rax
    0x200b719: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200b71e: mov    DWORD PTR [rsp+0x18],eax
    0x200b722: mov    rdi,r12
    0x200b725: call   1f06fb0 <GameCore::AI::Economic::GetOwner() const@plt>
    0x200b72a: mov    DWORD PTR [rsp+0x10],eax
    0x200b72e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200b733: mov    esi,DWORD PTR [rbx+0x198]
    0x200b739: mov    rdi,rax
    0x200b73c: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200b741: mov    rdi,rax
    0x200b744: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x200b749: mov    r12,rax
    0x200b74c: test   r13,r13
    0x200b74f: je     200b7be
    0x200b751: mov    rdi,r13
    0x200b754: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200b759: mov    rcx,QWORD PTR [rax]
    0x200b75c: mov    rdi,rax
    0x200b75f: call   QWORD PTR [rcx]
    0x200b761: mov    rdi,rax
    0x200b764: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200b769: mov    rbp,rax
    0x200b76c: jmp    200b7c5
    0x200b76e: xor    r14d,r14d
    0x200b771: mov    eax,r14d
    0x200b774: add    rsp,0x28
    0x200b778: pop    rbx
    0x200b779: pop    r12
    0x200b77b: pop    r13
    0x200b77d: pop    r14
    0x200b77f: pop    r15
    0x200b781: pop    rbp
    0x200b782: ret
    0x200b783: mov    r12d,DWORD PTR [rsp+0xc]
    0x200b788: lea    r13,[rip+0xdf27e2]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x200b78f: mov    rbp,QWORD PTR [rsp+0x10]
    0x200b794: mov    rdi,rbx
    0x200b797: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200b79c: mov    DWORD PTR [rsp],eax
    0x200b79f: lea    rsi,[rip+0xdf27d3]        # 2dfdf79 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x449>
    0x200b7a6: xor    eax,eax
    0x200b7a8: mov    rdi,r15
    0x200b7ab: mov    edx,r12d
    0x200b7ae: mov    ecx,DWORD PTR [rsp+0x20]
    0x200b7b2: mov    r8,QWORD PTR [rsp+0x18]
    0x200b7b7: mov    r9,r13
    0x200b7ba: call   rbp
    0x200b7bc: jmp    200b771
    0x200b7be: lea    rbp,[rip+0xdf27ac]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x200b7c5: mov    rdi,rbx
    0x200b7c8: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200b7cd: mov    DWORD PTR [rsp],eax
    0x200b7d0: lea    rsi,[rip+0xdf27a2]        # 2dfdf79 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x449>
    0x200b7d7: xor    eax,eax
    0x200b7d9: mov    rdi,r15
    0x200b7dc: mov    edx,DWORD PTR [rsp+0x18]
    0x200b7e0: mov    ecx,DWORD PTR [rsp+0x10]
    0x200b7e4: mov    r8,r12
    0x200b7e7: mov    r9,rbp
    0x200b7ea: call   QWORD PTR [rsp+0x20]
    0x200b7ee: jmp    200b771
    */
    xp2::unimplemented(0x200b480);
}

// Linux XP2 RVA 0x200b7f0
bool UnitRequestContract::Update(const GameCore::AI::Economic &) { return true; }

// XP2 pending 0x200b800
bool UnitRequestContract::Validate(const GameCore::AI::Economic & controller) const {
    /* XP2 assembly
    0x200b800: push   rbx
    0x200b801: sub    rsp,0x10
    0x200b805: mov    rbx,rdi
    0x200b808: lea    rdi,[rbx+0x1a0]
    0x200b80f: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200b817: lea    rsi,[rsp+0xc]
    0x200b81c: call   1f32830 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::DistrictTypes const&) const@plt>
    0x200b821: test   al,al
    0x200b823: je     200b82c
    0x200b825: xor    eax,eax
    0x200b827: jmp    200b8c5
    0x200b82c: lea    rdi,[rbx+0x170]
    0x200b833: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200b83b: lea    rsi,[rsp+0x8]
    0x200b840: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200b845: test   al,al
    0x200b847: je     200b866
    0x200b849: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200b84e: mov    esi,DWORD PTR [rbx+0x180]
    0x200b854: mov    rdi,rax
    0x200b857: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200b85c: mov    rdi,rax
    0x200b85f: call   1f98ca0 <GameCore::Definition::Unit::GetPurchaseYieldHash() const@plt>
    0x200b864: jmp    200b8bd
    0x200b866: lea    rdi,[rbx+0x188]
    0x200b86d: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x200b875: lea    rsi,[rsp+0x4]
    0x200b87a: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200b87f: test   al,al
    0x200b881: je     200b825
    0x200b883: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200b888: mov    esi,DWORD PTR [rbx+0x198]
    0x200b88e: mov    rdi,rax
    0x200b891: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200b896: mov    rdi,rax
    0x200b899: call   1eb3090 <GameCore::Definition::Building::IsRequiresPlacement() const@plt>
    0x200b89e: test   al,al
    0x200b8a0: jne    200b825
    0x200b8a2: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200b8a7: mov    esi,DWORD PTR [rbx+0x198]
    0x200b8ad: mov    rdi,rax
    0x200b8b0: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200b8b5: mov    rdi,rax
    0x200b8b8: call   1ef1f30 <GameCore::Definition::Building::GetPurchaseYieldHash() const@plt>
    0x200b8bd: cmp    eax,0xb761634a
    0x200b8c2: sete   al
    0x200b8c5: add    rsp,0x10
    0x200b8c9: pop    rbx
    0x200b8ca: ret
    */
    xp2::unimplemented(0x200b800);
}

// XP2 pending 0x200b8d0
bool UnitRequestContract::Execute(GameCore::AI::Religious & controller) {
    /* XP2 assembly
    0x200b8d0: push   rbp
    0x200b8d1: push   r15
    0x200b8d3: push   r14
    0x200b8d5: push   r13
    0x200b8d7: push   r12
    0x200b8d9: push   rbx
    0x200b8da: sub    rsp,0x78
    0x200b8de: mov    r14,rsi
    0x200b8e1: mov    r13,rdi
    0x200b8e4: lea    r15,[r13+0x170]
    0x200b8eb: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x200b8f3: lea    rsi,[rsp+0x10]
    0x200b8f8: mov    rdi,r15
    0x200b8fb: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200b900: test   al,al
    0x200b902: je     200b952
    0x200b904: mov    rdi,r14
    0x200b907: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200b90c: mov    edi,eax
    0x200b90e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b913: mov    rbp,rax
    0x200b916: lea    rdi,[r13+0x1d0]
    0x200b91d: lea    rsi,[rip+0xdf279c]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x200b924: call   1f21ab0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator!=(unsigned int const&) const@plt>
    0x200b929: test   al,al
    0x200b92b: mov    QWORD PTR [rsp+0x20],r15
    0x200b930: je     200b9bc
    0x200b936: mov    rdi,rbp
    0x200b939: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x200b93e: mov    esi,DWORD PTR [r13+0x1e0]
    0x200b945: mov    rdi,rax
    0x200b948: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x200b94d: mov    r12,rax
    0x200b950: jmp    200b9bf
    0x200b952: lea    rdi,[r13+0x188]
    0x200b959: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x200b961: lea    rsi,[rsp+0x10]
    0x200b966: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200b96b: test   al,al
    0x200b96d: je     200bc59
    0x200b973: lea    rdi,[r13+0x1d0]
    0x200b97a: lea    rsi,[rip+0xdf273f]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x200b981: call   1f21ab0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator!=(unsigned int const&) const@plt>
    0x200b986: test   al,al
    0x200b988: je     200bb5b
    0x200b98e: mov    rdi,r14
    0x200b991: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200b996: mov    edi,eax
    0x200b998: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b99d: mov    rdi,rax
    0x200b9a0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x200b9a5: mov    esi,DWORD PTR [r13+0x1e0]
    0x200b9ac: mov    rdi,rax
    0x200b9af: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x200b9b4: mov    rsi,rax
    0x200b9b7: jmp    200bb5d
    0x200b9bc: xor    r12d,r12d
    0x200b9bf: lea    rdi,[rsp+0x10]
    0x200b9c4: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x200b9c9: mov    rdi,rbp
    0x200b9cc: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x200b9d1: mov    rbx,rax
    0x200b9d4: lea    r15,[rsp+0x40]
    0x200b9d9: mov    rdi,r15
    0x200b9dc: mov    rsi,r13
    0x200b9df: call   200bd20 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameCore::AI::Control::UnitRequestContract::Execute(GameCore::AI::Religious&)::$_1, void>(GameCore::AI::Control::UnitRequestContract::Execute(GameCore::AI::Religious&)::$_1)>
    0x200b9e4: lea    rsi,[rbx+0x60]
    0x200b9e8: lea    rdi,[rsp+0x30]
    0x200b9ed: mov    rdx,r15
    0x200b9f0: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x200b9f5: lea    rdi,[rsp+0x10]
    0x200b9fa: lea    rsi,[rsp+0x30]
    0x200b9ff: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x200ba04: lea    rdi,[rsp+0x30]
    0x200ba09: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200ba0e: lea    rdi,[rsp+0x40]
    0x200ba13: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x200ba18: mov    edx,DWORD PTR [r13+0x180]
    0x200ba1f: xor    ecx,ecx
    0x200ba21: mov    rdi,r14
    0x200ba24: mov    rsi,r12
    0x200ba27: call   1fa3220 <GameCore::AI::Religious::TryPurchaseUnit(GameCore::City::Instance*, GameCore::UnitTypes, GameCore::MilitaryFormationTypes)@plt>
    0x200ba2c: test   al,al
    0x200ba2e: je     200bb34
    0x200ba34: mov    esi,0x7
    0x200ba39: mov    rdi,r13
    0x200ba3c: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200ba41: mov    rdi,rbp
    0x200ba44: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x200ba49: lea    rdi,[rax+0x60]
    0x200ba4d: lea    rsi,[rsp+0x10]
    0x200ba52: call   1e459e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x200ba57: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200ba5c: mov    rcx,QWORD PTR [rax]
    0x200ba5f: mov    esi,0xcbf885ac
    0x200ba64: mov    rdi,rax
    0x200ba67: call   QWORD PTR [rcx+0x48]
    0x200ba6a: mov    r12,rax
    0x200ba6d: test   r12,r12
    0x200ba70: je     200bc8b
    0x200ba76: mov    rdi,r14
    0x200ba79: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200ba7e: mov    edi,eax
    0x200ba80: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200ba85: mov    rdi,rax
    0x200ba88: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x200ba8d: mov    rbx,rax
    0x200ba90: mov    rdi,r13
    0x200ba93: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200ba98: mov    rdi,rbx
    0x200ba9b: mov    esi,eax
    0x200ba9d: call   1e74ba0 <GameCore::AI::Control::Manager::Find(unsigned int) const@plt>
    0x200baa2: mov    rbp,rax
    0x200baa5: mov    DWORD PTR [rsp+0x30],0xffffffff
    0x200baad: lea    rsi,[rsp+0x30]
    0x200bab2: mov    rdi,QWORD PTR [rsp+0x20]
    0x200bab7: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200babc: test   al,al
    0x200babe: je     200bc8b
    0x200bac4: mov    rax,QWORD PTR [r12]
    0x200bac8: mov    rax,QWORD PTR [rax+0x10]
    0x200bacc: mov    QWORD PTR [rsp+0x20],rax
    0x200bad1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200bad6: mov    rdi,rax
    0x200bad9: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200bade: mov    r15d,eax
    0x200bae1: mov    rdi,r14
    0x200bae4: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200bae9: mov    r14d,eax
    0x200baec: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200baf1: mov    esi,DWORD PTR [r13+0x180]
    0x200baf8: mov    rdi,rax
    0x200bafb: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200bb00: mov    rdi,rax
    0x200bb03: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x200bb08: mov    rbx,rax
    0x200bb0b: test   rbp,rbp
    0x200bb0e: je     200bc5d
    0x200bb14: mov    rdi,rbp
    0x200bb17: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200bb1c: mov    rcx,QWORD PTR [rax]
    0x200bb1f: mov    rdi,rax
    0x200bb22: call   QWORD PTR [rcx]
    0x200bb24: mov    rdi,rax
    0x200bb27: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200bb2c: mov    rbp,rax
    0x200bb2f: jmp    200bc64
    0x200bb34: mov    rdi,rbp
    0x200bb37: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x200bb3c: lea    rdi,[rax+0x60]
    0x200bb40: lea    rsi,[rsp+0x10]
    0x200bb45: call   1e459e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x200bb4a: lea    rdi,[rsp+0x10]
    0x200bb4f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200bb54: xor    ebp,ebp
    0x200bb56: jmp    200bc98
    0x200bb5b: xor    esi,esi
    0x200bb5d: mov    edx,DWORD PTR [r13+0x198]
    0x200bb64: mov    rdi,r14
    0x200bb67: call   1f40c60 <GameCore::AI::Religious::TryPurchaseBuilding(GameCore::City::Instance*, GameCore::BuildingTypes)@plt>
    0x200bb6c: test   al,al
    0x200bb6e: je     200bc59
    0x200bb74: mov    esi,0x7
    0x200bb79: mov    rdi,r13
    0x200bb7c: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200bb81: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200bb86: mov    rcx,QWORD PTR [rax]
    0x200bb89: mov    esi,0xcbf885ac
    0x200bb8e: mov    rdi,rax
    0x200bb91: call   QWORD PTR [rcx+0x48]
    0x200bb94: mov    r12,rax
    0x200bb97: mov    bpl,0x1
    0x200bb9a: test   r12,r12
    0x200bb9d: je     200bc98
    0x200bba3: mov    rdi,r14
    0x200bba6: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200bbab: mov    edi,eax
    0x200bbad: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200bbb2: mov    rdi,rax
    0x200bbb5: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x200bbba: mov    rbx,rax
    0x200bbbd: mov    rdi,r13
    0x200bbc0: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200bbc5: mov    rdi,rbx
    0x200bbc8: mov    esi,eax
    0x200bbca: call   1e74ba0 <GameCore::AI::Control::Manager::Find(unsigned int) const@plt>
    0x200bbcf: mov    rbx,rax
    0x200bbd2: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x200bbda: lea    rsi,[rsp+0x10]
    0x200bbdf: mov    rdi,r15
    0x200bbe2: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200bbe7: test   al,al
    0x200bbe9: je     200bc98
    0x200bbef: mov    rax,QWORD PTR [r12]
    0x200bbf3: mov    rax,QWORD PTR [rax+0x10]
    0x200bbf7: mov    QWORD PTR [rsp+0x20],rax
    0x200bbfc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200bc01: mov    rdi,rax
    0x200bc04: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200bc09: mov    DWORD PTR [rsp+0x2c],eax
    0x200bc0d: mov    rdi,r14
    0x200bc10: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200bc15: mov    r14d,eax
    0x200bc18: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200bc1d: mov    esi,DWORD PTR [r13+0x198]
    0x200bc24: mov    rdi,rax
    0x200bc27: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200bc2c: mov    rdi,rax
    0x200bc2f: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x200bc34: mov    r15,rax
    0x200bc37: test   rbx,rbx
    0x200bc3a: je     200bca9
    0x200bc3c: mov    rdi,rbx
    0x200bc3f: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200bc44: mov    rcx,QWORD PTR [rax]
    0x200bc47: mov    rdi,rax
    0x200bc4a: call   QWORD PTR [rcx]
    0x200bc4c: mov    rdi,rax
    0x200bc4f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200bc54: mov    rbx,rax
    0x200bc57: jmp    200bcb0
    0x200bc59: xor    ebp,ebp
    0x200bc5b: jmp    200bc98
    0x200bc5d: lea    rbp,[rip+0xdf230d]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x200bc64: mov    rdi,r13
    0x200bc67: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200bc6c: mov    DWORD PTR [rsp],eax
    0x200bc6f: lea    rsi,[rip+0xdf232d]        # 2dfdfa3 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x473>
    0x200bc76: xor    eax,eax
    0x200bc78: mov    rdi,r12
    0x200bc7b: mov    edx,r15d
    0x200bc7e: mov    ecx,r14d
    0x200bc81: mov    r8,rbx
    0x200bc84: mov    r9,rbp
    0x200bc87: call   QWORD PTR [rsp+0x20]
    0x200bc8b: lea    rdi,[rsp+0x10]
    0x200bc90: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200bc95: mov    bpl,0x1
    0x200bc98: mov    eax,ebp
    0x200bc9a: add    rsp,0x78
    0x200bc9e: pop    rbx
    0x200bc9f: pop    r12
    0x200bca1: pop    r13
    0x200bca3: pop    r14
    0x200bca5: pop    r15
    0x200bca7: pop    rbp
    0x200bca8: ret
    0x200bca9: lea    rbx,[rip+0xdf22c1]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x200bcb0: mov    rdi,r13
    0x200bcb3: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200bcb8: mov    DWORD PTR [rsp],eax
    0x200bcbb: lea    rsi,[rip+0xdf22e1]        # 2dfdfa3 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x473>
    0x200bcc2: xor    eax,eax
    0x200bcc4: mov    rdi,r12
    0x200bcc7: mov    edx,DWORD PTR [rsp+0x2c]
    0x200bccb: mov    ecx,r14d
    0x200bcce: mov    r8,r15
    0x200bcd1: mov    r9,rbx
    0x200bcd4: call   QWORD PTR [rsp+0x20]
    0x200bcd8: jmp    200bc98
    0x200bcda: jmp    200bcfe
    0x200bcdc: jmp    200bcfe
    0x200bcde: mov    rbx,rax
    0x200bce1: lea    rdi,[rsp+0x30]
    0x200bce6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200bceb: jmp    200bcf0
    0x200bced: mov    rbx,rax
    0x200bcf0: lea    rdi,[rsp+0x40]
    0x200bcf5: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x200bcfa: jmp    200bd01
    0x200bcfc: jmp    200bcfe
    0x200bcfe: mov    rbx,rax
    0x200bd01: lea    rdi,[rsp+0x10]
    0x200bd06: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200bd0b: mov    rdi,rbx
    0x200bd0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x200b8d0);
}

// Linux XP2 RVA 0x200bd40
bool UnitRequestContract::Update(const GameCore::AI::Religious &) { return true; }

// XP2 pending 0x200bd50
bool UnitRequestContract::Validate(const GameCore::AI::Religious & controller) const {
    /* XP2 assembly
    0x200bd50: push   rbp
    0x200bd51: push   r15
    0x200bd53: push   r14
    0x200bd55: push   rbx
    0x200bd56: sub    rsp,0x18
    0x200bd5a: mov    r15,rsi
    0x200bd5d: mov    rbx,rdi
    0x200bd60: lea    rdi,[rbx+0x170]
    0x200bd67: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200bd6f: lea    rsi,[rsp+0x8]
    0x200bd74: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200bd79: test   al,al
    0x200bd7b: je     200be72
    0x200bd81: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200bd86: mov    esi,DWORD PTR [rbx+0x180]
    0x200bd8c: mov    rdi,rax
    0x200bd8f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200bd94: mov    rbp,rax
    0x200bd97: mov    rdi,rbp
    0x200bd9a: call   1f98ca0 <GameCore::Definition::Unit::GetPurchaseYieldHash() const@plt>
    0x200bd9f: mov    r14b,0x1
    0x200bda2: cmp    eax,0x7f0f8e76
    0x200bda7: je     200bf5c
    0x200bdad: mov    rdi,rbp
    0x200bdb0: call   1ece700 <GameCore::Definition::Unit::GetBuildCharges() const@plt>
    0x200bdb5: test   eax,eax
    0x200bdb7: jg     200bf59
    0x200bdbd: mov    rdi,rbp
    0x200bdc0: call   1e45f30 <GameCore::Definition::Unit::IsMakeTradeRoute() const@plt>
    0x200bdc5: test   al,al
    0x200bdc7: jne    200bf59
    0x200bdcd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x200bdd2: mov    rbp,rax
    0x200bdd5: mov    rdi,r15
    0x200bdd8: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200bddd: mov    rdi,rbp
    0x200bde0: mov    esi,eax
    0x200bde2: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200bde7: mov    rdi,rax
    0x200bdea: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x200bdef: mov    rbp,rax
    0x200bdf2: mov    rdi,rbp
    0x200bdf5: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x200bdfa: mov    QWORD PTR [rsp+0x8],rax
    0x200bdff: mov    rdi,rbp
    0x200be02: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x200be07: mov    QWORD PTR [rsp+0x10],rax
    0x200be0c: lea    rdi,[rsp+0x8]
    0x200be11: lea    rsi,[rsp+0x10]
    0x200be16: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x200be1b: test   al,al
    0x200be1d: je     200bf59
    0x200be23: lea    rbp,[rsp+0x8]
    0x200be28: lea    r15,[rsp+0x10]
    0x200be2d: nop    DWORD PTR [rax]
    0x200be30: mov    rdi,rbp
    0x200be33: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x200be38: mov    rdi,rax
    0x200be3b: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x200be40: mov    esi,DWORD PTR [rbx+0x180]
    0x200be46: mov    rdi,rax
    0x200be49: call   1e18dc0 <GameCore::City::Gold::IsUnitFaithPurchaseEnabled(GameCore::UnitTypes) const@plt>
    0x200be4e: test   al,al
    0x200be50: jne    200bf5c
    0x200be56: mov    rdi,rbp
    0x200be59: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x200be5e: mov    rdi,rbp
    0x200be61: mov    rsi,r15
    0x200be64: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x200be69: test   al,al
    0x200be6b: jne    200be30
    0x200be6d: jmp    200bf59
    0x200be72: lea    rdi,[rbx+0x188]
    0x200be79: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200be81: lea    rsi,[rsp+0x8]
    0x200be86: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200be8b: test   al,al
    0x200be8d: je     200bf59
    0x200be93: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200be98: mov    esi,DWORD PTR [rbx+0x198]
    0x200be9e: mov    rdi,rax
    0x200bea1: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200bea6: mov    rdi,rax
    0x200bea9: call   1ef1f30 <GameCore::Definition::Building::GetPurchaseYieldHash() const@plt>
    0x200beae: mov    r14b,0x1
    0x200beb1: cmp    eax,0x7f0f8e76
    0x200beb6: je     200bf5c
    0x200bebc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x200bec1: mov    rbp,rax
    0x200bec4: mov    rdi,r15
    0x200bec7: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200becc: mov    rdi,rbp
    0x200becf: mov    esi,eax
    0x200bed1: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200bed6: mov    rdi,rax
    0x200bed9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x200bede: mov    rbp,rax
    0x200bee1: mov    rdi,rbp
    0x200bee4: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x200bee9: mov    QWORD PTR [rsp+0x8],rax
    0x200beee: mov    rdi,rbp
    0x200bef1: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x200bef6: mov    QWORD PTR [rsp+0x10],rax
    0x200befb: lea    rdi,[rsp+0x8]
    0x200bf00: lea    rsi,[rsp+0x10]
    0x200bf05: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x200bf0a: test   al,al
    0x200bf0c: je     200bf59
    0x200bf0e: lea    rbp,[rsp+0x8]
    0x200bf13: lea    r15,[rsp+0x10]
    0x200bf18: nop    DWORD PTR [rax+rax*1+0x0]
    0x200bf20: mov    rdi,rbp
    0x200bf23: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x200bf28: mov    rdi,rax
    0x200bf2b: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x200bf30: mov    esi,DWORD PTR [rbx+0x198]
    0x200bf36: mov    rdi,rax
    0x200bf39: call   1f5ba10 <GameCore::City::Gold::IsBuildingFaithPurchaseEnabled(GameCore::BuildingTypes) const@plt>
    0x200bf3e: test   al,al
    0x200bf40: jne    200bf5c
    0x200bf42: mov    rdi,rbp
    0x200bf45: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x200bf4a: mov    rdi,rbp
    0x200bf4d: mov    rsi,r15
    0x200bf50: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x200bf55: test   al,al
    0x200bf57: jne    200bf20
    0x200bf59: xor    r14d,r14d
    0x200bf5c: mov    eax,r14d
    0x200bf5f: add    rsp,0x18
    0x200bf63: pop    rbx
    0x200bf64: pop    r14
    0x200bf66: pop    r15
    0x200bf68: pop    rbp
    0x200bf69: ret
    */
    xp2::unimplemented(0x200bd50);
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

// XP2 pending 0x200c1a0
void UnitRequestContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200c1a0: push   r14
    0x200c1a2: push   rbx
    0x200c1a3: push   rax
    0x200c1a4: mov    rbx,rsi
    0x200c1a7: mov    r14,rdi
    0x200c1aa: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200c1af: lea    rsi,[rsp+0x4]
    0x200c1b4: mov    rdi,rbx
    0x200c1b7: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200c1bc: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200c1c1: mov    rdi,rbx
    0x200c1c4: mov    rsi,rax
    0x200c1c7: call   1f816b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x200c1cc: mov    DWORD PTR [rsp],eax
    0x200c1cf: lea    rdi,[r14+0x170]
    0x200c1d6: mov    rsi,rsp
    0x200c1d9: call   1eeb220 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::UnitTypes&&)@plt>
    0x200c1de: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200c1e3: mov    rdi,rbx
    0x200c1e6: mov    rsi,rax
    0x200c1e9: call   1ed4500 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x200c1ee: mov    DWORD PTR [rsp],eax
    0x200c1f1: lea    rdi,[r14+0x188]
    0x200c1f8: mov    rsi,rsp
    0x200c1fb: call   1f30400 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::BuildingTypes&&)@plt>
    0x200c200: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x200c205: mov    rdi,rbx
    0x200c208: mov    rsi,rax
    0x200c20b: call   1f84e50 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x200c210: mov    DWORD PTR [rsp],eax
    0x200c213: lea    rdi,[r14+0x1a0]
    0x200c21a: mov    rsi,rsp
    0x200c21d: call   1ee7b40 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::DistrictTypes&&)@plt>
    0x200c222: lea    rsi,[r14+0x1b8]
    0x200c229: mov    rdi,rbx
    0x200c22c: call   1f4c390 <Serialization::IStream& operator>><GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>(Serialization::IStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>&)@plt>
    0x200c231: lea    rsi,[r14+0x1d0]
    0x200c238: mov    rdi,rbx
    0x200c23b: call   1e01d50 <Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::UnitRequestContract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>&)@plt>
    0x200c240: lea    rsi,[r14+0x1e8]
    0x200c247: mov    rdi,rbx
    0x200c24a: call   1e90cc0 <Serialization::IStream& operator>><bool, GameCore::AI::Control::UnitRequestContract>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract>&)@plt>
    0x200c24f: add    rsp,0x8
    0x200c253: pop    rbx
    0x200c254: pop    r14
    0x200c256: ret
    */
    xp2::unimplemented(0x200c1a0);
}

// XP2 pending 0x200c260
void UnitRequestContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200c260: push   rbp
    0x200c261: push   r14
    0x200c263: push   rbx
    0x200c264: sub    rsp,0x10
    0x200c268: mov    rbx,rsi
    0x200c26b: mov    r14,rdi
    0x200c26e: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200c273: mov    DWORD PTR [rsp+0xc],0x1
    0x200c27b: lea    rsi,[rsp+0xc]
    0x200c280: mov    rdi,rbx
    0x200c283: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200c288: mov    ebp,DWORD PTR [r14+0x180]
    0x200c28f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200c294: mov    rdi,rbx
    0x200c297: mov    esi,ebp
    0x200c299: mov    rdx,rax
    0x200c29c: call   1f21600 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x200c2a1: mov    ebp,DWORD PTR [r14+0x198]
    0x200c2a8: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200c2ad: mov    rdi,rbx
    0x200c2b0: mov    esi,ebp
    0x200c2b2: mov    rdx,rax
    0x200c2b5: call   1e5d6a0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x200c2ba: mov    ebp,DWORD PTR [r14+0x1b0]
    0x200c2c1: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x200c2c6: mov    rdi,rbx
    0x200c2c9: mov    esi,ebp
    0x200c2cb: mov    rdx,rax
    0x200c2ce: call   1f009f0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x200c2d3: lea    rsi,[r14+0x1b8]
    0x200c2da: mov    rdi,rbx
    0x200c2dd: call   1f91910 <Serialization::OStream& operator<< <GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>(Serialization::OStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract> const&)@plt>
    0x200c2e2: lea    rsi,[r14+0x1d0]
    0x200c2e9: mov    rdi,rbx
    0x200c2ec: call   1e9e2e0 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::UnitRequestContract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract> const&)@plt>
    0x200c2f1: lea    rsi,[r14+0x1e8]
    0x200c2f8: mov    rdi,rbx
    0x200c2fb: call   1f5ff30 <Serialization::OStream& operator<< <bool, GameCore::AI::Control::UnitRequestContract>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract> const&)@plt>
    0x200c300: add    rsp,0x10
    0x200c304: pop    rbx
    0x200c305: pop    r14
    0x200c307: pop    rbp
    0x200c308: ret
    */
    xp2::unimplemented(0x200c260);
}

} // namespace GameCore::AI::Control
