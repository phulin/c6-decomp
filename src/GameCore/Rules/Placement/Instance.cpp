#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

#include <stdexcept>

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2bef010
void ExpelOptions::Clear() {
    mode = 0;
    filter = -1;
    reason = 0;
    failure = nullptr;
    check = nullptr;
    expeller.Reset();
    expelled.Reset();
}

// Linux XP2 RVA 0x2882f20
ExpelOptions::ExpelOptions() { Clear(); }

} // namespace GameCore::Rules::Placement

namespace GameCore::City {

// Linux XP2 RVA 0x2bf0ec0
Simulation::FoundCity::Id Instance::GetLastBarbarianInvasionTurn() const { return last_barbarian_invasion; }

// Linux XP2 RVA 0x2bf0ed0
void Instance::SetLastBarbarianInvasionTurn(Simulation::FoundCity::Id turn) { last_barbarian_invasion = turn; }

} // namespace GameCore::City

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2bef0e0
Instance* Instance::Get(const GameCore::Rules::Manager& rules) {
    return dynamic_cast<Instance*>(rules.GetRules(GameCore::Utilities::MakeHash("PLACEMENT")));
}

} // namespace GameCore::Rules::Placement

namespace Simulation::Components {

// Linux XP2 RVA 0x2bece60
MovementRules* MovementRules::Get(const GameCore::Rules::Manager& rules) {
    return dynamic_cast<MovementRules*>(rules.GetRules(GameCore::Utilities::MakeHash("MOVEMENT")));
}

using Initialization::StartingGrants;
using Initialization::Occupant;

// Linux XP2 RVA 0x2becef0
void MovementRules::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2becf00
void MovementRules::InitializePostLoad() {}

// Linux XP2 RVA 0x2bedff0
PlotCoord MovementRules::GetBestRetreatLocation(const GameCore::City::Placement& cities,
        const GameCore::Unit::Instance* unit, WorkerCityID excluded) {
    auto best = Initialization::invalid;
    const auto& grants = cities.grants;
    const auto* map = grants.game.map;
    if (!unit || !map) return best;
    const auto owner = unit->GetOwner();
    const auto domain = grants.players.at(owner).movement.units.at(unit->GetID()).GetDomain();
    const auto* districts = grants.game.players.at(owner).GetDistricts();
    if (!districts) return best;
    Id distance = INT32_MAX;
    for (const auto& [id, district] : districts->GetList()) {
        const auto* p = district->GetPlot(*map);
        if (!p) continue;
        const auto& tile = cities.plots.at(p->index);
        if (tile.owner != owner || p->location == unit->GetLocation() ||
            WorkerCityID{tile.owner, district->GetCityID()} == excluded ||
            (domain != 0 && !tile.city)) continue;
        if (grants.IsValidLocation(*unit, p->location, 0, nullptr, INT32_MAX) != 1) continue;
        const auto candidate = map->GetPlotDistance(unit->GetLocation(), p->location);
        if (candidate < distance) {
            best = p->location;
            distance = candidate;
        }
    }
    return best;
}

}

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2bef1a0
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bef3a0
Simulation::Components::Id Instance::GetDefaultMapLayer(const Simulation::Initialization::StartingGrants& grants, Simulation::Components::Hash type) {
    const auto* definition = grants.FindUnitDefinition(type);
    const Simulation::Components::Hash hash = definition ? definition->hash : type;
    if (hash == 0xe2be9ece) return 1;
    if (hash == 0x2373daa6) return 2;
    return definition && definition->religious_all ? 3 : 0;
}

// Linux XP2 RVA 0x2bef360
Simulation::Components::Id Instance::GetDefaultMapLayer(const Simulation::Initialization::StartingGrants& grants, const Unit* unit) {
    return unit ? GetDefaultMapLayer(grants, Simulation::Components::Hash(unit->GetType())) : 0;
}

