#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"

#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Trade.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa65a0
bool Diplomacy::HasMet(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& relations) const {
    return relations.valid(other) && player != other && relations.HasMet(player, other);
}

// Linux XP2 RVA 0x2aaa040
Simulation::Diplomacy::Int Diplomacy::GetMetTurn(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& relations) const {
    return relations.valid(other) && player != other ? relations.GetMetTurn(player, other) : -1;
}

// Linux XP2 RVA 0x2aacfd0
Simulation::Diplomacy::Int Diplomacy::GetNumMinorsMet(const Simulation::Contact::Manager& contacts) const {
    Simulation::Diplomacy::Int count = 0;
    for (Simulation::Diplomacy::Int other : contacts.game.GetWasEverAliveMinors())
        if (player != other && HasMet(other, contacts.relations)) ++count;
    return count;
}

// Linux XP2 RVA 0x2aa78a0
bool Diplomacy::HasAllied(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& relations) const {
    return relations.IsAllied(player, other);
}

// Linux XP2 RVA 0x2aa86f0
bool Diplomacy::HasDelegationAt(Simulation::Diplomacy::Int other) const {
    return delegation.at(other);
}

// Linux XP2 RVA 0x2aa8710
bool Diplomacy::HasEmbassyAt(Simulation::Diplomacy::Int other) const {
    return embassy.at(other);
}

// Linux XP2 RVA 0x206dec0
Simulation::Diplomacy::Int Diplomacy::GetVisibilityOn(Simulation::Diplomacy::Int other) const {
    return int(m_diplomaticVisibility.m_value.at(other));
}

// Linux XP2 RVA 0x2ab7710
Simulation::Diplomacy::Int Diplomacy::GetVisibilitySource(Simulation::Diplomacy::Int other) const {
    return int(m_visibilitySource.m_value.at(other));
}

// Linux XP2 RVA 0x2aad330
void Diplomacy::SetVisibilityOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int level, const GameCore::Game::DiplomaticRelations& relations) {
    level = std::min(level, 4);
    if (int(m_diplomaticVisibility.m_value.at(other)) == level) return;
    m_diplomaticVisibility.edit()[other] = DiplomaticVisibilityTypes(level);
    const auto& report = relations.effects.report;
    if (report) report(0x3b09d4be, player, other, 0);
}

// Linux XP2 RVA 0x2ab76e0
void Diplomacy::SetVisibilitySource(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int source) {
    m_visibilitySource.edit().at(other) = DiplomaticVisibilitySources(source);
}

// Linux XP2 RVA 0x2aae9b0
void Diplomacy::AddDynamicVisibility(Simulation::Diplomacy::Int amount, Simulation::Diplomacy::Int source, Simulation::Diplomacy::Int origin) {
    m_aDynamicBonuses.edit().push_back({amount, DiplomaticVisibilitySources(source), DiplomaticSourceTypes(origin)});
}

// Linux XP2 RVA 0x2aae9e0
void Diplomacy::RemoveDynamicVisibility(Simulation::Diplomacy::Int source) {
    const auto match = [source](const auto& row) { return int(row.m_eSource) == source; };
    auto& rows = m_aDynamicBonuses.edit();
    rows.erase(std::remove_if(rows.begin(), rows.end(), match), rows.end());
}

// Linux XP2 RVA 0x2aad7a0
std::vector<Simulation::Diplomacy::VisibilityAddition> Diplomacy::GetDynamicVisibility(Simulation::Diplomacy::Int source) const {
    std::vector<Simulation::Diplomacy::VisibilityAddition> matches;
    for (const auto& row : m_aDynamicBonuses.m_value)
        if (int(row.m_eSource) == source) matches.push_back({row.m_iAmount, source, int(row.m_eSourceType)});
    return matches;
}

// Linux XP2 RVA 0x2aad560
bool Diplomacy::IsVisibilitySourceActive(Simulation::Diplomacy::Int other, const Simulation::Contact::VisibilitySource& source,
                                              const Simulation::Contact::Manager& contacts) const {
    const auto* trade = contacts.relations.trade;
    const auto has_addition = [&] { return !GetDynamicVisibility(source.index).empty(); };
    bool active = false;
    if (source.tech) active = has_addition();
    else if (source.trader) active = trade && Simulation::Diplomacy::CountOutgoingRoutesTo(*trade, player, other) > 0;
    else if (source.delegate) active = HasDelegationAt(other) || HasEmbassyAt(other);
    else if (source.trait) active = has_addition();
    else if (source.ally) active = HasAllied(other, contacts.relations);
    else if (source.spy) {
        const Simulation::Diplomacy::Int level = contacts.spying_level(player, other);
        active = source.level_required ? level >= source.level_required : level > 0;
    } else if (source.great_person) active = has_addition();

    return active || (source.trade_post_trait && has_addition() && trade &&
                      Simulation::Contact::HasTradingPostInOpponentCity(*trade, player, other, false));
}

