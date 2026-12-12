#include "c6/city_transfer.hpp"
#include "c6/eras.hpp"
#include "c6/city_commands.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::city_transfer {

Record* World::Find(WorkerCityID key) const {
    const auto p = cities.players.find(key.owner);
    if (p == cities.players.end()) return nullptr;
    auto it = p->second.cities.find(key.id);
    return it == p->second.cities.end() ? nullptr : &it->second;
}

State& World::state(const Record& city) {
    auto [it, added] = states.at(city.key.owner).try_emplace(city.key.id);
    if (added) it->second.activation = {city.key.owner, city.identity.transfer_player};
    return it->second;
}

ActivationCity* World::FindCity(Int owner, Hash id) {
    auto* city = Find({owner, id});
    return city ? &state(*city).activation : nullptr;
}

void World::Signal(Step step, Record& city, Int value) const {
    if (effects.signal) effects.signal(step, city, value);
}

void World::RefreshViews() {
    auto& game = cities.grants.game;
    if (cities.identities && cities.identities != &pressure) pressure = *cities.identities;
    if (!std::ranges::equal(loyalty, game.lists.alive, {}, &identity::Player::id)) {
        if (eras) {
            for (const auto& p : loyalty) {
                auto& binding = eras->players.at(p.id).loyalty;
                if (binding == &p) binding = nullptr;
            }
        }
        std::vector<identity::Player> next;
        for (Int id : game.lists.alive) {
            const auto* existing = pressure.find(id);
            auto& p = next.emplace_back(existing ? *existing : identity::Player{id});
            p.major = game.processor.players.at(id).major;
            const auto level = game.config.slots.at(id).level;
            p.free_cities = level == initialization::free_cities;
            p.minor = level == religion::minor_level;
        }
        loyalty = std::move(next);
    }
    pressure.map = game.map;
    pressure.alive = loyalty;
    cities.identities = &pressure;
    if (eras) eras->pressure = &pressure;
    identities.clear();
    alive.clear();
    ever_alive.clear();
    for (auto& p : loyalty) {
        p.capital = nullptr;
        if (eras) eras->players.at(p.id).loyalty = &p;
        for (Int id : game.players.at(p.id).city_order) {
            auto& city = cities.players.at(p.id).cities.at(id);
            if (city.identity.capital) p.capital = &city.identity;
            identities.push_back(&city.identity);
            alive.push_back(&city.faith);
            if (eras) eras->players.at(p.id).cities.try_emplace(id, city.identity, city.growth);
        }
    }
    for (Int player : game.lists.ever_alive) {
        for (Int id : game.players.at(player).city_order) {
            ever_alive.push_back(&cities.players.at(player).cities.at(id).faith);
        }
    }
    pressure.cities = identities;
    cities.religions.alive_cities = alive;
    cities.religions.ever_alive_cities = ever_alive;
}

// Linux XP2 RVA 0x1fe5950
Int GetTurnCityFounded(const Record& city) {
    return city.founded;
}

// Linux XP2 RVA 0x206e2e0
Int GetOwnerBeforeOccupation(const Record& city) {
    return city.identity.owner_before_occupation;
}

// Linux XP2 RVA 0x281a2d0
void SetOwnerBeforeOccupation(Record& city, Int player) {
    city.identity.owner_before_occupation = player;
}

// Linux XP2 RVA 0x2424f70
Hash GetLastTransferType(const Record& city) {
    return city.transfer;
}

// Linux XP2 RVA 0x289bd60
void SetLastTransferType(Record& city, Hash type) {
    city.transfer = type;
}

// Linux XP2 RVA 0x289be70
bool Diplomacy::IsNoOccupationPenalties() const {
    return no_penalties;
}

// Linux XP2 RVA 0x2894a10
bool World::IsOccupied(const Record& city, bool raw) const {
    if (!raw && diplomacy.at(city.key.owner).IsNoOccupationPenalties()) return false;
    return city.identity.occupied;
}

// Linux XP2 RVA 0x2894a50
void World::SetOccupied(Record& city, bool occupied) {
    const bool before = IsOccupied(city, true);
    city.identity.occupied = occupied;
    if (before != occupied && effects.report) effects.report(0xde2d2813, city, -1);
}

// Linux XP2 RVA 0x2aa7410
bool Diplomacy::IsOccupyingOriginalCity(Int other) const {
    return static_cast<Hash>(other) < occupying.size() && occupying[other];
}