// Linux XP2 RVA 0x2a4eb20
bool Instance::ChangeUnitLayer(Simulation::Initialization::Occupant key, Simulation::PlotCoord location, Simulation::Components::Id from, Simulation::Components::Id to) {
    auto& grants = lifetime.world.grants;
    const auto index = plots.map.GetPlotIndex(location);
    if (grants.occupants.RemoveUnit(key, location, from) == 0) --grants.layer_zero_counts[index];
    grants.occupants.AddUnit(key, location, to, plots.map);
    if (to == 0) ++grants.layer_zero_counts[index];
    // Keep the local movement views of the container layer current.
    if (auto* unit = lifetime.EditUnit(key)) {
        unit->layer = to;
        grants.players.at(key.owner).movement.units.at(key.id).layer = to;
    }
    return true;
}

// Linux XP2 RVA 0x2bef1b0
void Instance::InitializePostLoad() {
    if (last_read_version) return;
    auto& grants = lifetime.world.grants;
    const auto index = grants.occupants.GetLayerIDIndex(0);
    if (index < 0) return;
    for (Simulation::Components::Hash i = 0; i < plots.map.GetPlotCount(); ++i) {
        const auto location = plots.map.GetPlotXY(i);
        const auto entries = grants.occupants.GetUnitsByIndex(location, index);
        const std::vector<Simulation::Initialization::Occupant> snapshot(entries.begin(), entries.end());
        for (auto key : snapshot) {
            const auto* unit = lifetime.EditUnit(key);
            if (unit && GetDefaultMapLayer(grants, Simulation::Components::Hash(unit->GetType())) == 3)
                ChangeUnitLayer(key, location, 0, 3);
        }
    }
}

// Linux XP2 RVA 0x2bef410
void Instance::AwardPostMoveBonuses(Unit& unit, Simulation::PlotCoord destination) const {
    auto deferred = unit.GetReligion().GetNWDeferredCharges();
    if (deferred <= 0) return;
    for (Simulation::Components::Id direction = 0; direction < 6; ++direction) {
        const auto* p = plots.map.GetAdjacentPlot(destination, direction);
        if (!p || !plots.plots.at(p->index).IsNaturalWonder(plots.defs)) continue;
        unit.religion.ChangeSpreadCharges(deferred, reports);
        unit.religion.ChangeNWDeferredCharges(Simulation::Components::Id(0u - Simulation::Components::Hash(deferred)));
        deferred = unit.GetReligion().GetNWDeferredCharges();
    }
}

// Linux XP2 RVA 0x2bef4b0
void Instance::NotifyBarbarianApproach(Unit& unit, Simulation::PlotCoord destination) const {
    auto& world = lifetime.world;
    const auto& game = world.grants.game;
    if (!unit.IsBarbarian(game)) return;
    const Simulation::Components::Id turn = game.GetCurrentGameTurn();
    for (Simulation::Components::Id player : game.GetAlive()) {
        auto owner = world.players.find(player);
        if (owner == world.players.end()) continue;
        for (auto& [id, city] : owner->second.cities) {
            if (plots.map.GetPlotDistance(destination, city.GetLocation()) > 2) continue;
            const auto previous = city.GetLastBarbarianInvasionTurn();
            if (previous != -1 && turn < Simulation::Components::Id(Simulation::Components::Hash(previous) + 10u)) continue;
            city.SetLastBarbarianInvasionTurn(turn);
            if (notify) notify(0x2a43004b, city, destination);
        }
    }
}

// Linux XP2 RVA 0x2bef6d0
void Instance::EmbarkedStateChange(Simulation::Movement::Player& player, Simulation::Movement::Id id,
        bool, bool, Simulation::Movement::Reporter& reports) {
    const auto& unit = player.units.at(id);
    const auto remaining = unit.GetMovesRemaining();
    const auto excess = Simulation::Components::Id(Simulation::Components::Hash(remaining) - (Simulation::Components::Hash(unit.GetMaxMoves()) << 8));
    if (excess > 0) player.ChangeUnitMovesRemaining(id, -excess, reports);
}

void Instance::Bind() {
    auto& world = lifetime.world;
    if (&plots.map != world.grants.game.map) throw std::invalid_argument("placement map mismatch");
    world.grants.placement.rule_60 = [this](Unit& unit, Simulation::PlotCoord p) { AwardPostMoveBonuses(unit, p); };
    world.grants.placement.rule_68 = [this](Unit& unit, Simulation::PlotCoord p) { NotifyBarbarianApproach(unit, p); };
    world.expel = [this](Simulation::PlotCoord p, Options& options) { ExpelFromPlot(p, &options); };
}

