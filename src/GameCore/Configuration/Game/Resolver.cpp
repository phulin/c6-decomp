#include "Database/Interfaces.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Configuration/Game/Resolver.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/District/Pillage.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Utility {

// Linux XP2 RVA 0x28e8a90
void ShuffleArray(std::uint32_t* values, std::int32_t count, GameCore::Random& stream) {
    for (std::int32_t i = 0; i < count; ++i) {
        const auto offset = stream.Get(static_cast<std::uint16_t>(count - i));
        if (offset) std::swap(values[i], values[i + offset]);
    }
}

} // namespace Simulation::Utility

namespace Simulation::Initialization {
namespace {

constexpr Hash random_type = 0x193ce2ac;

bool keyword(std::string_view value, std::string_view upper) {
    return std::ranges::equal(value, upper, [](char ch, char expected) {
        return (ch >= 'a' && ch <= 'z' ? ch - 'a' + 'A' : ch) == expected;
    });
}

} // namespace

}

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28eb7a0
void Instance::SetLeaderTypeName(const char* name) {
    const std::string_view value = name ? name : "";
    const auto pool = Simulation::Initialization::keyword(value, "RANDOM_POOL1") ? Simulation::Initialization::random_pool1 :
                      Simulation::Initialization::keyword(value, "RANDOM_POOL2") ? Simulation::Initialization::random_pool2 : 0;
    if (value.empty() || Simulation::Initialization::keyword(value, "RANDOM") || pool) {
        leader_name = "";
        leader = Simulation::Initialization::none;
        leader_pool = pool;
        return;
    }
    if (Simulation::Initialization::keyword(value, "UNDEFINED")) {
        leader_name.reset();
        leader = 0;
    } else {
        leader_name = name;
        leader = GameCore::Utilities::MakeHash(leader_name->c_str());
    }
    leader_pool = 0;
}

// Linux XP2 RVA 0x28eb0d0
void Instance::SetCivilizationTypeName(const char* name) {
    const std::string_view value = name ? name : "";
    if (value.empty() || Simulation::Initialization::keyword(value, "RANDOM")) {
        civilization_name = "";
        civilization = Simulation::Initialization::none;
    } else if (Simulation::Initialization::keyword(value, "UNDEFINED")) {
        civilization_name.reset();
        civilization = 0;
    } else {
        civilization_name = name;
        civilization = GameCore::Utilities::MakeHash(civilization_name->c_str());
    }
}

} // namespace GameCore::Configuration::Player

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e4da0
bool Instance::IsPlayByCloud() const noexcept {
    return game_mode == 0x10ff95a6;
}

} // namespace GameCore::Configuration::Game

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28eafc0
void Instance::SetSlotStatus(Simulation::Initialization::Id value, GameCore::Configuration::Game::Instance* owner) {
    variants.SetVariant(GameCore::Utilities::MakeHash("SLOT_STATUS"), value);
    status = value;
    if (!owner) return;
    if (owner->IsPlayByCloud() && value != 3 && IsHumanRequired() != (value == 0)) {
        variants.SetVariant(GameCore::Utilities::MakeHash("HUMAN_REQUIRED"), value == 0);
        SetHumanRequired(value == 0);
    }
    owner->UpdatePlayerLists();
}

// Linux XP2 RVA 0x28ec2a0
bool Instance::IsHidden() const noexcept {
    return IsParticipant() && hidden;
}

} // namespace GameCore::Configuration::Player

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e4ed0
Simulation::Initialization::Hash Instance::GetParticipatingPlayerCount(bool majors_only) const noexcept {
    Simulation::Initialization::Hash count = 0;
    for (const auto& slot : slots) {
        if (slot.IsParticipant() && (!majors_only || slot.IsMajor())) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x28e5170
Simulation::Initialization::Hash Instance::GetHiddenPlayerCount() const noexcept {
    return static_cast<Simulation::Initialization::Hash>(std::ranges::count_if(slots, &GameCore::Configuration::Player::Instance::IsHidden));
}

} // namespace GameCore::Configuration::Game

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28ebd10
void Instance::SetTeam(Simulation::Initialization::Id value) noexcept {
    team = value;
}

} // namespace GameCore::Configuration::Player

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e4dd0
bool Instance::IsTeamInUse(Simulation::Initialization::Id team) const noexcept {
    return std::ranges::any_of(slots, [team](const GameCore::Configuration::Player::Instance& slot) {
        return slot.IsParticipant() && slot.GetTeam() == team;
    });
}