// Linux XP2 RVA 0x2aac240
void World::CheckIfOccupyingCities(Int player, Int other) {
    if (other == -1) return;
    const auto& game = cities.grants.game;
    const auto level = game.config.slots.at(other).level;
    if (level == initialization::free_cities || level == initialization::barbarian) return;
    diplomacy.at(player).occupying.at(other) =
        std::ranges::any_of(game.players.at(player).city_order, [&](Int id) {
            const auto& city = cities.players.at(player).cities.at(id);
            return IsOccupied(city, true) && GetOwnerBeforeOccupation(city) == other;
        });
}

// Partial. Transfers the palace. Great Work slots are outside CityBuildings.
// Linux XP2 RVA 0x28bbdf0
void World::FindandMovetoNewCapital(Int player) {
    Record* best = nullptr;
    Int population = 0;
    for (Int id : cities.grants.game.players.at(player).city_order) {
        auto& city = cities.players.at(player).cities.at(id);
        if (city.city.population > population && !IsOccupied(city, false)) {
            best = &city;
            population = city.city.population;
        }
    }
    if (best) {
        cities.SetAsCapital(*best, true);
        if (best->identity.capital) cities.AddPalace(*best);
    }
}

// Linux XP2 RVA 0x2713290
Int State::GetMartialLawTarget() const {
    return martial_law_target;
}

// Linux XP2 RVA 0x2878da0
bool State::IsMartialLaw() const {
    return GetMartialLawTarget() != -1;
}

// Linux XP2 RVA 0x28734e0
void State::BeginMartialLaw(const initialization::Initializer& game, Int previous) {
    if (previous != -1 && previous != activation.owner && game.processor.players.at(previous).major)
        martial_law_target = previous;
}

// Linux XP2 RVA 0x2873540
void State::EndMartialLaw() {
    martial_law_target = -1;
}

// Linux XP2 RVA 0x28730f0
void World::DoCityTransferred(Record& city, const std::vector<identity::Presence>& previous,
                              Int from, Hash type, Int previous_loyalty_q8) {
    auto& local = city.identity;
    auto& status = state(city);
    auto& game = cities.grants.game;
    local.transfer_player = status.activation.transfer_player = -1;
    local.ResetAccumulatedIdentity();
    const bool free = game.config.slots.at(city.key.owner).level == initialization::free_cities;
    const bool restore = type == rejected && !free;
    Int loyalty_whole = rules.start;
    if (type == cultural || (type == rejected && free)) {
        local.accumulated = previous;
        if (type == cultural) loyalty_whole = rules.by_culture;
    } else if (type == liberation) {
        loyalty_whole = rules.liberated;
    } else if (type == combat) {
        if (local.owner == local.original_owner) loyalty_whole = rules.original;
        else if (local.owner == GetOwnerBeforeOccupation(city)) loyalty_whole = rules.before_occupation;
        else loyalty_whole = rules.conquered;
    }
    local.loyalty_q8 = restore ? previous_loyalty_q8
                               : static_cast<Int>(static_cast<Hash>(loyalty_whole) << 8);
    if (type == combat && from != -1 && game.processor.players.at(from).major &&
        game.processor.players.at(from).alive) {
        status.BeginMartialLaw(game, from);
    } else if (status.IsMartialLaw()) {
        status.EndMartialLaw();
    }
    if (type == cultural && effects.placement) effects.placement(city.key, 6);
    const auto majors = game.lists.majors;
    for (Int id : majors) {
        if (id != local.owner) Signal(Step::expel, city, id);
    }
    local.RecalculateConversionTrends(pressure);
}

// Linux XP2 RVA 0x2a42110
Hash World::GetPurchasedPlots(WorkerCityID key, std::vector<Int>& result) const {
    for (auto i = cities.plots.size(); i > 0; --i) {
        if (cities.plots[i - 1].purchased == key) result.push_back(static_cast<Int>(i - 1));
    }
    return static_cast<Hash>(result.size());
}

// Partial. The host replaces the yield effect and resolves valid domains.
// Linux XP2 RVA 0x2a421b0
void World::SetPurchasedPlots(WorkerCityID key, std::span<const Int> plots) {
    auto* city = Find(key);
    if (!city) return;
    for (Int index : plots) {
        if (static_cast<Hash>(index) >= cities.plots.size()) continue;
        auto& plot = cities.plots[index];
        if (plot.purchased == key) continue;
        plot.owner = key.owner;
        plot.purchased = plot.working = key;
        Signal(Step::plot_yields, *city, index);
        Signal(Step::valid_domains, *city, index);
    }
}