// Linux XP2 RVA 0x2bf08e0
Simulation::Components::Id Instance::ExpelFailed(Unit* unit, Simulation::PlotCoord p, Options* options) const {
    auto& world = lifetime.world;
    if (unit && world.grants.players.at(unit->owner).movement.units.at(unit->id).GetDomain() == 1 &&
        world.notify) world.notify(0xf9daff70, *unit, p);
    return options ? options->mode : 1;
}

// Linux XP2 RVA 0x2befcd0
Instance::Options::Failure Instance::GetExpelFailedFunction(Simulation::Components::Id) const {
    return [this](auto* unit, auto p, auto* options) { return ExpelFailed(unit, p, options); };
}

// Linux XP2 RVA 0x2befcf0
void Instance::GetExpelFailedFunction(Options* options) const {
    if (options) options->failure = GetExpelFailedFunction(options->reason);
}

// Linux XP2 RVA 0x2befd40
void Instance::InitializeToDefault(Options* options, Simulation::Components::Id reason) const {
    if (!options) return;
    options->Clear();
    options->reason = reason;
    GetExpelFailedFunction(options);
}

bool Instance::Reject(const Options& options, Simulation::Components::Id owner) const {
    const auto expeller = options.expeller.GetPlayer();
    if (owner == expeller) return false;
    const auto expelled = options.expelled.GetPlayer();
    if (expelled != -1 && expelled != owner) return true;
    return !teams_friendly(owner, expeller);
}

// Linux XP2 RVA 0x2bf0a90
bool Instance::CheckPlayer(Options* options, const GameCore::Map::IInstance::Plot* p, const Unit* unit,
                                 const Type* type) const {
    if (!type) return true;
    const auto& world = lifetime.world;
    if (type->spy || type->IsMakeTradeRoute() ||
        world.grants.players.at(unit->owner).movement.units.at(unit->id).IsEnterForeignLands()) return false;
    const Simulation::Components::Id owner = world.plots.at(p->index).owner;
    return owner != -1 && owner == options->expeller.GetPlayer() && Reject(*options, unit->GetOwner());
}

// Linux XP2 RVA 0x2bf0c20
bool Instance::CheckCity(Options* options, const GameCore::Map::IInstance::Plot* p, const Unit* unit,
                               const Type* type) const {
    if (!type) return true;
    const auto& world = lifetime.world;
    if (type->spy || type->IsMakeTradeRoute() ||
        world.grants.players.at(unit->owner).movement.units.at(unit->id).IsEnterForeignLands()) return false;
    const auto city = options->expeller;
    if (city.GetPlayer() == -1) return false;
    const auto& purchased = world.plots.at(p->index).purchased;
    return purchased && GameCore::Player::ComponentID{static_cast<std::int16_t>(purchased->owner), 2, purchased->id}
        == city && Reject(*options, unit->GetOwner());
}

// Linux XP2 RVA 0x2befd80
Instance::Options::Check Instance::GetExpelPlayerTerritoryCheckFunction(Simulation::Components::Id reason) const {
    if (!reason || reason == 6) return {};
    return [this](auto* opt, auto* p, auto* unit, auto* type) { return CheckPlayer(opt, p, unit, type); };
}

// Linux XP2 RVA 0x2befdc0
void Instance::GetExpelPlayerTerritoryCheckFunction(Options* options) const {
    if (options) options->check = GetExpelPlayerTerritoryCheckFunction(options->reason);
}

// Linux XP2 RVA 0x2befe10
Instance::Options::Check Instance::GetExpelCityTerritoryCheckFunction(Simulation::Components::Id reason) const {
    if (!reason || reason == 6) return {};
    return [this](auto* opt, auto* p, auto* unit, auto* type) { return CheckCity(opt, p, unit, type); };
}

// Linux XP2 RVA 0x2befe50
void Instance::GetExpelCityTerritoryCheckFunction(Options* options) const {
    if (options) options->check = GetExpelCityTerritoryCheckFunction(options->reason);
}

