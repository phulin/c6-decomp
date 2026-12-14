#include "c6/placement_rules.hpp"
#include "c6/city_transfer.hpp"
#include "c6/diplomacy.hpp"

#include <stdexcept>

namespace c6::found_city {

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

// Linux XP2 RVA 0x2bf0ec0
Id Record::GetLastBarbarianInvasionTurn() const { return last_barbarian_invasion; }

// Linux XP2 RVA 0x2bf0ed0
void Record::SetLastBarbarianInvasionTurn(Id turn) { last_barbarian_invasion = turn; }

} // namespace c6::found_city

namespace c6::components {

// Linux XP2 RVA 0x2bef0e0
PlacementRules* PlacementRules::Get(const RuleManager& rules) {
    return dynamic_cast<PlacementRules*>(rules.GetRules(initialization::MakeHash("PLACEMENT")));
}

// Linux XP2 RVA 0x2bece60
MovementRules* MovementRules::Get(const components::RuleManager& rules) {
    return dynamic_cast<MovementRules*>(rules.GetRules(initialization::MakeHash("MOVEMENT")));
}

using initialization::StartingGrants;
using initialization::Occupant;
using initialization::StartingUnit;

// Linux XP2 RVA 0x2becef0
void MovementRules::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2becf00
void MovementRules::InitializePostLoad() {}

// Linux XP2 RVA 0x2bedff0
PlotCoord MovementRules::GetBestRetreatLocation(const found_city::World& cities,
        const StartingUnit* unit, WorkerCityID excluded) {
    auto best = initialization::invalid;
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

// Linux XP2 RVA 0x2bef1a0
void PlacementRules::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bef3a0
Id PlacementRules::GetDefaultMapLayer(const StartingGrants& grants, Hash type) {
    const auto* definition = grants.FindUnitDefinition(type);
    const Hash hash = definition ? definition->hash : type;
    if (hash == 0xe2be9ece) return 1;
    if (hash == 0x2373daa6) return 2;
    return definition && definition->religious_all ? 3 : 0;
}

// Linux XP2 RVA 0x2bef360
Id PlacementRules::GetDefaultMapLayer(const StartingGrants& grants, const Unit* unit) {
    return unit ? GetDefaultMapLayer(grants, Hash(unit->GetType())) : 0;
}

// Linux XP2 RVA 0x2a4eb20
bool PlacementRules::ChangeUnitLayer(Occupant key, PlotCoord location, Id from, Id to) {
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
void PlacementRules::InitializePostLoad() {
    if (last_read_version) return;
    auto& grants = lifetime.world.grants;
    const auto index = grants.occupants.GetLayerIDIndex(0);
    if (index < 0) return;
    for (Hash i = 0; i < plots.map.GetPlotCount(); ++i) {
        const auto location = plots.map.GetPlotXY(i);
        const auto entries = grants.occupants.GetUnitsByIndex(location, index);
        const std::vector<Occupant> snapshot(entries.begin(), entries.end());
        for (auto key : snapshot) {
            const auto* unit = lifetime.EditUnit(key);
            if (unit && GetDefaultMapLayer(grants, Hash(unit->GetType())) == 3)
                ChangeUnitLayer(key, location, 0, 3);
        }
    }
}

// Linux XP2 RVA 0x2bef410
void PlacementRules::AwardPostMoveBonuses(Unit& unit, PlotCoord destination) const {
    auto deferred = unit.GetReligion().GetNWDeferredCharges();
    if (deferred <= 0) return;
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* p = plots.map.GetAdjacentPlot(destination, direction);
        if (!p || !plots.plots.at(p->index).IsNaturalWonder(plots.defs)) continue;
        unit.religion.ChangeSpreadCharges(deferred, reports);
        unit.religion.ChangeNWDeferredCharges(Id(0u - Hash(deferred)));
        deferred = unit.GetReligion().GetNWDeferredCharges();
    }
}

// Linux XP2 RVA 0x2bef4b0
void PlacementRules::NotifyBarbarianApproach(Unit& unit, PlotCoord destination) const {
    auto& world = lifetime.world;
    const auto& game = world.grants.game;
    if (!unit.IsBarbarian(game)) return;
    const Id turn = game.GetCurrentGameTurn();
    for (Id player : game.GetAlive()) {
        auto owner = world.players.find(player);
        if (owner == world.players.end()) continue;
        for (auto& [id, city] : owner->second.cities) {
            if (plots.map.GetPlotDistance(destination, city.GetLocation()) > 2) continue;
            const auto previous = city.GetLastBarbarianInvasionTurn();
            if (previous != -1 && turn < Id(Hash(previous) + 10u)) continue;
            city.SetLastBarbarianInvasionTurn(turn);
            if (notify) notify(0x2a43004b, city, destination);
        }
    }
}

// Linux XP2 RVA 0x2bef6d0
void PlacementRules::EmbarkedStateChange(movement::Player& player, movement::Id id,
        bool, bool, movement::Reporter& reports) {
    const auto& unit = player.units.at(id);
    const auto remaining = unit.GetMovesRemaining();
    const auto excess = Id(Hash(remaining) - (Hash(unit.GetMaxMoves()) << 8));
    if (excess > 0) player.ChangeUnitMovesRemaining(id, -excess, reports);
}

void PlacementRules::Bind() {
    auto& world = lifetime.world;
    if (&plots.map != world.grants.game.map) throw std::invalid_argument("placement map mismatch");
    world.grants.placement.rule_60 = [this](Unit& unit, PlotCoord p) { AwardPostMoveBonuses(unit, p); };
    world.grants.placement.rule_68 = [this](Unit& unit, PlotCoord p) { NotifyBarbarianApproach(unit, p); };
    world.expel = [this](PlotCoord p, Options& options) { ExpelFromPlot(p, &options); };
}

// Linux XP2 RVA 0x2bf08e0
Id PlacementRules::ExpelFailed(Unit* unit, PlotCoord p, Options* options) const {
    auto& world = lifetime.world;
    if (unit && world.grants.players.at(unit->owner).movement.units.at(unit->id).GetDomain() == 1 &&
        world.notify) world.notify(0xf9daff70, *unit, p);
    return options ? options->mode : 1;
}

// Linux XP2 RVA 0x2befcd0
PlacementRules::Options::Failure PlacementRules::GetExpelFailedFunction(Id) const {
    return [this](auto* unit, auto p, auto* options) { return ExpelFailed(unit, p, options); };
}

// Linux XP2 RVA 0x2befcf0
void PlacementRules::GetExpelFailedFunction(Options* options) const {
    if (options) options->failure = GetExpelFailedFunction(options->reason);
}

// Linux XP2 RVA 0x2befd40
void PlacementRules::InitializeToDefault(Options* options, Id reason) const {
    if (!options) return;
    options->Clear();
    options->reason = reason;
    GetExpelFailedFunction(options);
}

bool PlacementRules::Reject(const Options& options, Id owner) const {
    const auto expeller = options.expeller.GetPlayer();
    if (owner == expeller) return false;
    const auto expelled = options.expelled.GetPlayer();
    if (expelled != -1 && expelled != owner) return true;
    return !teams_friendly(owner, expeller);
}

// Linux XP2 RVA 0x2bf0a90
bool PlacementRules::CheckPlayer(Options* options, const c6::Map::Plot* p, const Unit* unit,
                                 const Type* type) const {
    if (!type) return true;
    const auto& world = lifetime.world;
    if (type->spy || type->IsMakeTradeRoute() ||
        world.grants.players.at(unit->owner).movement.units.at(unit->id).IsEnterForeignLands()) return false;
    const Id owner = world.plots.at(p->index).owner;
    return owner != -1 && owner == options->expeller.GetPlayer() && Reject(*options, unit->GetOwner());
}

// Linux XP2 RVA 0x2bf0c20
bool PlacementRules::CheckCity(Options* options, const c6::Map::Plot* p, const Unit* unit,
                               const Type* type) const {
    if (!type) return true;
    const auto& world = lifetime.world;
    if (type->spy || type->IsMakeTradeRoute() ||
        world.grants.players.at(unit->owner).movement.units.at(unit->id).IsEnterForeignLands()) return false;
    const auto city = options->expeller;
    if (city.GetPlayer() == -1) return false;
    const auto& purchased = world.plots.at(p->index).purchased;
    return purchased && NotificationTarget{static_cast<std::int16_t>(purchased->owner), 2, purchased->id}
        == city && Reject(*options, unit->GetOwner());
}

// Linux XP2 RVA 0x2befd80
PlacementRules::Options::Check PlacementRules::GetExpelPlayerTerritoryCheckFunction(Id reason) const {
    if (!reason || reason == 6) return {};
    return [this](auto* opt, auto* p, auto* unit, auto* type) { return CheckPlayer(opt, p, unit, type); };
}

// Linux XP2 RVA 0x2befdc0
void PlacementRules::GetExpelPlayerTerritoryCheckFunction(Options* options) const {
    if (options) options->check = GetExpelPlayerTerritoryCheckFunction(options->reason);
}

// Linux XP2 RVA 0x2befe10
PlacementRules::Options::Check PlacementRules::GetExpelCityTerritoryCheckFunction(Id reason) const {
    if (!reason || reason == 6) return {};
    return [this](auto* opt, auto* p, auto* unit, auto* type) { return CheckCity(opt, p, unit, type); };
}

// Linux XP2 RVA 0x2befe50
void PlacementRules::GetExpelCityTerritoryCheckFunction(Options* options) const {
    if (options) options->check = GetExpelCityTerritoryCheckFunction(options->reason);
}

// Linux XP2 RVA 0x2bf0e30
bool PlacementRules::ExpelFilter::operator()(const c6::Map::Plot* plot, const Unit* unit,
                                             const Type* type) const {
    return options->check(options, plot, unit, type);
}

namespace {
// Adapt the formation's movement references to the corresponding roster entries.
Id validate(const StartingGrants& grants, const StartingUnit& unit, Hash flags, PlotCoord* destination,
            const initialization::LocationFilter& filter) {
    const auto& player = grants.players.at(unit.owner);
    const auto* formation = player.movement.GetFormation(unit.id);
    if (!formation) return 0;
    return formation->IsValidLocation(player.movement.units, unit.GetLocation(), flags, destination,
        INT32_MAX, {}, [&](const movement::Unit& member, PlotCoord p, Hash mask, PlotCoord* out,
                           Id range, const movement::PlacementFilter&) {
            for (auto id : formation->members) {
                auto it = player.movement.units.find(id);
                if (it != player.movement.units.end() && &it->second == &member)
                    return grants.IsValidLocation(player.units.at(id), p, mask, out, range, filter);
            }
            throw std::logic_error("formation member outside live roster");
        });
}
} // namespace

// Linux XP2 RVA 0x2befea0
void PlacementRules::ExpelFromPlot(PlotCoord p, Options* options) const {
    if (!p.IsValid() || !plots.map.GetPlot(p)) return;
    const auto layer = options ? options->filter : -1;
    initialization::LocationFilter filter;
    if (options && options->check) filter = ExpelFilter{options};
    auto& grants = lifetime.world.grants;
    const auto& container = grants.occupants;
    const auto failed = [&](Unit& unit) {
        if (!options) return;
        const Id action = options->failure ? options->failure(&unit, p, options) : options->mode;
        if (action == 1) lifetime.Kill(&unit, true, -1);
    };
    const auto relocate = [&](Unit& unit, PlotCoord destination) {
        auto& manager = operations(unit);
        skip_turn::MoveExecution(manager).SetFormation(destination, 1, 0);
        manager.Clear();
        manager.SetActivityType(skip_turn::awake);
    };
    const auto expel = [&](Unit& unit) {
        auto destination = initialization::invalid;
        const auto status = validate(grants, unit, 0x10, &destination, filter);
        if (status == 2) relocate(unit, destination);
        else if (!status) failed(unit);
    };
    const auto air = [&](const Unit& unit) {
        return grants.players.at(unit.owner).movement.units.at(unit.id).GetDomain() == 1;
    };
    const auto parent = [&](const Unit& unit) {
        return lifetime.pairings.GetParent(unit_lifetime::GetComponentID(unit));
    };

    for (Id i = 0; i < container.GetLayerCount(); ++i) {
        if (layer != -1 && container.GetLayerIndexID(i) != layer) continue;
        const auto entries = container.GetUnitsByIndex(p, i);
        const std::vector<Occupant> snapshot(entries.begin(), entries.end());
        std::vector<Occupant> deferred;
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
            if (validate(grants, *unit, 0, nullptr, filter)) continue;
            const auto base = parent(*unit);
            auto* host = base.type == 1 ? lifetime.EditUnit({base.owner, base.id}) : nullptr;
            if (host && host->GetLocation().IsValid()) relocate(*unit, host->GetLocation());
            else if (!try_rebase(*unit, unit->GetPlot(plots.map), true)) failed(*unit);
        }
    }
}

// Linux XP2 RVA 0x2bf0620
void PlacementRules::ExpelFromCity(Options* options) const {
    if (!options || !options->expeller.IsValid()) return;
    if (!options->check) GetExpelCityTerritoryCheckFunction(options);
    auto& world = lifetime.world;
    const WorkerCityID city{options->expeller.owner, options->expeller.id};
    const auto owner = world.players.find(city.owner);
    if (owner == world.players.end() || !owner->second.cities.contains(city.id)) return;
    std::vector<Id> purchased;
    if (world.transfers) world.transfers->GetPurchasedPlots(city, purchased);
    else {
        for (auto i = world.plots.size(); i > 0; --i)
            if (world.plots[i-1].purchased == city) purchased.push_back(Id(i-1));
    }
    for (auto index : purchased) ExpelFromPlot(plots.map.GetPlotXY(index), options);
}

// Linux XP2 RVA 0x2bf0750
void PlacementRules::ExpelFromCity(WorkerCityID city, Id reason) const {
    Options options;
    InitializeToDefault(&options, reason);
    GetExpelCityTerritoryCheckFunction(&options);
    options.expeller.Set(city.owner, city.id, 2);
    options.mode = 1;
    ExpelFromCity(&options);
}

} // namespace c6::components

#if 0 // XP2 scaffold
// GameCore::Rules::Placement::Instance
// XP2 pending 0x2bf10a0
c6::components::PlacementRules::~PlacementRules() {
    /* XP2 assembly
    0x2bf10a0: push   rbx
    0x2bf10a1: mov    rbx,rdi
    0x2bf10a4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bf10a9: mov    rdi,rbx
    0x2bf10ac: pop    rbx
    0x2bf10ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2bf10a0";
}
// XP2 pending 0x2bef120
c6::components::PlacementRules::PlacementRules() {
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
    throw "TODO: reconstruct 0x2bef120";
}
// XP2 pending 0x2bef0f0
bool c6::components::PlacementRules::IsKindOf(uint uiType) const {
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
    throw "TODO: reconstruct 0x2bef0f0";
}
// XP2 pending 0x2bef110
bool c6::components::PlacementRules::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2bef110: cmp    esi,0xf3e6941e
    0x2bef116: sete   al
    0x2bef119: ret
    */
    throw "TODO: reconstruct 0x2bef110";
}
// XP2 pending 0x2bef330
void c6::components::PlacementRules::Uninitialize() {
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
    throw "TODO: reconstruct 0x2bef330";
}
#endif // XP2 scaffold