// Partial. This is the transferring path. Parks, unit displacement and
// placement subscribers beyond the founding map are external.
// Linux XP2 RVA 0x2a591e0
void World::Destroy(Record* city) {
    if (!city) return;
    const auto key = city->key;
    auto& game = cities.grants.game;
    Signal(Step::destroying, *city);
    const auto majors = game.lists.majors;
    for (Int id : majors) Signal(Step::remove_governor, *city, id);
    for (auto& p : loyalty) {
        for (auto& governor : p.governors) {
            if (governor.assigned == &city->identity) governor.assigned = nullptr;
        }
    }
    for (auto& plot : cities.plots) {
        if (plot.working == key) plot.working.reset();
        if (plot.purchased != key) continue;
        plot.purchased.reset();
        plot.owner = -1;
        if (plot.city) {
            plot.city = false;
            plot.district = -1;
        }
    }
    if (eras) eras->players.at(key.owner).cities.erase(static_cast<Int>(key.id));
    std::erase(game.players.at(key.owner).city_order, static_cast<Int>(key.id));
    states.at(key.owner).erase(key.id);
    cities.players.at(key.owner).cities.erase(key.id);
    RefreshViews();
}

namespace {

bool dominant_unit(const World& world, PlotCoord location) {
    if (!world.effects.dominant) return false;
    const auto& grants = world.cities.grants;
    for (Int direction = 0; direction < 6; ++direction) {
        const auto* plot = grants.game.map->GetAdjacentPlot(location, direction);
        if (!plot) continue;
        for (const auto& layer : grants.occupants.layers) {
            const auto* list = layer.Get(plot->location);
            if (!list) continue;
            for (const auto& unit : *list) {
                if (unit.owner != -1 && unit.id != initialization::none &&
                    world.effects.dominant(unit)) return true;
            }
        }
    }
    return false;
}

} // namespace

// Partial. Cultural rebellion and rejection only. Ordinary buildings, the
// center and purchased plots use the same stores as founding. District
// replacements, Great Works, detailed improvement effects and wonders remain.
// Linux XP2 RVA 0x28ba390
Record* World::Transfer(Record& old, Int target, Hash type) {
    if (type != cultural && type != rejected)
        throw std::invalid_argument("unsupported city transfer type");
    auto& game = cities.grants.game;
    if (!pressure.find(target)) throw std::logic_error("missing transfer recipient");
    Signal(Step::transferring, old, target);
    if (free_cities && free_cities->player) {
        FreeCityTransfer view{old.key.owner, old.identity.location};
        if (target == free_cities->player->id && target != old.key.owner) {
            if (effects.free_city) view = effects.free_city(old);
            if ((!view.can_train && !free_cities->player->definitions.empty()) ||
                (!view.can_construct && !view.outer_defense_hp.empty()))
                throw std::logic_error("missing Free Cities build queries");
        }
        view.owner = old.key.owner;
        view.location = old.identity.location;
        free_cities->OnCityTransferred(view, target);
    }
    const auto location = old.identity.location;
    const Int from = old.key.owner;
    const bool capital = old.identity.capital;
    std::vector<Int> purchased;
    GetPurchasedPlots(old.key, purchased);
    std::vector<std::pair<Int, Int>> improvements;
    for (Int index : purchased) {
        auto& plot = cities.plots[index];
        if (plot.improvement != -1 && plot.improvement_owner == from) {
            improvements.emplace_back(index, plot.improvement);
            plot.improvement = plot.improvement_owner = -1;
        }
    }
    const Int population = old.city.population;
    const Int loyalty_q8 = old.identity.GetLoyalty();
    const Int garrison = state(old).garrison_damage;
    const Int outer = state(old).outer_damage;
    auto buildings = old.buildings;
    auto faith = old.faith;
    const auto previous = old.identity.accumulated;
    if (dominant_unit(*this, location)) {
        const auto religion = cities.grants.State(target).religion
                                  .GetReligionInMajorityOfCities(cities.religions);
        const auto amount = static_cast<Hash>(faith.PressureNeededForMajority(religion)) * 2;
        faith.AddReligiousPressure(religion, static_cast<Int>(amount), -1, cities.religions);
    }

    const auto majors = game.lists.majors;
    for (Int id : majors) Signal(Step::remove_governor, old, id);
    found_city::Parameters params{old.identity.original_owner, game.players.at(target).city_order.empty(),
                                  old.original_capital, type, GetTurnCityFounded(old), old.name};
    cities.SetAsCapital(old, false);
    Destroy(&old);
    if (capital) {
        FindandMovetoNewCapital(from);
        RefreshViews();
    }
    CheckIfOccupyingCities(from, target);
    auto* city = cities.Create(target, params, location, true);
    if (!city) return nullptr;
    // Initialize copies the new owner to the pre-occupation field (0x28947b6).
    SetOwnerBeforeOccupation(*city, target);
    RefreshViews();
    SetLastTransferType(*city, type);
    auto& status = state(*city);
    status.garrison_damage = garrison;
    status.outer_damage = outer;
    SetPurchasedPlots(city->key, purchased);
    city->buildings = std::move(buildings);
    for (Int i = 0; i < static_cast<Int>(cities.capital_buildings.size()); ++i) {
        if (cities.capital_buildings[i]) city->buildings.SetBuildingLocation(i, -1);
    }
    for (Int i = 0; i < static_cast<Int>(city->buildings.entries.size()); ++i) {
        if (city->buildings.HasBuilding(i)) Signal(Step::building, *city, i);
    }
    PopulationEffects population_effects{city->citizens, cities.workers(*city)};
    population_effects.workers.city = city->key;
    population_effects.religion = [&](City&, Int delta) {
        city->faith.DoPopulationChange(delta, cities.religions);
    };
    population_effects.signal = [&](const City&, Int) {
        if (cities.dispatch) cities.dispatch(found_city::Step::population, city, nullptr, -1);
    };
    city->city.ChangePopulation(population - city->city.population, &population_effects);
    DoCityTransferred(*city, previous, from, type, loyalty_q8);
    for (const auto& [index, improvement] : improvements) {
        if (effects.can_build && !effects.can_build(improvement, target)) continue;
        auto& plot = cities.plots[index];
        plot.improvement = improvement;
        plot.improvement_owner = target;
    }
    city->faith = std::move(faith);
    const Int majority = city->faith.GetMajorityReligion();
    city->faith.DoConquest(majority, target, city->view, cities.religions);
    city->identity.majority_religion = city->faith.GetMajorityReligion();
    Signal(Step::spies, *city);
    if (game.effects.AIActive()) Signal(Step::city_ai, *city);
    Signal(Step::monopolies, *city);
    if (type == cultural && effects.report) effects.report(0xcf61eb26, *city, from);
    Signal(Step::properties, *city, from);
    if (effects.report) effects.report(0xe05ec908, *city, from);
    return city;
}