// Linux XP2 RVA 0x2bf0e30
bool Instance::ExpelFilter::operator()(const GameCore::Map::IInstance::Plot* plot, const Unit* unit,
                                             const Type* type) const {
    return options->check(options, plot, unit, type);
}

} // namespace GameCore::Rules::Placement

namespace Simulation::Components {

namespace {
// Adapt the formation's movement references to the corresponding roster entries.
Id validate(const StartingGrants& grants, const GameCore::Unit::Instance& unit, Hash flags, PlotCoord* destination,
            const Initialization::LocationFilter& filter) {
    const auto& player = grants.players.at(unit.owner);
    const auto* formation = player.movement.GetFormation(unit.id);
    if (!formation) return 0;
    return formation->IsValidLocation(player.movement.units, unit.GetLocation(), flags, destination,
        INT32_MAX, {}, [&](const Simulation::Movement::Unit& member, PlotCoord p, Hash mask, PlotCoord* out,
                           Id range, const Simulation::Movement::PlacementFilter&) {
            for (auto id : formation->members) {
                auto it = player.movement.units.find(id);
                if (it != player.movement.units.end() && &it->second == &member)
                    return grants.IsValidLocation(player.units.at(id), p, mask, out, range, filter);
            }
            throw std::logic_error("formation member outside live roster");
        });
}
} // namespace

}

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2befea0
void Instance::ExpelFromPlot(Simulation::PlotCoord p, Options* options) const {
    if (!p.IsValid() || !plots.map.GetPlot(p)) return;
    const auto layer = options ? options->filter : -1;
    Simulation::Initialization::LocationFilter filter;
    if (options && options->check) filter = ExpelFilter{options};
    auto& grants = lifetime.world.grants;
    const auto& container = grants.occupants;
    const auto failed = [&](Unit& unit) {
        if (!options) return;
        const Simulation::Components::Id action = options->failure ? options->failure(&unit, p, options) : options->mode;
        if (action == 1) lifetime.Kill(&unit, true, -1);
    };
    const auto relocate = [&](Unit& unit, Simulation::PlotCoord destination) {
        auto& manager = operations(unit);
        Simulation::SkipTurn::MoveExecution(manager).SetFormation(destination, 1, 0);
        manager.Clear();
        manager.SetActivityType(Simulation::SkipTurn::awake);
    };
    const auto expel = [&](Unit& unit) {
        auto destination = Simulation::Initialization::invalid;
        const auto status = Simulation::Components::validate(grants, unit, 0x10, &destination, filter);
        if (status == 2) relocate(unit, destination);
        else if (!status) failed(unit);
    };
    const auto air = [&](const Unit& unit) {
        return grants.players.at(unit.owner).movement.units.at(unit.id).GetDomain() == 1;
    };
    const auto parent = [&](const Unit& unit) {
        return lifetime.pairings.GetParent(Simulation::UnitLifetime::GetComponentID(unit));
    };

    for (Simulation::Components::Id i = 0; i < container.GetLayerCount(); ++i) {
        if (layer != -1 && container.GetLayerIndexID(i) != layer) continue;
        const auto entries = container.GetUnitsByIndex(p, i);
        const std::vector<Simulation::Initialization::Occupant> snapshot(entries.begin(), entries.end());
        std::vector<Simulation::Initialization::Occupant> deferred;
        for (auto key : snapshot) {
            auto* unit = lifetime.EditUnit(key);
            if (!unit || unit->GetLocation() != p) continue;
            if (parent(*unit).IsValid() || air(*unit)) deferred.push_back(key);
            else expel(*unit);
        }
        for (auto key : deferred) {
            auto* unit = lifetime.EditUnit(key);
            if (!unit || unit->GetLocation() != p) continue;
            if (!air(*unit)) {
                expel(*unit);
                continue;
            }
            if (Simulation::Components::validate(grants, *unit, 0, nullptr, filter)) continue;
            const auto base = parent(*unit);
            auto* host = base.type == 1 ? lifetime.EditUnit({base.owner, base.id}) : nullptr;
            if (host && host->GetLocation().IsValid()) relocate(*unit, host->GetLocation());
            else if (!try_rebase(*unit, unit->GetPlot(plots.map), true)) failed(*unit);
        }
    }
}