// Linux XP2 RVA 0x28e55a0
void Instance::UpdateMissingTeams() {
    Simulation::Initialization::Id next = 0;
    for (GameCore::Configuration::Player::Instance& slot : slots) {
        if (!slot.IsParticipant() || slot.GetTeam() != -1) continue;
        while (IsTeamInUse(next)) ++next;
        slot.SetTeam(next++);
    }
}

} // namespace GameCore::Configuration::Game

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28ebda0
void Instance::SetHandicapTypeID(Simulation::Initialization::Hash value, const GameCore::Configuration::Game::Instance& config) {
    if (value == Simulation::Initialization::none) {
        handicap = Simulation::Initialization::none;
    } else if (value < config.difficulties.size()) {
        const auto it = std::ranges::find(config.difficulties, static_cast<Simulation::Initialization::Id>(value),
                                         &std::pair<const Simulation::Initialization::Hash, Simulation::Initialization::Id>::second);
        handicap = it != config.difficulties.end() ? it->first : Simulation::Initialization::none;
    } else {
        handicap = Simulation::IsHash(value) ? value : Simulation::Initialization::none;
    }
}

} // namespace GameCore::Configuration::Player

namespace Simulation::Initialization {

// Linux XP2 RVA 0x29f8870
void LeaderSetup::GetAllPossibleLeaders(Pool& out) const {
    if (!rules.links_available) return;
    for (const auto& leader : rules.leaders) {
        if (leader.is_barbarian) continue;
        for (const auto& [name, civ] : rules.civilization_leaders) {
            if (name != leader.name) continue;
            const auto it = std::ranges::find(rules.civilizations, civ, &LeaderRules::Civilization::name);
            if (it != rules.civilizations.end() && it->level == major) out.emplace_back(name, civ);
        }
    }
}

// XP2 uses find_last_of("::"), so even a single colon discards the prefix.
// Linux XP2 RVA 0x29faa40
std::string LeaderSetup::LeaderValue(const std::string& value) {
    const auto colon = value.rfind(':');
    return colon == std::string::npos ? value : value.substr(colon + 1);
}

// Linux XP2 RVA 0x29f94e0
bool LeaderSetup::GetPossibleValuesForPlayer(const GameCore::Configuration::Player::Instance& slot, Pool& out) const {
    if (!slot.leader_values || !rules.links_available) return false;
    const auto& text = *slot.leader_values;
    std::size_t begin = 0;
    for (;;) {
        const auto end = text.find(',', begin);
        const auto name = LeaderValue(text.substr(begin, end - begin));
        for (const auto& row : rules.civilization_leaders) {
            if (row.first == name) out.push_back(row);
        }
        if (end == std::string::npos) return true;
        begin = end + 1;
    }
}

namespace {

bool matches(const std::string& candidate, const std::string& selected, const LeaderSetup::Pool& aliases) {
    if (candidate == selected) return true;
    for (const auto& [a, b] : aliases) {
        if ((a == candidate && b == selected) || (a == selected && b == candidate)) return true;
    }
    return false;
}

} // namespace

// Linux XP2 RVA 0x29fac30
bool LeaderSetup::LeaderInUse(const std::string& candidate) const {
    for (Id id : game.config.participants) {
        const auto& slot = game.config.GetPlayerConfiguration(id);
        if (slot.leader_name && matches(candidate, *slot.leader_name, rules.duplicate_leaders)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29fad60
bool LeaderSetup::CivilizationInUse(const std::string& candidate) const {
    for (Id id : game.config.participants) {
        const auto& slot = game.config.GetPlayerConfiguration(id);
        if (slot.civilization_name) {
            if (matches(candidate, *slot.civilization_name, rules.duplicate_civilizations)) return true;
        } else if (slot.leader_name && rules.links_available) {
            for (const auto& [leader, civ] : rules.civilization_leaders) {
                if (leader == *slot.leader_name && matches(candidate, civ, rules.duplicate_civilizations))
                    return true;
            }
        }
    }
    return false;
}

namespace {

// All weights in these three selectors are one. ChooseByWeight always draws,
// including for empty and singleton vectors. Empty index vectors return zero.
std::uint32_t draw(Initializer& game, std::size_t size) {
    return game.GetRandNum(static_cast<std::uint16_t>(size));
}

template<class T>
void sort_unique(std::vector<T>& values) {
    std::ranges::sort(values);
    values.erase(std::unique(values.begin(), values.end()), values.end());
}

} // namespace

// Linux XP2 RVA 0x29fa8c0
void LeaderSetup::PickRandomLeader(const Pool& pool, std::uint32_t& index) const {
    index = draw(game, pool.size());
}

// Linux XP2 RVA 0x29fb0c0
std::string LeaderSetup::CandidateCivilization(const Pool& pool, std::uint32_t index) {
    return pool.at(index).second;
}

// Linux XP2 RVA 0x29fb280
bool LeaderSetup::CandidateLeaderInUse(const Pool::value_type& row) const {
    return LeaderInUse(row.first);
}

// Linux XP2 RVA 0x29fb2a0
std::string LeaderSetup::CandidateLeader(const Pool::value_type& row) {
    return row.first;
}

// Linux XP2 RVA 0x29f9970
bool LeaderSetup::PickRandomLeader_DistinctCivilization(const Pool& pool, std::uint32_t& index) const {
    Indices available;
    std::vector<std::string> civilizations;
    for (std::uint32_t i = 0; i < pool.size(); ++i) {
        const auto& [leader, civ] = pool[i];
        if (LeaderInUse(leader) || CivilizationInUse(civ)) continue;
        available.push_back(i);
        civilizations.push_back(CandidateCivilization(pool, i));
    }
    if (available.empty()) return false;
    sort_unique(civilizations);
    const auto& chosen = civilizations[draw(game, civilizations.size())];
    std::erase_if(available, [&](auto i) { return pool[i].second != chosen; });
    index = available[draw(game, available.size())];
    return true;
}

// Linux XP2 RVA 0x29fa300
bool LeaderSetup::PickRandomLeader_DistinctLeader(const Pool& pool, std::uint32_t& index) const {
    std::vector<std::string> leaders;
    for (const auto& row : pool) {
        if (!CandidateLeaderInUse(row)) leaders.push_back(CandidateLeader(row));
    }
    if (leaders.empty()) return false;
    sort_unique(leaders);
    const auto& chosen = leaders[draw(game, leaders.size())];
    Indices matches;
    for (std::uint32_t i = 0; i < pool.size(); ++i) {
        if (pool[i].first == chosen) matches.push_back(i);
    }
    index = matches[draw(game, matches.size())];
    return true;
}

namespace {

void set_level(GameCore::Configuration::Player::Instance& slot, const LeaderRules::Civilization& civ) {
    slot.SetCivilizationLevelTypeName(civ.level_name.c_str());
    if (civ.level_name.empty()) slot.level = civ.level;
}

std::optional<std::string> first_text(Database::IDatabaseConnection1* db, const char* sql, const char* key) {
    if (!db) return {};
    std::unique_ptr<Database::IDatabaseQuery1> query(db->Query(sql, -1));
    if (!query || !query->Bind(1, key, true) || !query->Step()) return {};
    const char* value = query->GetText(0);
    std::string result = value ? value : "";
    query->Reset();
    return result;
}

bool leader_defaults(GameCore::Configuration::Player::Instance& slot,
                     const GameCore::Configuration::Game::Instance* config) {
    const auto type = slot.GetLeaderTypeID();
    if (!type || type == none) {
        slot.SetLeaderName(nullptr);
        slot.SetAgendaTypeName(nullptr);
        return true;
    }
    const char* name = slot.GetLeaderTypeName(false);
    if (config) {
        const auto row = config->leader_display_names.find(type);
        if (row != config->leader_display_names.end() && IsNullOrEmpty(slot.display_name.c_str()))
            slot.SetLeaderName(row->second.c_str());
        const auto& rows = config->historical_agendas;
        const auto match = name ? rows.find(name) : rows.end();
        slot.SetAgendaTypeName(match == rows.end() ? nullptr : match->second.c_str());
    } else {
        const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(type);
        if (leader && IsNullOrEmpty(slot.display_name.c_str())) slot.SetLeaderName(leader->GetName());
        const auto agenda = first_text(GameCore::Context::Globals::GetGameplayDatabase(),
            "SELECT AgendaType FROM HistoricalAgendas WHERE LeaderType = ?", name);
        slot.SetAgendaTypeName(agenda ? agenda->c_str() : nullptr);
    }
    return true;
}

void civilization_defaults(GameCore::Configuration::Player::Instance& slot, const LeaderRules* rules) {
    auto* db = rules ? nullptr : GameCore::Context::Globals::GetGameplayDatabase();
    if (!slot.GetCivilizationTypeID()) {
        const auto leader = slot.GetLeaderTypeID();
        if (leader == none || leader == random_type || !slot.GetLeaderTypeName(false)) {
            slot.SetCivilizationTypeName(nullptr);
        } else if (!rules) {
            const auto civ = first_text(db,
                "SELECT CivilizationType FROM CivilizationLeaders WHERE LeaderType = ? LIMIT 1",
                slot.GetLeaderTypeName(false));
            if (civ) slot.SetCivilizationTypeName(civ->c_str());
        } else if (rules->links_available) {
            const auto row = std::ranges::find(rules->civilization_leaders, slot.GetLeaderTypeName(false),
                                               &LeaderSetup::Pool::value_type::first);
            if (row != rules->civilization_leaders.end()) slot.SetCivilizationTypeName(row->second.c_str());
        }
    }
    const auto type = slot.GetCivilizationTypeID();
    if (type == none || !type) {
        slot.SetLeaderTypeName(type == none ? "RANDOM" : "UNDEFINED");
        slot.SetAgendaTypeName(nullptr);
        return;
    }
    const auto leader = slot.GetLeaderTypeID();
    if (!leader || leader == none || leader == random_type) {
        if (rules) {
            if (!rules->links_available) throw std::logic_error("civilization defaults need leader links");
            const std::string* first = nullptr;
            for (const auto& [name, civ] : rules->civilization_leaders) {
                if (slot.civilization_name == civ && (!first || name < *first)) first = &name;
            }
            if (first) slot.SetLeaderTypeName(first->c_str());
        } else {
            const auto first = first_text(db,
                "SELECT LeaderType FROM CivilizationLeaders WHERE CivilizationType = ? ORDER BY LeaderType LIMIT 1",
                slot.GetCivilizationTypeName(false));
            if (first) slot.SetLeaderTypeName(first->c_str());
        }
        if (slot.IsMajor() && IsNullOrEmpty(slot.GetLeaderTypeName(false))) {
            if (rules) {
                if (rules->leaders.empty()) throw std::logic_error("missing fallback leader definition");
                slot.SetLeaderTypeName(rules->leaders.front().name.c_str());
            } else if (const auto* first = GameCore::Definitions::GetLeaderDefinitions().At(0)) {
                slot.SetLeaderTypeName(first->GetLeaderType());
            }
        }
    }
    auto describe = [&](const char* description, const char* name, const char* adjective) {
        if (slot.GetCivilizationDescription().empty()) slot.SetCivilizationDescription(description);
        if (slot.GetCivilizationShortDescription().empty()) slot.SetCivilizationShortDescription(name);
        if (slot.GetCivilizationAdjective().empty()) slot.SetCivilizationAdjective(adjective);
    };
    if (rules) {
        for (const auto& civ : rules->civilizations) {
            if (GameCore::Utilities::MakeHash(civ.name.c_str()) != type) continue;
            set_level(slot, civ);
            describe(civ.description.c_str(), civ.short_description.c_str(), civ.adjective.c_str());
            break;
        }
    } else if (const auto* civ = GameCore::Definitions::GetCivilizationDefinitions().Find(type)) {
        slot.SetCivilizationLevelTypeName(civ->GetStartingCivilizationLevelType());
        describe(civ->GetDescription(), civ->GetName(), civ->GetAdjective());
    }
    slot.SetColor(none);
}

} // namespace

bool LeaderSetup::SetCivilizationDefaults(GameCore::Configuration::Player::Instance& slot) const {
    civilization_defaults(slot, &rules);
    return slot.SetLeaderDefaults(game.config);
}

} // namespace Simulation::Initialization

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28eb3b0
bool Instance::SetCivilizationDefaults() {
    Simulation::Initialization::civilization_defaults(*this, nullptr);
    return SetLeaderDefaults();
}

// Linux XP2 RVA 0x28ebae0
bool Instance::SetLeaderDefaults() {
    return Simulation::Initialization::leader_defaults(*this, nullptr);
}

bool Instance::SetLeaderDefaults(const GameCore::Configuration::Game::Instance& config) {
    return Simulation::Initialization::leader_defaults(*this, &config);
}

} // namespace GameCore::Configuration::Player

namespace Simulation::Initialization {

LeaderSetup::Pool LeaderSetup::candidates(const GameCore::Configuration::Player::Instance& slot, const Pool& all) const {
    Pool result;
    if (!GetPossibleValuesForPlayer(slot, result) || result.empty()) return all;
    return result;
}

void LeaderSetup::select(GameCore::Configuration::Player::Instance& slot, const Pool& pool, std::uint32_t index) const {
    // The native unchecked access happens after the draw, even when the pool is empty.
    if (index >= pool.size()) throw std::logic_error("no leader pair to assign");
    slot.SetLeaderTypeName(pool[index].first.c_str());
    slot.SetCivilizationTypeName(pool[index].second.c_str());
    SetCivilizationDefaults(slot);
}

// Linux XP2 RVA 0x29fa9a0
std::string LeaderSetup::FormatCustomLeader(const LeaderPair& row) {
    return std::get<1>(row) + "::" + std::get<0>(row);
}

// Linux XP2 RVA 0x29fab90
std::string LeaderSetup::FormatLeader(const LeaderPair& row) {
    return std::get<1>(row) + "::" + std::get<0>(row);
}

// Linux XP2 RVA 0x29f8e70
bool LeaderSetup::ResolveRandomLeaderForPlayerFromCustomPool(Id id, const Pool& all, Hash pool_id) const {
    GameCore::Configuration::Player::Instance& slot = game.config.EditPlayerConfiguration(id);
    if (!slot.IsMajor()) return true;
    auto pool = candidates(slot, all);
    if (pool_id != random_pool1 && pool_id != random_pool2) return false;
    const auto it = game.config.leader_pools.find(pool_id);
    if (it == game.config.leader_pools.end()) return false;
    const auto& excluded = it->second;
    std::erase_if(pool, [&](const auto& row) {
        return std::ranges::find(excluded, row.first) != excluded.end();
    });
    std::uint32_t index = 0;
    if (!PickRandomLeader_DistinctCivilization(pool, index) && !PickRandomLeader_DistinctLeader(pool, index)) {
        if (game.config.no_duplicate_leaders.value_or(true)) return false;
        PickRandomLeader(pool, index);
    }
    select(slot, pool, index);
    return true;
}

// Linux XP2 RVA 0x29f89d0
bool LeaderSetup::ResolveRandomLeaderForPlayer(Id id, const Pool& all) const {
    GameCore::Configuration::Player::Instance& slot = game.config.EditPlayerConfiguration(id);
    if (!slot.IsMajor()) return true;
    if (slot.leader_pool && ResolveRandomLeaderForPlayerFromCustomPool(id, all, slot.leader_pool))
        return true;
    if (slot.leader != none && slot.leader != random_type) return true;
    const auto pool = candidates(slot, all);
    std::uint32_t index = 0;
    if (!PickRandomLeader_DistinctCivilization(pool, index) && !PickRandomLeader_DistinctLeader(pool, index))
        PickRandomLeader(pool, index);
    select(slot, pool, index);
    return true;
}

// Linux XP2 RVA 0x29f8df0
bool LeaderSetup::ResolveRandomLeader(Id id) const {
    Pool pool;
    GetAllPossibleLeaders(pool);
    return ResolveRandomLeaderForPlayer(id, pool);
}

// Linux XP2 RVA 0x28e8960
bool LeaderSetup::ExcludedCityState(const std::set<std::uint32_t>& excluded, std::uint32_t index) {
    return excluded.contains(index);
}

// Linux XP2 RVA 0x28e7a60
void LeaderSetup::GetPossibleCityStates(Indices& out) const {
    out.clear();
    const auto resolve = [&](const std::string& name) -> std::optional<std::uint32_t> {
        const auto& rows = rules.civilizations;
        const auto it = std::ranges::find(rows, name, &LeaderRules::Civilization::name);
        if (it == rows.end()) return std::nullopt;
        return static_cast<std::uint32_t>(it - rows.begin());
    };
    for (const auto& name : rules.map_city_states) {
        if (auto index = resolve(name); index && (!rules.targeted_map || rules.civilizations[*index].allowed))
            out.push_back(*index);
    }

    std::map<Hash, std::uint32_t> plots;
    const auto add_starts = [&](const LeaderRules::MapStarts& source, bool serialized) {
        const auto add = [&](Hash plot, const std::string& name) {
            auto index = resolve(name);
            if (!index) return;
            const auto& civ = rules.civilizations[*index];
            if (civ.level != Simulation::Religion::minor_level) return;
            if (serialized) {
                if (!rules.targeted_map || civ.allowed) plots.emplace(plot, *index);
            } else {
                plots[plot] = *index;
            }
        };
        if (!serialized) {
            for (Hash plot : source.cleared) plots.erase(plot);
        }
        for (const auto& [plot, leader] : source.leaders) {
            if (std::ranges::find(rules.leaders, leader, &LeaderRules::Leader::name) == rules.leaders.end())
                continue;
            for (const auto& [name, civ] : rules.civilization_leaders) {
                if (name == leader) add(plot, civ);
            }
        }
        for (const auto& [plot, civ] : source.civilizations) add(plot, civ);
    };
    add_starts(rules.serialized_starts, true);
    add_starts(rules.configuration_starts, false);
    add_starts(rules.gameplay_starts, false);
    for (const auto& [plot, index] : plots) out.push_back(index);

    if (out.empty()) {
        for (std::uint32_t i = 0; i < rules.civilizations.size(); ++i) {
            const auto& civ = rules.civilizations[i];
            if (civ.level == Simulation::Religion::minor_level && civ.allowed) out.push_back(i);
        }
    }
    sort_unique(out);
    std::set<std::uint32_t> excluded;
    for (const auto& name : game.config.exclude_city_states) {
        if (auto index = resolve(name)) excluded.insert(*index);
    }
    std::erase_if(out, [&](auto i) { return ExcludedCityState(excluded, i); });
}

void LeaderSetup::ShuffleArray(Indices& indices, GameCore::Random& stream) {
    Utility::ShuffleArray(indices.data(), static_cast<Id>(indices.size()), stream);
}

// Linux XP2 RVA 0x28e7690
void LeaderSetup::GetShuffledAvailableCityStates(Indices& out) const {
    Indices possible;
    GetPossibleCityStates(possible);
    out.clear();
    for (auto i : possible) {
        const auto type = GameCore::Utilities::MakeHash(rules.civilizations[i].name.c_str());
        const bool used = std::ranges::any_of(game.config.slots, [type](const GameCore::Configuration::Player::Instance& s) {
            return s.IsInUse() && s.IsMinor() && s.civilization == type;
        });
        if (!used) out.push_back(i);
    }
    if (game.game_attached) ShuffleArray(out, game.gameplay);
}

void LeaderSetup::assign_city_state(GameCore::Configuration::Player::Instance& slot, const LeaderRules::Civilization& civ,
                                    Id status, bool reset_team) const {
    slot.SetSlotStatus(status, &game.config);
    if (reset_team) slot.SetTeam(-1);
    slot.SetLeaderTypeName(nullptr);
    slot.SetCivilizationTypeName(nullptr);
    slot.SetCivilizationTypeName(civ.name.c_str());
    slot.hidden = true;
    SetCivilizationDefaults(slot);
}

// Linux XP2 RVA 0x28e72b0
void LeaderSetup::AddCityStates(std::uint32_t count) const {
    Indices available;
    GetShuffledAvailableCityStates(available);
    for (std::uint32_t i = 0; i < available.size(); ++i) {
        const Id id = game.config.GetFirstNotInUsePlayer();
        if (id == -1) break;
        assign_city_state(game.config.slots[id], rules.civilizations[available[i]], i < count ? 1 : 5, true);
    }
}

// Linux XP2 RVA 0x28e7460
bool LeaderSetup::RandomCityStates() const {
    Indices available;
    GetShuffledAvailableCityStates(available);
    auto it = available.begin();
    for (auto& slot : game.config.slots) {
        if (!slot.IsInUse() || !slot.IsMinor()) continue;
        if (slot.civilization != none && slot.civilization != random_type) continue;
        if (it == available.end()) {
            slot.SetSlotStatus(2, &game.config);
        } else {
            assign_city_state(slot, rules.civilizations[*it++], 1, false);
        }
    }
    return true;
}

// Linux XP2 RVA 0x28e7180
bool LeaderSetup::CITY_STATE_COUNT() const {
    const auto& config = game.config;
    if (config.world_builder) return true;
    Id count = config.city_state_count;
    if (count == -1) {
        const auto visible = config.GetParticipatingPlayerCount(false) - config.GetHiddenPlayerCount();
        count = config.GetMapConfiguration().IsWorldBuilder() ? 0 : static_cast<Id>(visible * 150u / 100u);
    }
    for (const auto& slot : config.slots) {
        if (slot.IsInUse() && slot.IsMinor()) return true;
    }
    if (count > 0) AddCityStates(static_cast<std::uint32_t>(count));
    return true;
}

namespace {

// Both global slots search the cached participants first and allocate from the high end.
GameCore::Configuration::Player::Instance* add_global_player(GameCore::Configuration::Game::Instance& config, const LeaderRules& rules, const char* name,
                        bool copy_adjective) {
    const auto type = GameCore::Utilities::MakeHash(name);
    for (const auto* slot : config.GetParticipants()) {
        if (slot->GetCivilizationTypeID() == type) return nullptr;
    }
    const auto civ = std::ranges::find(rules.civilizations, name, &LeaderRules::Civilization::name);
    if (civ == rules.civilizations.end()) return nullptr;
    for (auto it = config.slots.rbegin(); it != config.slots.rend(); ++it) {
        if (it->IsInUse()) continue;
        it->SetSlotStatus(1, &config);
        it->SetCivilizationTypeName(name);
        it->SetHidden(true);
        it->SetCivilizationDescription(civ->description.c_str());
        it->SetCivilizationShortDescription(civ->short_description.c_str());
        set_level(*it, *civ);
        if (copy_adjective) it->SetCivilizationAdjective(civ->adjective.c_str());
        return &*it;
    }
    return nullptr;
}

} // namespace

// Linux XP2 RVA 0x28e6f60
bool LeaderSetup::NO_BARBARIANS() const {
    if (auto* slot = add_global_player(game.config, rules, "CIVILIZATION_BARBARIAN", true)) {
        slot->SetAgendaTypeName(game.config.GetGameValues().no_barbarians ? "NO_BARBARIAN_TRIBES" : nullptr);
    }
    return true;
}

// Linux XP2 RVA 0x28e7840
bool LeaderSetup::FREE_CITIES() const {
    if (auto* slot = add_global_player(game.config, rules, "CIVILIZATION_FREE_CITIES", false)) {
        slot->SetLeaderTypeName("LEADER_FREE_CITIES");
        slot->SetAgendaTypeName(game.config.GetGameValues().no_free_cities ? "NO_FREE_CITIES" : nullptr);
    }
    return true;
}

// Linux XP2 RVA 0x29f8760
bool LeaderSetup::ResolveDependentValues() const {
    auto& config = game.config;
    config.start_year = config.GetStartYear();
    config.resolved_start_turn = config.GetStartTurn();
    for (auto& slot : config.slots) {
        if (slot.IsParticipant()) SetCivilizationDefaults(slot);
        if (!config.IsAnyMultiplayer()) slot.SetHandicapTypeID(config.handicap, config);
    }
    bool success = NO_BARBARIANS();
    success &= FREE_CITIES();
    success &= CITY_STATE_COUNT();
    config.UpdateMissingTeams();
    return success;
}

RandomResolution LeaderSetup::Resolution() const {
    return {
        [*this] {
            Pool pool;
            GetAllPossibleLeaders(pool);
            return pool;
        },
        [*this](Id id, GameCore::Configuration::Game::Instance& config, const Pool& pool) {
            if (&config != &game.config) throw std::logic_error("leader configuration mismatch");
            return ResolveRandomLeaderForPlayer(id, pool);
        },
        [*this](GameCore::Configuration::Game::Instance& config) {
            if (&config != &game.config) throw std::logic_error("city-state configuration mismatch");
            return RandomCityStates();
        }
    };
}

} // namespace Simulation::Initialization