// Linux XP2 RVA 0x2aa63e0
void Diplomacy::RecheckVisibilityOn(Simulation::Diplomacy::Int other, const Simulation::Contact::Manager& contacts) {
    if (!contacts.game.config.slots.at(other).IsMajor()) return;
    Simulation::Diplomacy::Id level = 0;
    Simulation::Diplomacy::Int last = -1;
    for (const auto& source : contacts.sources) {
        if (!IsVisibilitySourceActive(other, source, contacts)) continue;
        if (source.tech || source.trait || source.great_person || source.trade_post_trait) {
            const auto rows = GetDynamicVisibility(source.index);
            if (rows.empty()) continue;
            level += static_cast<Simulation::Diplomacy::Id>(rows.front().amount);
        } else {
            ++level;
        }
        last = source.index;
    }
    SetVisibilityOn(other, static_cast<Simulation::Diplomacy::Int>(level), contacts.relations);
    SetVisibilitySource(other, last);
}

// Linux XP2 RVA 0x2aad820
void Diplomacy::RecheckVisibilityOnAll(const Simulation::Contact::Manager& contacts) {
    for (Simulation::Diplomacy::Int other : contacts.game.lists.alive) RecheckVisibilityOn(other, contacts);
}

// Linux XP2 RVA 0x2aa9f10
void Diplomacy::SetHasMet(Simulation::Diplomacy::Int other, const Simulation::Contact::Manager& contacts) {
    const auto& slots = contacts.game.config.slots;
    if (slots.at(player).IsMajor() && slots.at(other).IsMajor()) gossip.try_emplace(other);
    RecheckVisibilityOn(other, contacts);
    contacts.relations.SetHasMet(player, other, contacts.game.GetCurrentGameTurn());
}

// Linux XP2 RVA 0x2aa1980
void Diplomacy::OnPlayersMet(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second, const Simulation::Contact::Manager& contacts) {
    if (first != player || second == -1) return;
    met_era.at(second) = contacts.game.players.at(player).era;
    contacts.relations.player(second).met_era.at(player) = contacts.game.players.at(second).era;
}

} // namespace GameCore::Player