// Linux XP2 RVA 0x2bf0620
void Instance::ExpelFromCity(Options* options) const {
    if (!options || !options->expeller.IsValid()) return;
    if (!options->check) GetExpelCityTerritoryCheckFunction(options);
    auto& world = lifetime.world;
    const Simulation::WorkerCityID city{options->expeller.owner, options->expeller.id};
    const auto owner = world.players.find(city.owner);
    if (owner == world.players.end() || !owner->second.cities.contains(city.id)) return;
    std::vector<Simulation::Components::Id> purchased;
    if (world.transfers) world.transfers->GetPurchasedPlots(city, purchased);
    else {
        for (auto i = world.plots.size(); i > 0; --i)
            if (world.plots[i-1].purchased == city) purchased.push_back(Simulation::Components::Id(i-1));
    }
    for (auto index : purchased) ExpelFromPlot(plots.map.GetPlotXY(index), options);
}

// Linux XP2 RVA 0x2bf0750
void Instance::ExpelFromCity(Simulation::WorkerCityID city, Simulation::Components::Id reason) const {
    Options options;
    InitializeToDefault(&options, reason);
    GetExpelCityTerritoryCheckFunction(&options);
    options.expeller.Set(city.owner, city.id, 2);
    options.mode = 1;
    ExpelFromCity(&options);
}

// XP2 pending 0x2bef0f0
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bef0f0: mov    al,0x1
    0x2bef0f2: cmp    esi,0xf3e6941e
    0x2bef0f8: je     2bef0fe
    0x2bef0fa: test   esi,esi
    0x2bef0fc: jne    2bef0ff
    0x2bef0fe: ret
    0x2bef0ff: xor    eax,eax
    0x2bef101: ret
    */
    ::xp2::unimplemented(0x2bef0f0);
}

// XP2 pending 0x2bef110
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bef110: cmp    esi,0xf3e6941e
    0x2bef116: sete   al
    0x2bef119: ret
    */
    ::xp2::unimplemented(0x2bef110);
}

// XP2 pending 0x2bef120
void Instance::Construct() {
    /* XP2 assembly
    0x2bef120: push   rbx
    0x2bef121: mov    rbx,rdi
    0x2bef124: call   1f51080 <GameCore::Rules::Placement::Shared::Instance::Instance()@plt>
    0x2bef129: mov    rdi,rbx
    0x2bef12c: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bef131: mov    rax,QWORD PTR [rip+0xf2b858]        # 3b1a990 <vtable for GameCore::Rules::Placement::Instance+0x36f50>
    0x2bef138: add    rax,0x10
    0x2bef13c: mov    QWORD PTR [rbx],rax
    0x2bef13f: mov    DWORD PTR [rbx+0x8],0x0
    0x2bef146: pop    rbx
    0x2bef147: ret
    */
    ::xp2::unimplemented(0x2bef120);
}

// XP2 pending 0x2bef330
void Instance::Uninitialize(::xp2::NativeCall) {
    /* XP2 assembly
    0x2bef330: mov    rdi,QWORD PTR [rip+0x1017479]        # 3c067b0 <GameCore::Rules::Placement::ms_pkInstance>
    0x2bef337: test   rdi,rdi
    0x2bef33a: je     2bef347
    0x2bef33c: push   rax
    0x2bef33d: mov    rax,QWORD PTR [rdi]
    0x2bef340: call   QWORD PTR [rax+0x8]
    0x2bef343: add    rsp,0x8
    0x2bef347: mov    QWORD PTR [rip+0x101745e],0x0        # 3c067b0 <GameCore::Rules::Placement::ms_pkInstance>
    0x2bef352: ret
    */
    ::xp2::unimplemented(0x2bef330);
}

// XP2 pending 0x2bf10a0
void Instance::Destruct() {
    /* XP2 assembly
    0x2bf10a0: push   rbx
    0x2bf10a1: mov    rbx,rdi
    0x2bf10a4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bf10a9: mov    rdi,rbx
    0x2bf10ac: pop    rbx
    0x2bf10ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2bf10a0);
}

} // namespace GameCore::Rules::Placement