// Linux XP2 RVA 0x2063b50
Int Diplomacy::DisposeOfRebelledCity(const ActivationCity& city) const {
    const Int previous = city.GetJustRebelledFrom();
    if (previous == -1) return 0;
    return relations && relations->allied.at(previous) && !permanent.at(previous) ? 4 : 0;
}

// Linux XP2 RVA 0x281a200
bool Destroy::MakeRequest(Int directive, Request& request) const {
    if (!handler) return false;
    request = {*handler, directive};
    return true;
}

// Linux XP2 RVA 0x281ffc0
bool Destroy::CanStart(const ActivationCity* city, const Request& request) const {
    if (!city || request.directive != 4) return true;
    if (city->GetJustRebelledFrom() == -1) return false;
    const auto& free = world.cities.grants.game.lists.free;
    return !free.empty() && free.front() != -1;
}

// Linux XP2 RVA 0x281a570
bool Destroy::UpdatesEndTurnBlockingState() {
    return true;
}

// Partial. Only rebellion keep and reject directives are supported.
// Linux XP2 RVA 0x2820030
void Destroy::Start(Record& city, const Request& request) const {
    if (!request.directive) return;
    const Int directive = *request.directive;
    const Hash type = GetLastTransferType(city);
    if ((directive != 2 && directive != 4) || (type != cultural && type != rejected))
        throw std::invalid_argument("unsupported city decision");
    auto& activation = world.state(city).activation;
    activation.SetJustConqueredFrom(-1);
    activation.SetJustRebelledFrom(-1);
    world.Signal(Step::command, city, directive);
    if (directive == 4) {
        const auto& free = world.cities.grants.game.lists.free;
        if (free.empty() || free.front() == -1) return;
        const Int owner = city.key.owner;
        if (auto* result = world.Transfer(city, free.front(), rejected)) {
            result->identity.DoRejectedByPlayer(world.pressure, owner);
        }
        return;
    }
    if (type == cultural) {
        city.identity.ResetAccumulatedIdentity();
        world.Signal(Step::kept, city, city.key.owner);
    }
    city.identity.DoCityKept(world.pressure);
}