namespace Simulation::Contact {
namespace {

const GameCore::Map::Player::Visibility::Instance& sight(const Manager& manager, Int viewer) {
    if (!manager.visibility) throw std::logic_error("Contact discovery needs the visibility manager");
    return manager.visibility->GetVisibility(viewer);
}

const GameCore::Map::IInstance& geometry(const Manager& manager) {
    if (!manager.game.map) throw std::logic_error("Contact location needs the initialized map");
    return *manager.game.map;
}

} // namespace

// Linux XP2 RVA 0x2b970b0
bool HasTradingPostInOpponentCity(const GameCore::Trade::Manager& trade, Int player, Int other, bool active_only) {
    for (const auto* entry : trade.CityTrades()) {
        const auto& city = *entry;
        if (city.key.owner != other) continue;
        if (city.HasActiveTradingPost(player, trade) ||
            (!active_only && city.HasInactiveTradingPost(player, trade))) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2919e10
GameCore::Diplomacy::Statement::FirstMeeting FirstMeeting::Create(Id type, Int from, Int to) {
    return {from, to, type, UINT32_MAX};
}

// Linux XP2 RVA 0x291a340
void FirstMeeting::SetHospitalityCityLocation(GameCore::Diplomacy::Statement::Instance& statement, PlotCoord location) {
    statement.hospitality_city = location;
}

// Linux XP2 RVA 0x2c43960
void Manager::CompleteMovement(GameCore::Player::ComponentID source) const {
    if (!source.IsValid() || source.GetType() != GameCore::Player::ComponentID::UNIT) return;
    if (!edit_unit) return;
    if (auto* unit = edit_unit(source)) unit->CompleteMovement();
}

// Linux XP2 RVA 0x2a597f0
const GameCore::City::Instance* Manager::FindClosest(Int player, const GameCore::Map::IInstance::Plot& plot,
                                               bool prefer_owner, Int expected_owner) const {
    const auto& source = relations.sources.at(player);
    if (!source.cities) return nullptr;
    const auto& cities = source.cities->cities;
    if (prefer_owner && owner(plot) == expected_owner) {
        const Id id = owning_city(plot);
        if (id != UINT32_MAX && cities.contains(id)) return &cities.at(id);
    }
    const auto& map = geometry(*this);
    const auto& roster = source.roster ? *source.roster : game.players.at(player);
    const GameCore::City::Instance* best = nullptr;
    Int distance = INT32_MAX;
    for (Int id : roster.city_order) {
        const auto& city = cities.at(id);
        const Int d = map.GetPlotDistance(plot.index, map.GetPlotIndex(city.identity.location));
        if (d < distance) {
            best = &city;
            distance = d;
        }
    }
    return best;
}

// Linux XP2 RVA 0x2b51f50
void Manager::Meet(Int first, Int second, const GameCore::Map::IInstance::Plot* plot, GameCore::Player::ComponentID source) {
    const auto& players = game.processor.players;
    if (first == -1 || second == -1 || first == second ||
        !players.at(first).IsAlive() || !players.at(second).IsAlive()) return;
    auto& a = relations.player(first);
    if (a.HasMet(second, relations)) return;
    auto& b = relations.player(second);
    a.SetHasMet(second, *this);
    b.SetHasMet(first, *this);
    CompleteMovement(source);

    const auto& left = game.config.slots.at(first);
    const auto& right = game.config.slots.at(second);
    auto event = [&](Id type) { if (report) report(type, source, first, second); };
    if (left.level == Initialization::barbarian || right.level == Initialization::barbarian) {
        event(0x09a285e8);
        return;
    }
    if (plot && notify && !(game.config.IsAnyMultiplayer() && left.IsMajor() && right.IsMajor()
                            && left.IsHuman() != right.IsHuman())) {
        notify(0x8953b839, first, second, plot->location);
        notify(0x8953b839, second, first, plot->location);
    }
    event(0x133d411c);
    if ((left.IsMajor() && right.level == minor) || (left.level == minor && right.IsMajor()))
        event(0x08b3bf96);
    if (left.IsMajor() && right.IsMajor() && plot) {
        event(0x892f171c);
        if (!game.IsGenerating() && left.IsHuman() != right.IsHuman()) {
            // The caller measures from city to plot after the plot-to-city search.
            const auto distance = [&](const GameCore::City::Instance* city) {
                if (!city) return INT32_MAX;
                const auto& map = geometry(*this);
                return map.GetPlotDistance(map.GetPlotIndex(city->identity.location), plot->index);
            };
            const auto* first_city = FindClosest(first, *plot, false, -1);
            const Int first_distance = distance(first_city);
            const auto* second_city = FindClosest(second, *plot, false, -1);
            const Int second_distance = distance(second_city);
            PlotCoord location = Initialization::invalid;
            Id type = 0xd69a0de2;
            if (first_distance <= hospitality_distance && first_distance < second_distance) {
                location = first_city->identity.location;
                type = 0x411e77e0;
            } else if (second_city && second_distance <= hospitality_distance) {
                location = second_city->identity.location;
                type = 0x6c01793e;
            }
            const Int from = left.IsHuman() ? second : first;
            const Int to = left.IsHuman() ? first : second;
            auto statement = FirstMeeting::Create(type, from, to);
            FirstMeeting::SetHospitalityCityLocation(statement, location);
            sessions.RequestSession(statement);
        }
    }
    if (!a.state) a.OnPlayersMet(first, second, *this);
    game.GetSignals().players_met.Emit(first, second);
    if (players_met) players_met(first, second);
}

// Linux XP2 RVA 0x2be2780
void Manager::ViewPlot(Int viewer, const GameCore::Map::IInstance::Plot* plot, Int origin, bool,
                       Visibility::State state, GameCore::Player::ComponentID source) {
    if (!plot || state == Visibility::State::unknown) return;
    const Int other = owner(*plot);
    if (other == viewer || !relations.valid(other)) return;
    if (game.config.slots.at(other).IsHuman()) {
        if (origin >= 0 && !sight(*this, other).IsRevealed(origin)) return;
        Meet(other, viewer, plot, source);
    } else {
        Meet(viewer, other, plot, source);
    }
}

// Linux XP2 RVA 0x2be2880
void Manager::ViewUnit(Int viewer, const TurnUnit* unit, const GameCore::Map::IInstance::Plot* plot,
                       Int origin, bool, GameCore::Player::ComponentID source) {
    if (!unit) return;
    const Int other = unit->movement.owner;
    if (!game.config.slots.at(other).IsHuman()) {
        Meet(viewer, other, plot, source);
    } else if (origin < 0) {
        Meet(other, viewer, plot, Visibility::no_source);
    } else if (sight(*this, other).IsRevealed(origin)) {
        Meet(other, viewer, geometry(*this).GetPlot(origin), source);
    }
}

// Linux XP2 RVA 0x2be2980
void Manager::UnitMoved(const TurnUnit& unit, PlotCoord) {
    const auto location = unit.location;
    if (!location.IsValid()) return;
    const Int player = unit.movement.owner;
    const bool human = game.config.slots.at(player).IsHuman();
    for (const Int viewer : game.lists.alive) {
        if (viewer == player || (human && !game.config.slots.at(viewer).IsHuman())) continue;
        if (!sight(*this, viewer).IsVisible(location)) continue;
        if (!relations.player(viewer).HasMet(player, relations))
            Meet(viewer, player, geometry(*this).GetPlot(unit.location), Visibility::no_source);
    }
}

} // namespace Simulation::Contact