// Linux XP2 RVA 0x2ba10b0
void Player::TransferCityByCulturalIdentity(Hash id, Int target) {
    auto* city = world.Find({owner, id});
    if (!city || target == -1 || city->identity.owner == -1) return;
    const Int from = city->identity.owner;
    const bool occupied = world.IsOccupied(*city, true);
    const Int previous = GetOwnerBeforeOccupation(*city);
    const auto& effects = world.effects;
    world.Signal(Step::losing, *city, owner);
    if (effects.notify) effects.notify(from, 0xf44f1408, *city);
    city = world.Transfer(*city, target, cultural);
    if (!city) return; // Guard the native caller's successful placement assumption.
    auto& activation = world.state(*city).activation;
    activation.SetJustRebelledFrom(from);
    if (occupied && previous != -1) world.CheckIfOccupyingCities(from, previous);
    world.Signal(Step::rebelled, *city, owner);

    auto& game = world.cities.grants.game;
    if (game.processor.players.at(target).human) {
        if (effects.notify) effects.notify(target, 0x291bf084, *city);
    } else {
        CityCommandContext context{world, *city};
        CityCommandManager commands{game.processor, nullptr, world.paused, &context};
        Destroy destroy{world, commands.handlers.GetHandlerIDFromHash(CityCommand::destroy)};
        Destroy::Request request;
        const auto choice = world.diplomacy.at(target).DisposeOfRebelledCity(activation);
        if (choice == 0 || choice == 4) destroy.MakeRequest(choice == 0 ? 2 : 4, request);
        CityCommand command{request.type};
        if (request.directive) command.parameters = *request.directive;
        if (commands.CanStart(command)) {
            const auto index = game.map->GetPlotIndex(city->identity.location);
            commands.Start(command);
            const auto key = world.cities.plots.at(index).purchased;
            city = key ? world.Find(*key) : nullptr;
            if (!city) return;
        }
    }
    for (Int observer : game.lists.majors) {
        if (observer == from || observer == target) continue;
        if (!effects.revealed || !effects.revealed(observer, city->identity.location)) continue;
        if (game.config.slots.at(target).level == initialization::free_cities ||
            game.config.slots.at(from).level == initialization::free_cities) {
            if (effects.notify) effects.notify(observer, 0x01084acd, *city);
        }
    }
}

Roster::Roster(Player& owner)
    : player(owner), grants(player.world.cities.grants.State(player.owner)),
      manager(PlayerTurnManager::Initialize(grants.movement, *this)) {
    manager.city_transfers = &player;
    manager.gameplay = &player.world.cities.grants.game.gameplay;
}

void Roster::Run(ActivationStep step) { if (run) run(step); }
void Roster::CalculateScore(bool value) { if (score) score(value); }
void Roster::ActivateAIControl(bool first) { if (ai) ai(first); }

std::span<const Hash> Roster::CityOrder() const {
    const auto& order = player.world.cities.grants.game.players.at(player.owner).city_order;
    cities.assign(order.begin(), order.end());
    return cities;
}

ActivationCity* Roster::FindCity(Id key) {
    return player.world.FindCity(player.owner, key);
}

void Roster::ActivateCity(Id key) {
    auto* city = player.world.Find({player.owner,key});
    if (!city) return;
    if (!city_inputs) throw std::logic_error("missing activation inputs for live city");
    auto inputs = city_inputs(*city, player.world.state(*city).activation);
    CityTurnManager{&city->turn}.DoTurnActivate(inputs);
}

void Roster::TransferCityByCulturalIdentity(Id key, Int target) {
    player.TransferCityByCulturalIdentity(key, target);
}

std::span<const Hash> Roster::UnitOrder() const {
    units.clear();
    for (const auto& [id, unit] : grants.units) units.push_back(id);
    return units;
}

void Roster::TurnStartCheck(Id key) { if (unit_start) unit_start(key); }
void Roster::CheckPromoteNotification(Id key) { if (promote) promote(key); }
bool& Roster::ProcessedTurn(Id key) { return grants.units.at(key).processed_turn; }
void Roster::ReportAttacksRemaining(Id key, Int value) { if (attacks) attacks(key, value); }
void Roster::ReportProcessedTurn(Id key) { if (processed) processed(key); }

std::span<const Hash> Roster::FormationOrder() const {
    formations.clear();
    for (const auto& [id, group] : grants.movement.formations) formations.push_back(id);
    std::ranges::sort(formations, initialization::SlotOrder{});
    return formations;
}

void Roster::Send(movement::Event event) { player.world.cities.grants.reports.Send(event); }

} // namespace c6::city_transfer
