#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/ResearchStream.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"

#include <algorithm>
#include <EASTL/sort.h>
#include <stdexcept>

namespace Simulation {
namespace {

using Int = std::int32_t;
using GameCore::Utilities::WeightedVector;

const Initialization::GrantPlayer& LiveUnits(const Research::BoostPlayer& player) {
    if (!player.unit_roster) throw std::logic_error("research boost requires the live unit roster");
    return *player.unit_roster;
}

Weighted::Roll GameplayRoll(GameCore::Random& gameplay) {
    return [&gameplay](std::uint16_t bound, const char*) { return gameplay.Get(bound); };
}

// The two builders use the same two passes, with different cost group limits.
// Resolve static links only in the second pass, after both ends have been assigned.
template<class Game, class Edit, class Draw>
void BuildGraph(Game& game, GameCore::Random& gameplay, std::size_t limit, Edit edit, Draw draw) {
    using IdList = decltype(game.iteration);
    using Id = typename IdList::value_type;
    using Node = typename decltype(game.nodes)::value_type;
    using Group = eastl::pair<GameCore::FixedPoint, IdList>;
    eastl::vector<Group> groups;
    for (std::size_t index = 0; index < game.definitions.size(); ++index) {
        const auto& definition = game.definitions[index];
        if (!definition.present) continue;
        GameCore::FixedPoint cost{definition.GetCost()};
        WeightedVector<GameCore::FixedPoint, 1> options;
        for (auto whole : definition.random_costs) {
            const GameCore::FixedPoint candidate{whole};
            // Linux XP2 RVA 0x2979910 0x2a2d780
            const auto matches = [candidate](const Group& group) { return candidate == group.first; };
            const auto it = eastl::find_if(groups.begin(), groups.end(), matches);
            if (it == groups.end() || it->second.size() < limit) options.push_back(candidate, 1);
        }
        if (options.size()) cost = Research::ChooseRandomCost(options, gameplay);
        const auto id = static_cast<Id>(index);
        const Node node{id, true, cost};
        game.nodes.push_back(node);
        game.iteration.push_back(id);

        // Linux XP2 RVA 0x2979920 0x2a2d790
        const auto matches = [cost](const Group& group) { return cost == group.first; };
        const auto it = eastl::find_if(groups.begin(), groups.end(), matches);
        if (it == groups.end()) groups.emplace_back(cost, IdList{id});
        else it->second.push_back(id);
    }

    // Linux XP2 RVA 0x2979df0 0x2a2dc60
    const auto cheaper = [](const Group& lhs, const Group& rhs) { return lhs.first < rhs.first; };
    eastl::sort(groups.begin(), groups.end(), cheaper);
    const IdList* previous = nullptr;
    for (const auto& group : groups) {
        const auto& ids = group.second;
        WeightedVector<Id, 1> pool;
        if (previous) {
            for (auto id : *previous) pool.push_back(id, 100);
        }
        previous = &ids;
        for (auto type : ids) {
            const auto id = static_cast<Int>(type);
            auto* node = (game.*edit)(id);
            const auto& definition = game.definitions[id];
            if (!node || !definition.present) continue;
            if (!definition.random_prereqs) {
                for (const auto* link : definition.prerequisites) {
                    if (!link) continue;
                    const auto* target = [&] {
                        if constexpr (std::is_same_v<Game, GameCore::Game::Techs>)
                            return link->GetPrereqTechReference();
                        else
                            return link->GetPrereqCivicReference();
                    }();
                    if (target && target->present)
                        node->AddPrereq(static_cast<Id>(target->GetCollectionIndex()));
                }
                continue;
            }
            if (!pool.size()) continue;
            // Float to Q8 truncates before Ceil, including for ratios below 1/256.
            const GameCore::FixedPoint ratio{static_cast<float>(pool.size()) / static_cast<float>(ids.size())};
            if (ratio <= GameCore::FixedPoint{0}) continue;
            const auto bound = static_cast<std::uint16_t>(ratio.Ceil());
            const auto count = std::min(pool.size(), gameplay.Get(bound) + 1);
            for (int i = 0; i < count; ++i) {
                const auto prerequisite = draw(pool, gameplay);
                node->AddPrereq(prerequisite);
                // Retain even an already selected entry for the entire group.
                for (int j = 0; j < pool.size(); ++j) {
                    if (pool.GetElement(j) != prerequisite) continue;
                    pool.SetWeight(j, 1);
                    break;
                }
            }
        }
    }
}

} // namespace

namespace Research {

// Linux XP2 RVA 0x297ad70
GameCore::FixedPoint ChooseRandomCost(const WeightedVector<GameCore::FixedPoint, 1>& costs, GameCore::Random& gameplay) {
    if (!costs.size()) throw std::invalid_argument("random cost pool is empty");
    return costs.ChooseAtRandom(GameplayRoll(gameplay), nullptr);
}

// Linux XP2 RVA 0x2a2e740
GameCore::TechTypes ChooseTechByWeight(const WeightedVector<GameCore::TechTypes, 1>& pool, GameCore::Random& gameplay) {
    return pool.ChooseByWeight(GameplayRoll(gameplay), nullptr);
}

// Linux XP2 RVA 0x297af80
GameCore::CivicTypes ChooseCivicByWeight(const WeightedVector<GameCore::CivicTypes, 1>& pool, GameCore::Random& gameplay) {
    return pool.ChooseByWeight(GameplayRoll(gameplay), nullptr);
}

// Linux XP2 RVA 0x2a2d730
bool Detail::MatchesPrereq(GameCore::TechTypes existing, GameCore::TechTypes id) { return existing == id; }

} // namespace Research
} // namespace Simulation

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2c580
void TechNode::AddPrereq(TechTypes id) {
    if (std::ranges::none_of(m_vPrereqs, [id](TechTypes ref) { return Simulation::Research::Detail::MatchesPrereq(ref, id); }))
        m_vPrereqs.push_back(id);
}

} // namespace GameCore::Game

namespace Simulation::Research {

// Linux XP2 RVA 0x2a2d760
bool Detail::MatchesEditableTech(const GameCore::Game::TechNode& node, TechId id) { return node.GetType() == GameCore::TechTypes{id}; }

} // namespace Simulation::Research

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2d460
TechNode* Techs::EditTechNode(Simulation::Research::TechId id) {
    if (id == Simulation::Research::no_tech) return nullptr;
    if (static_cast<std::uint32_t>(id) < nodes.size() && nodes[id].GetType() == TechTypes{id}) return &nodes[id];
    for (auto& node : nodes) if (Simulation::Research::Detail::MatchesEditableTech(node, id)) return &node;
    return nullptr;
}

// Linux XP2 RVA 0x2a2d150
Simulation::Int Techs::GetNumTechs() const {
    return static_cast<Simulation::Int>(definitions.size());
}

// Linux XP2 RVA 0x2a2c260
void Techs::ClearTechs() {
    nodes.clear();
    iteration.clear();
}

// Linux XP2 RVA 0x2a2c3f0
const Techs* Techs::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Techs*>(game.GetComponentByIndex(game.techs_index));
}

// Linux XP2 RVA 0x2a2c410
Techs* Techs::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Techs*>(game.EditComponentByIndex(game.techs_index));
}

// Linux XP2 RVA 0x2a2c430
void Techs::RegisterComponent(Simulation::Components::Game& game, const char* name, Simulation::Components::Factory create) {
    game.techs_index = game.RegisterComponent(name, std::move(create));
    game.techs_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2a2c4b0
std::unique_ptr<Techs> Techs::CreateComponent(GameCore::Random* gameplay, Simulation::Int speed_percent) {
    auto component = std::make_unique<Techs>(speed_percent);
    component->gameplay_ = gameplay;
    return component;
}

// Linux XP2 RVA 0x2a2c8b0
void Techs::Initialize(GameCore::Random* gameplay) {
    gameplay_ = gameplay;
    ClearTechs();
}

// Component adapters use the stream supplied by the factory.
void Techs::Initialize() { Initialize(gameplay_); }

void Techs::InitializeNewGame() {
    if (gameplay_) InitializeNewGame(*gameplay_);
    else ClearTechs();
}

// Linux XP2 RVA 0x2a2c8c0
void Techs::Uninitialize() { ClearTechs(); }

// Linux XP2 RVA 0x2a2d120
void Techs::InitializePostLoad() {
    if (iteration.empty() || nodes.empty()) InitializeNewGame();
}

} // namespace GameCore::Game

namespace Simulation::Research {

// Linux XP2 RVA 0x2a2e040
bool Detail::InvalidTechNode(const GameCore::Game::Techs& game, const GameCore::Game::TechNode& node) {
    return !game.FindTechnology(static_cast<unsigned>(node.GetType()));
}

// Linux XP2 RVA 0x2a2e100
bool Detail::InvalidIterationTech(const GameCore::Game::Techs& game, TechId id) {
    return !game.FindTechnology(id);
}

// Linux XP2 RVA 0x2a2e1c0
bool Detail::InvalidPrereq(const GameCore::Game::Techs& game, TechId id) {
    return !game.FindTechnology(id);
}

} // namespace Simulation::Research

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2c290
void Techs::ValidateTechs() {
    eastl::erase_if(nodes, [&](const TechNode& node) { return Simulation::Research::Detail::InvalidTechNode(*this, node); });
    eastl::erase_if(iteration, [&](TechTypes type) { return Simulation::Research::Detail::InvalidIterationTech(*this, static_cast<int>(type)); });
    for (auto& node : nodes)
        eastl::erase_if(node.m_vPrereqs, [&](TechTypes id) { return Simulation::Research::Detail::InvalidPrereq(*this, static_cast<int>(id)); });
}

} // namespace GameCore::Game

namespace Simulation::Research {

namespace Stream {
namespace {
using MessageStream::Read;
using MessageStream::Write;
constexpr Int current_version = 3;

void WriteList(std::ostream& out, const GameCore::Game::Techs& game, const auto& list) {
    Write(out, static_cast<std::uint32_t>(list.size()));
    for (auto id : list) WriteTechnology(out, game, static_cast<TechId>(id));
}

template<class List>
void ReadList(std::istream& in, const GameCore::Game::Techs& game, List& list) {
    list.clear();
    std::uint32_t count;
    Read(in, count);
    for (std::uint32_t i = 0; i < count; ++i) {
        TechId id;
        ReadTechnology(in, game, id);
        list.push_back(static_cast<typename List::value_type>(id));
    }
}
} // namespace

// Linux XP2 RVA 0x2016480
TechId HashToIndex(const GameCore::Game::Techs& game, std::uint32_t hash) {
    const auto* definition = game.FindTechnology(hash);
    return definition ? static_cast<TechId>(definition - game.definitions.data()) : no_tech;
}

// Linux XP2 RVA 0x20166e0
std::uint32_t IndexToHash(const GameCore::Game::Techs& game, TechId id) {
    const auto key = static_cast<std::uint32_t>(id);
    if (key < game.definitions.size()) {
        if (!game.definitions[key].present) throw std::invalid_argument("missing technology definition");
        return game.definitions[key].GetTypeHash();
    }
    return game.FindTechnology(key) ? key : UINT32_MAX;
}

// Linux XP2 RVA 0x200e200
void WriteIndexToHash(std::ostream& out, const GameCore::Game::Techs& game, TechId id) {
    Write(out, IndexToHash(game, id));
}

// Linux XP2 RVA 0x2d4eef0
std::ostream& WriteTechnology(std::ostream& out, const GameCore::Game::Techs& game, TechId id) {
    WriteIndexToHash(out, game, id);
    return out;
}

// Linux XP2 RVA 0x2d4ef20
std::istream& ReadTechnology(std::istream& in, const GameCore::Game::Techs& game, TechId& id) {
    std::uint32_t hash;
    Read(in, hash);
    id = HashToIndex(game, hash);
    return in;
}

// Linux XP2 RVA 0x2a2c0c0
std::ostream& WriteNode(std::ostream& out, const GameCore::Game::Techs& game, const GameCore::Game::TechNode& node) {
    Write(out, current_version);
    WriteTechnology(out, game, static_cast<TechId>(node.GetType()));
    Write(out, node.m_bActive);
    Write(out, node.m_xCost.raw);
    WriteList(out, game, node.m_vPrereqs);
    return out;
}

// Linux XP2 RVA 0x2a2c120
std::istream& ReadNode(std::istream& in, const GameCore::Game::Techs& game, GameCore::Game::TechNode& node) {
    Int version;
    Read(in, version);
    TechId id;
    ReadTechnology(in, game, id);
    node.m_eType = GameCore::TechTypes{id};
    if (version >= 2) Read(in, node.m_bActive);
    else node.m_bActive = true;
    if (version >= 3) Read(in, node.m_xCost.raw);
    else node.m_xCost = -1;
    ReadList(in, game, node.m_vPrereqs);
    return in;
}

// Linux XP2 RVA 0x2a2e1e0
std::ostream& WriteNodes(std::ostream& out, const GameCore::Game::Techs& game) {
    Write(out, static_cast<std::uint32_t>(game.nodes.size()));
    for (const auto& node : game.nodes) WriteNode(out, game, node);
    return out;
}

// Linux XP2 RVA 0x2a2e240
std::istream& ReadNodes(std::istream& in, GameCore::Game::Techs& game) {
    game.nodes.clear();
    std::uint32_t count;
    Read(in, count);
    for (std::uint32_t i = 0; i < count; ++i) ReadNode(in, game, game.nodes.emplace_back());
    return in;
}

// Linux XP2 RVA 0x2a2c1b0
std::ostream& WriteTechs(std::ostream& out, const GameCore::Game::Techs& game) {
    Write(out, current_version);
    WriteNodes(out, game);
    WriteList(out, game, game.GetActiveTechs());
    return out;
}

// Linux XP2 RVA 0x2a2c200
std::istream& ReadTechs(std::istream& in, GameCore::Game::Techs& game) {
    Int version;
    Read(in, version);
    game.ClearTechs();
    ReadNodes(in, game);
    ReadList(in, game, game.iteration);
    game.ValidateTechs();
    return in;
}

} // namespace Stream

} // namespace Simulation::Research

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2d110
void Techs::Reset() {
    ClearTechs();
}

// Linux XP2 RVA 0x2a2c8e0
void Techs::BuildTechs(GameCore::Random& gameplay, bool game_present) {
    ClearTechs();
    if (game_present) Simulation::BuildGraph(*this, gameplay, 7, &Techs::EditTechNode, Simulation::Research::ChooseTechByWeight);
}

// Linux XP2 RVA 0x2a2c8d0
void Techs::InitializeNewGame(GameCore::Random& gameplay, bool game_present) {
    BuildTechs(gameplay, game_present);
}

} // namespace GameCore::Game

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8a400
Techs::Techs(Instance* parent) : parent_(parent) {}

// Linux XP2 RVA 0x2b8a8a0
void Techs::Initialize(const GameCore::Game::Techs& game, Instance& player) {
    parent_ = &player;
    Reset(game);
    archive_id = player.IsParticipant()
        ? ComponentID{static_cast<std::int16_t>(GetPlayer().GetID()), 0x22, 0}.GetBits()
        : UINT32_MAX;
}

// Linux XP2 RVA 0x2b8a940
void Techs::Uninitialize() { archive_id = UINT32_MAX; }

// Linux XP2 RVA 0x2b8e280
const Instance& Techs::GetPlayer() const {
    if (!parent_) throw std::logic_error("technology manager has no player");
    return *parent_;
}

// Linux XP2 RVA 0x2b8e6a0
Instance& Techs::EditPlayer() {
    if (!parent_) throw std::logic_error("technology manager has no player");
    return *parent_;
}

// Linux XP2 RVA 0x2b8a280
void Techs::Reset(const GameCore::Game::Techs& game) {
    queue.clear();
    modified_boost = 0;
    overflow_q8 = 0;
    science_rate_change_q8 = 0;
    const auto count = game.GetNumTechs();
    acquired.assign(count, false);
    boost_triggered.assign(count, false);
    progress_q8.assign(count, 0);
    free_boosts_on_new_era = 0;
    repeated = 0;
    free_boost_wonder_era = 0;
}

} // namespace GameCore::Player

namespace GameCore::Game {

// Linux XP2 RVA 0x2977450
void CivicNode::AddPrereq(CivicTypes id) {
    if (std::ranges::find(m_vPrereqs, id) == m_vPrereqs.end()) m_vPrereqs.push_back(id);
}

// Linux XP2 RVA 0x29795b0
CivicNode* Culture::EditCivicNode(Simulation::Civics::CivicId id) {
    return const_cast<CivicNode*>(GetCivicNode(id));
}

// Linux XP2 RVA 0x29783c0
Simulation::Int Culture::GetNumCivics() const {
    return static_cast<Simulation::Int>(definitions.size());
}

// Linux XP2 RVA 0x2977130
void Culture::ClearCivics() {
    nodes.clear();
    iteration.clear();
}

} // namespace GameCore::Game

namespace Simulation::Civics {

// Linux XP2 RVA 0x297a1d0
bool Detail::InvalidCivicNode(const GameCore::Game::Culture& game, const GameCore::Game::CivicNode& node) {
    return !game.FindCivic(static_cast<unsigned>(node.GetType()));
}

// Linux XP2 RVA 0x297a290
bool Detail::InvalidIterationCivic(const GameCore::Game::Culture& game, CivicId id) {
    return !game.FindCivic(id);
}

// Linux XP2 RVA 0x297a350
bool Detail::InvalidCivicPrereq(const GameCore::Game::Culture& game, CivicId id) {
    return !game.FindCivic(id);
}

} // namespace Simulation::Civics

namespace GameCore::Game {

// Linux XP2 RVA 0x2977160
void Culture::ValidateCivics() {
    eastl::erase_if(nodes, [&](const CivicNode& node) { return Simulation::Civics::Detail::InvalidCivicNode(*this, node); });
    eastl::erase_if(iteration, [&](CivicTypes type) { return Simulation::Civics::Detail::InvalidIterationCivic(*this, static_cast<int>(type)); });
    for (auto& node : nodes)
        eastl::erase_if(node.m_vPrereqs, [&](CivicTypes id) { return Simulation::Civics::Detail::InvalidCivicPrereq(*this, static_cast<int>(id)); });
}

// Component factories bind the shared game state and collection lookups before initialization.
// Linux XP2 RVA 0x29778d0
void Culture::Initialize() {
    if (!works || !slot_index || !object_index)
        throw std::logic_error("culture initialization requires Great Works and both type registries");
    works->works.clear();
    auto& slots = works->slots.emplace();
    slots.art = slot_index(0x699389cb);
    slots.artifact = slot_index(0x6868a539);
    slots.cathedral = slot_index(0x6db6854c);
    slots.music = slot_index(0x2f6c7bc9);
    slots.palace = slot_index(0xc8609506);
    slots.relic = slot_index(0x8abfc848);
    slots.writing = slot_index(0x00b22be8);
    slots.hero = slot_index(0xd8878949);
    slots.product = slot_index(0x3e60d2de);
    auto& objects = works->objects.emplace();
    objects.sculpture = object_index(0x05afb7a8);
    objects.portrait = object_index(0x14aa6b96);
    objects.landscape = object_index(0x1e0e0bf4);
    objects.religious = object_index(0xaca72322);
    objects.artifact = object_index(0xc90f3f41);
    objects.writing = object_index(0xb6bb2d49);
    objects.music = object_index(0xb487a51f);
    objects.relic = object_index(0x1154169e);
    objects.hero = object_index(0x579bef89);
    objects.product = object_index(0x8869d47f);
}

// Linux XP2 RVA 0x2977a60
void Culture::Uninitialize() {
    if (works) works->works.clear();
    ClearCivics();
}

// Adapter for the registered component's gameplay stream.
void Culture::InitializeNewGame() {
    if (works) InitializeNewGame(works->gameplay);
    else ClearCivics();
}

// Linux XP2 RVA 0x29782e0
void Culture::InitializePostLoad() {
    if (iteration.empty() || nodes.empty()) InitializeNewGame();
}

// Linux XP2 RVA 0x2977a90
void Culture::Reset() {
    ClearCivics();
}

// Linux XP2 RVA 0x2977ab0
void Culture::BuildCivics(GameCore::Random& gameplay, bool game_present) {
    ClearCivics();
    if (game_present) Simulation::BuildGraph(*this, gameplay, 6, &Culture::EditCivicNode,
                                 Simulation::Research::ChooseCivicByWeight);
}

// Linux XP2 RVA 0x2977aa0
void Culture::InitializeNewGame(GameCore::Random& gameplay, bool game_present) {
    BuildCivics(gameplay, game_present);
}

} // namespace GameCore::Game

namespace GameCore::Boost {

// Linux XP2 RVA 0x283ea60
void Manager::RegisterComponent(Simulation::Components::Game& game, const char* name, Simulation::Components::Factory create) {
    game.boost_index = game.RegisterComponent(name, std::move(create));
    game.boost_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x283ea20
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.boost_index));
}

// Linux XP2 RVA 0x283ea40
Manager* Manager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.boost_index));
}

// Linux XP2 RVA 0x2849900
Manager::Manager() = default;

// Linux XP2 RVA 0x283eb70
const Simulation::Research::BoostWorld* Manager::GetParent() const { return parent; }

// Linux XP2 RVA 0x283eb80
Simulation::Research::BoostWorld* Manager::EditParent() { return parent; }

// Linux XP2 RVA 0x283eb90
void Manager::Initialize(Simulation::Research::BoostWorld* game) {
    if (!game) return;
    parent = game;
    handles.reserve(game->definitions.size() * 2);

    // Linux XP2 RVA 0x28417f0
    const auto keep = [this](Simulation::Research::BoostHandle handle) { handles.push_back(std::move(handle)); };
    auto& constructed = game->game_signals ? game->game_signals->building_constructed
                                           : signals.building_constructed;
    using enum Simulation::Research::BoostSignal;
    using Plot = Simulation::PlotYield::Plot;
    auto* live = game->game_signals;
    auto& built = live ? live->city_built : signals.city_built;
    auto& wars = live ? live->war_declared : signals.war_declared;
    auto& discovery = live ? live->find_new_continent : signals.continent_discovered;
    auto& enacted = live ? live->government_enacted : signals.government_enacted;
    auto& treasury = live ? live->player_treasury_changed : signals.player_treasury_changed;
    auto& turn_start = live ? live->player_turn_start : signals.player_turn_start;
    auto& token = live ? live->gave_influence_token : signals.gave_influence_token;
    const auto improvement = [&](auto callback) {
        if (live && game->build) {
            keep(live->improvement_constructed.Subscribe(
                [game, callback](const GameCore::Map::IInstance::Plot* plot, const GameCore::ImprovementInitializationParameters& params) {
                    if (plot) callback(game->build->yields.plots.at(plot->index), params.type, plot->index);
                }));
        } else {
            keep(signals.improvement_constructed.Subscribe(
                [callback](const Plot& plot, Simulation::Int type) { callback(plot, type, -1); }));
        }
    };
    const auto district = [&](auto callback) {
        if (live && game->build) {
            keep(live->district_constructed.Subscribe([game, callback](Simulation::DistrictWork* work, bool) {
                if (work) callback(Simulation::Research::BoostDistrict{work->GetOwner(game->build->yields),
                                                 work->state.type, false, work->plot});
            }));
        } else keep(signals.district_constructed.Subscribe(callback));
    };
    for (const auto& row : game->definitions) {
        const auto external = [&](Simulation::Research::BoostSignal signal) {
            if (game->subscribe) keep(game->subscribe(signal, row));
        };
        switch (row.kind) {
        case 0:
            keep(signals.players_met.Subscribe(
                // Linux XP2 RVA 0x28480a0
                [this, row](const Simulation::Research::BoostPlayer& first, const Simulation::Research::BoostPlayer& second) {
                    OnCivsMet(first, second, row);
                }));
            break;
        case 1:
            keep(signals.unit_encountered.Subscribe(
                // Linux XP2 RVA 0x2846060
                [this, row](Simulation::Int owner, Simulation::Int type) { OnEncounterUnit(owner, type, row); }));
            break;
        case 2:
            keep(signals.unit_created.Subscribe(
                // Linux XP2 RVA 0x2848fe0
                [this, row](const Simulation::Research::BoostUnit& unit) { OnUnitCreated(unit, row); }));
            break;
        case 3:
            keep(signals.unit_created.Subscribe(
                // Linux XP2 RVA 0x2848840
                [this, row](const Simulation::Research::BoostUnit& unit) { CheckForTwoUnitTypes(unit, row); }));
            break;
        case 4:
            keep(constructed.Subscribe(
                // Linux XP2 RVA 0x2845990
                [this, row](GameCore::City::Instance* city, Simulation::Int type, Simulation::Int, bool) {
                    if (city) OnBuildingConstructed(*city, type, row);
                }));
            break;
        case 5:
            keep(signals.combat.Subscribe(
                // Linux XP2 RVA 0x2847dd0
                [this, row](const Simulation::Research::BoostCombat& result) { CheckKillWith(result, row); }));
            break;
        case 6:
            keep(signals.camp_destroyed.Subscribe(
                // Linux XP2 RVA 0x28457a0
                [this, row](Simulation::Int type, const Simulation::Research::BoostUnit& unit) { OnCampDestroyed(type, unit, row); }));
            break;
        case 7:
            keep(built.Subscribe(
                // Linux XP2 RVA 0x2848e00
                [this, row](GameCore::City::Instance* city, bool copied) {
                    if (city) CheckCoastalCity(*city, copied, row);
                }));
            break;
        case 8:
            keep(signals.natural_wonder.Subscribe(
                // Linux XP2 RVA 0x2846170
                [this, row](Simulation::Int owner) { TriggerFromPlayer(owner, row); }));
            break;
        case 9:
            keep(signals.unit_created.Subscribe(
                // Linux XP2 RVA 0x2848930
                [this, row](const Simulation::Research::BoostUnit& unit) { OnUnitCreated(unit, row); }));
            break;
        case Simulation::Research::BoostRule::research_tech:
            keep(signals.technology.Subscribe(
                // Linux XP2 RVA 0x2848cf0
                [this, row](Simulation::Int owner, Simulation::Research::TechId id) { OnResearchedTech(owner, id, row); }));
            break;
        case 11:
            keep(signals.improvement_constructed.Subscribe(
                // Linux XP2 RVA 0x2847b00
                [game, row](const Plot& plot, Simulation::Int type) { game->improvement(plot, type, row); }));
            keep(signals.resource_revealed.Subscribe(
                // Linux XP2 RVA 0x2847bf0
                [this, row](const Simulation::Research::BoostPlayer& player, Simulation::Int resource, const Plot& plot) {
                    PlayerResourceCheck(player, resource, plot, row);
                }));
            break;
        case 12:
            improvement(
                // Linux XP2 RVA 0x2848750
                [this, row](const Plot& plot, Simulation::Int type, Simulation::Int) { CheckNumImprovements(plot, type, row); });
            break;
        case 13:
            keep(signals.players_met.Subscribe(
                // Linux XP2 RVA 0x2848280
                [this, row](const Simulation::Research::BoostPlayer& first, const Simulation::Research::BoostPlayer& second) {
                    CheckPercentCivsMetAndDistrict(first, &second, row);
                }));
            keep(signals.district_constructed.Subscribe(
                // Linux XP2 RVA 0x2848370
                [this, row](const Simulation::Research::BoostDistrict& district) {
                    if (auto player = FindPlayer(district.owner))
                        CheckPercentCivsMetAndDistrict(*player, nullptr, row);
                }));
            break;
        case 14:
            keep(treasury.Subscribe(
                // Linux XP2 RVA 0x28491c0
                [this, row](Simulation::Int owner, Simulation::Int) { CheckGoldProfit(owner, row); }));
            break;
        case 15:
            if (live) {
                keep(live->unit_created.Subscribe(
                    // Linux XP2 RVA 0x2846f80
                    [this, row](GameCore::Unit::Instance* unit, const GameCore::City::Instance*) {
                        if (unit) CheckGoldAndUnit(unit->GetOwner(), row);
                    }));
                keep(treasury.Subscribe(
                    // Linux XP2 RVA 0x2847080
                    [this, row](Simulation::Int owner, Simulation::Int) { CheckGoldAndUnit(owner, row); }));
            } else {
                external(unit_created);
                external(gold_changed);
            }
            break;
        case 16:
            keep(constructed.Subscribe(
                // Linux XP2 RVA 0x2846ad0
                [this, row](GameCore::City::Instance* city, Simulation::Int type, Simulation::Int, bool) {
                    if (city) CheckNumBuildings(*city, type, row);
                }));
            break;
        case 17:
            keep(signals.pillaged.Subscribe(
                // Linux XP2 RVA 0x2848a20
                [this, row](const Simulation::Research::BoostUnit& unit) { TriggerFromUnit(unit, row); }));
            break;
        case 18:
            keep(signals.repaired.Subscribe(
                // Linux XP2 RVA 0x2848c00
                [this, row](const Plot& plot, Simulation::Int) { TriggerFromPlot(plot, row); }));
            break;
        case 19:
            keep(signals.trade_route.Subscribe(
                // Linux XP2 RVA 0x2847fb0
                [this, row](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { CheckNumTradeRoutes(from, to, row); }));
            break;
        case 20:
            keep(signals.district_constructed.Subscribe(
                // Linux XP2 RVA 0x2846e90
                [this, row](const Simulation::Research::BoostDistrict& district) { CheckNumDistricts(district, row); }));
            break;
        case 21:
            keep(signals.improvement_constructed.Subscribe(
                // Linux XP2 RVA 0x2847170
                [game, row](const Plot& plot, Simulation::Int type) { game->improvement(plot, type, row); }));
            keep(signals.plot_acquired.Subscribe(
                // Linux XP2 RVA 0x2847260
                [game, row](const Plot& plot) { game->improvement(plot, plot.GetImprovementType(), row); }));
            keep(signals.repaired.Subscribe(
                // Linux XP2 RVA 0x2847370
                [game, row](const Plot& plot, Simulation::Int type) { game->improvement(plot, type, row); }));
            break;
        case 22:
            keep(signals.district_constructed.Subscribe(
                // Linux XP2 RVA 0x2848570
                [this, row](const Simulation::Research::BoostDistrict& district) { CheckNumCities(district, row); }));
            break;
        case 23: case 24:
            if (live) {
                keep(live->unit_promotion_earned.Subscribe(
                    // Linux XP2 RVA 0x2847ec0
                    // Linux XP2 RVA 0x2848480
                    [this, row](const GameCore::Unit::Instance* unit, Simulation::Int promotion) {
                        CheckUnitLevel(unit, promotion, row);
                    }));
            } else external(unit_promoted);
            break;
        case 25:
            keep(signals.conquered_city.Subscribe(
                // Linux XP2 RVA 0x2845890
                [this, row](Simulation::Int city_owner) { TriggerFromPlayer(city_owner, row); }));
            break;
        case 26: {
            // Linux XP2 RVA 0x2847640
            const auto policies = [this, row](Simulation::Int owner, Simulation::Int) {
                auto player = FindPlayer(owner);
                CheckNumPolicies(player ? &*player : nullptr, row);
            };
            keep(enacted.Subscribe(policies));
            if (live) {
                keep(live->policy_enacted.Subscribe(
                    // Linux XP2 RVA 0x2847730
                    [policies](const GameCore::Player::Instance* player, Simulation::Int type) {
                        if (player) policies(player->GetID(), type);
                    }));
            } else keep(signals.policy_enacted.Subscribe(policies));
            break;
        }
        case 27:
            keep(wars.Subscribe(
                // Linux XP2 RVA 0x2848b10
                [this, row](Simulation::Int a, Simulation::Int b, std::uint32_t war, bool) { OnDOW(a, b, war, row); }));
            break;
        case 28:
            keep(signals.unit_created.Subscribe(
                // Linux XP2 RVA 0x2847550
                [this, row](const Simulation::Research::BoostUnit& unit) { CheckNumLandUnits(unit, row); }));
            break;
        case 29:
            keep(signals.population_changed.Subscribe(
                // Linux XP2 RVA 0x2845f70
                [this, row](Simulation::Int owner, const Simulation::City& city, Simulation::Int change) {
                    OnCityPopulationChanged(owner, city, change, row);
                }));
            break;
        case 30:
            keep(signals.population_changed.Subscribe(
                // Linux XP2 RVA 0x28456b0
                [this, row](Simulation::Int owner, const Simulation::City& city, Simulation::Int change) {
                    OnCityPopulationChanged(owner, city, change, row);
                }));
            break;
        case 31:
            keep(constructed.Subscribe(
                // Linux XP2 RVA 0x2847a10
                [this, row](GameCore::City::Instance* city, Simulation::Int type, Simulation::Int, bool) {
                    if (city) CheckNumWonders(*city, type, row);
                }));
            break;
        case 32:
            keep(signals.pantheon.Subscribe(
                // Linux XP2 RVA 0x2845b90
                [this, row](Simulation::Int owner) { TriggerFromPlayer(owner, row); }));
            break;
        case 33:
            keep(signals.district_constructed.Subscribe(
                // Linux XP2 RVA 0x2847910
                [this, row](const Simulation::Research::BoostDistrict& district) { CheckUniqueSpecialtyDistricts(district.owner, row); }));
            break;
        case 34:
            keep(discovery.Subscribe(
                // Linux XP2 RVA 0x2845d90
                [this, row](Simulation::Int owner, Simulation::Int continent) { OnContinentDiscovered(owner, continent, row); }));
            break;
        case 35:
            keep(signals.players_met.Subscribe(
                // Linux XP2 RVA 0x2848190
                [this, row](const Simulation::Research::BoostPlayer& first, const Simulation::Research::BoostPlayer& second) {
                    CheckNumCityStatesMet(first, &second, row);
                }));
            break;
        case 36:
            keep(signals.religion.Subscribe(
                // Linux XP2 RVA 0x2846260
                [this, row](Simulation::Int owner) { TriggerFromPlayer(owner, row); }));
            break;
        case 37:
            keep(signals.combat.Subscribe(
                // Linux XP2 RVA 0x2848660
                [this, row](const Simulation::Research::BoostCombat& result) { CheckNumBarbKills(result, row); }));
            break;
        case 38:
            for (const auto& player : game->alive_majors) {
                if (row.requirement_set.empty() || !game->requirement_set) continue;
                auto set = game->requirement_set(player, row.requirement_set);
                if (!set) continue;
                auto unsubscribe = set->GetOnStateChanged().Subscribe(
                    // Linux XP2 RVA 0x28452b0
                    [this, row, &player, source = set.get()](const auto*, GameEffects::RequirementState,
                                                            GameEffects::RequirementState state) {
                        if (state == GameEffects::RequirementState::Met || state == GameEffects::RequirementState::AlwaysMet) {
                            TriggerBoost(row, &player);
                            RemoveRequirement(source);
                        }
                    });
                requirements.push_back({std::move(set), std::move(unsubscribe)});
            }
            break;
        case Simulation::Research::BoostRule::culturvate_civic:
            keep(signals.civic.Subscribe(
                // Linux XP2 RVA 0x2845c80
                [this, row](Simulation::Int owner, Simulation::Civics::CivicId id) { OnCulturvatedCivic(owner, id, row); }));
            break;
        case 40:
            if (live) {
                keep(live->policy_enacted.Subscribe(
                    // Linux XP2 RVA 0x2846710
                    [this, row](const GameCore::Player::Instance* player, Simulation::Int type) {
                        if (!player || type == -1) return;
                        const auto owner = FindPlayer(player->GetID());
                        OnPolicyEnacted(owner ? &*owner : nullptr, type, row);
                    }));
            } else external(policy_enacted);
            break;
        case 41:
            keep(constructed.Subscribe(
                // Linux XP2 RVA 0x2846440
                [this, row](GameCore::City::Instance* city, Simulation::Int type, Simulation::Int, bool) {
                    if (city) CheckBuildingMountain(*city, type, row);
                }));
            break;
        case 42:
            keep(constructed.Subscribe(
                // Linux XP2 RVA 0x2846800
                [this, row](GameCore::City::Instance* city, Simulation::Int type, Simulation::Int, bool) {
                    if (city) CheckWonderPastEra(*city, type, row);
                }));
            break;
        case 43:
            keep(signals.artifact_extracted.Subscribe(
                // Linux XP2 RVA 0x28455c0
                [this, row](const Simulation::Research::BoostUnit& unit) { OnArtifactExtracted(unit, row); }));
            break;
        case 44:
            keep(signals.alliance_declared.Subscribe(
                // Linux XP2 RVA 0x2846350
                [this, row](Simulation::Int a, Simulation::Int b) { OnAllianceDeclared(a, b, row); }));
            break;
        case 45:
            if (game->religions) {
                keep(game->religions->city_changed_religion.Subscribe(
                    // Linux XP2 RVA 0x2846bc0
                    [this, row](const GameCore::City::Religion*, Simulation::Int, Simulation::Int current) {
                        CheckNumCitiesFollowingYourReligion(current, row);
                    }));
            } else keep(signals.city_changed_religion.Subscribe(
                [this, row](Simulation::Int current) { CheckNumCitiesFollowingYourReligion(current, row); }));
            break;
        case 46:
            district(
                // Linux XP2 RVA 0x2846620
                [this, row](const Simulation::Research::BoostDistrict& site) { CheckDistrictMinAppeal(site, row); });
            break;
        case 47:
            keep(signals.unit_created.Subscribe(
                // Linux XP2 RVA 0x2846cb0
                [this, row](const Simulation::Research::BoostUnit& unit) { CheckNumCorps(unit, row); }));
            keep(signals.corps_formed.Subscribe(
                // Linux XP2 RVA 0x2846da0
                [this, row](const Simulation::Research::BoostUnit& unit) { CheckNumCorps(unit, row); }));
            break;
        case 48: break;
        case 49:
            keep(signals.combat.Subscribe(
                // Linux XP2 RVA 0x2847ce0
                [this, row](const Simulation::Research::BoostCombat& result) { CheckKillSpecificUnit(result, row); }));
            break;
        case 50:
            if (live) {
                keep(live->research_agreement_ended.Subscribe(
                    // Linux XP2 RVA 0x2846530
                    [this, row](const GameCore::Player::Instance* a, const GameCore::Player::Instance* b) {
                        OnResearchAgreement(a, b, row);
                    }));
            } else external(research_agreement);
            break;
        case 51:
            if (live) {
                keep(live->park_constructed.Subscribe(
                    // Linux XP2 RVA 0x2845aa0
                    [this, row](Simulation::Int owner, Simulation::PlotCoord) { TriggerFromPlayer(owner, row); }));
            } else keep(signals.national_park.Subscribe(
                [this, row](Simulation::Int owner) { TriggerFromPlayer(owner, row); }));
            break;
        case 52:
            keep(signals.building_themed.Subscribe(
                // Linux XP2 RVA 0x2847820
                [this, row](const GameCore::City::Instance& city, Simulation::Int type) {
                    CheckNumThemedBuildings(city, type, row);
                }));
            break;
        case 53:
            keep(wars.Subscribe(
                // Linux XP2 RVA 0x2845e80
                [this, row](Simulation::Int a, Simulation::Int b, std::uint32_t war, bool) { OnDOW(a, b, war, row); }));
            break;
        case 54:
            improvement(
                // Linux XP2 RVA 0x28453d0
                [this, game, row](const Plot& plot, Simulation::Int, Simulation::Int index) {
                    if (index == -1 && game->build) {
                        const auto& plots = game->build->yields.plots;
                        const auto it = std::ranges::find_if(plots, [&](const Plot& p) { return &p == &plot; });
                        if (it != plots.end()) index = static_cast<Simulation::Int>(it - plots.begin());
                    }
                    CheckAirbaseForeignContinent(index, row);
                });
            district(
                // Linux XP2 RVA 0x28454c0
                [this, row](const Simulation::Research::BoostDistrict& site) { CheckAirbaseForeignContinent(site.plot, row); });
            break;
        case 55:
            if (live) {
                keep(live->great_person_created.Subscribe(
                    // Linux XP2 RVA 0x2847460
                    [this, row](GameCore::Unit::Instance* unit, Simulation::Int, Simulation::Int, Simulation::Int) {
                        if (unit) CheckGreatPersonCount({unit->GetOwner(), unit->type}, row);
                    }));
            } else keep(signals.great_person_created.Subscribe(
                [this, row](const Simulation::Research::BoostUnit& unit) { CheckGreatPersonCount(unit, row); }));
            break;
        case 56:
            if (game->religions) {
                keep(game->religions->city_changed_religion.Subscribe(
                    // Linux XP2 RVA 0x28490d0
                    [this, row](const GameCore::City::Religion* city, Simulation::Int, Simulation::Int) {
                        if (city && city->parent) OnHaveMajorityReligion(city->parent->owner.id, row);
                    }));
            }
            break;
        case 57:
            keep(turn_start.Subscribe(
                // Linux XP2 RVA 0x28492b0
                [this, row](Simulation::Int owner) { CheckTurnNumber(owner, row); }));
            break;
        case 58:
            keep(turn_start.Subscribe(
                // Linux XP2 RVA 0x28493a0
                [this, row](Simulation::Int owner) { CheckResourceRevealed(owner, row); }));
            break;
        case 59:
            keep(token.Subscribe(
                // Linux XP2 RVA 0x2848ef0
                [this, row](Simulation::Int sender, Simulation::Int, Simulation::Int, Simulation::Int, bool) {
                    const auto player = FindPlayer(sender);
                    CheckNumCityStatesSuzerain(player ? &*player : nullptr, row);
                }));
            break;
        case 60:
            if (live) {
                keep(live->unit_created.Subscribe(
                    // Linux XP2 RVA 0x2849490
                    [this, row](GameCore::Unit::Instance* unit, const GameCore::City::Instance*) {
                        if (unit) CheckUnitAndImprovement(unit->GetOwner(), row);
                    }));
            } else keep(signals.unit_created.Subscribe(
                [this, row](const Simulation::Research::BoostUnit& unit) { CheckUnitAndImprovement(unit.owner, row); }));
            improvement(
                // Linux XP2 RVA 0x2849590
                [this, row](const Plot& plot, Simulation::Int, Simulation::Int) { CheckUnitAndImprovement(plot.GetOwner(), row); });
            break;
        case 61:
            keep(signals.unit_created.Subscribe(
                // Linux XP2 RVA 0x28468f0
                [this, row](const Simulation::Research::BoostUnit& unit) { CheckNumArmies(unit, row); }));
            keep(signals.army_formed.Subscribe(
                // Linux XP2 RVA 0x28469e0
                [this, row](const Simulation::Research::BoostUnit& unit) { CheckNumArmies(unit, row); }));
            break;
        case 62:
            keep(signals.alliance_declared.Subscribe(
                // Linux XP2 RVA 0x2849690
                [this, row](Simulation::Int a, Simulation::Int b) { HaveAllianceLevelNum(a, b, row); }));
            keep(signals.alliance_level_changed.Subscribe(
                // Linux XP2 RVA 0x28497b0
                [this, row](Simulation::Int a, Simulation::Int b) { HaveAllianceLevelNum(a, b, row); }));
            break;
        case 63:
            keep(enacted.Subscribe(
                // Linux XP2 RVA 0x28498d0
                [this, row](Simulation::Int owner, Simulation::Int government) {
                    const auto player = FindPlayer(owner);
                    CheckGovernmentTier(player ? &*player : nullptr, government, row);
                }));
            break;
        }
    }
}

// Linux XP2 RVA 0x2842120
void Manager::Uninitialize() {
    if (parent && parent->game_present) {
        for (const auto& listener : requirements) {
            if (listener.set) listener.unsubscribe();
        }
        requirements.clear();
        for (const auto& unsubscribe : handles) {
            if (unsubscribe) unsubscribe();
        }
    } else {
        signals = {};
    }
    handles.clear();
}

// Linux XP2 RVA 0x2842200
void Manager::Reset() {
    auto* game = EditParent();
    Uninitialize();
    Initialize(game);
}

// Linux XP2 RVA 0x2842230
void Manager::RemoveRequirement(const GameEffects::RequirementSets::SimpleRequirementSet* set) {
    // XP2 compares only the first entry before compacting null slots.
    if (set && !requirements.empty() && requirements.front().set.get() == set) {
        auto& first = requirements.front();
        first.unsubscribe();
        first.set.reset();
    }
    std::erase_if(requirements,
        // Linux XP2 RVA 0x28498f0
        [](const RequirementListener& listener) { return !listener.set; });
}

// Linux XP2 RVA 0x2842570
void Manager::TriggerBoost(const Simulation::Research::BoostRule& row, const Simulation::Research::BoostPlayer* player) const {
    if (!player || player->scratch || player->barbarian || !parent) return;
    if (row.technology != Simulation::Research::no_tech
        && !player->techs.HasBoostBeenTriggered(parent->techs, row.technology)
        && !player->techs.HasTech(parent->techs, row.technology)) {
        player->techs.TriggerBoost(parent->techs, row.technology, 0, player->effects);
    }
    if (row.civic != Simulation::Civics::no_civic
        && !player->culture.HasBoostBeenTriggered(parent->culture, row.civic)
        && !player->culture.HasCivic(parent->culture, row.civic)) {
        player->culture.TriggerBoost(parent->culture, row.civic);
    }
}

std::optional<Simulation::Research::BoostPlayer> Manager::FindPlayer(Simulation::Int owner) const {
    if (!parent || !parent->player) return std::nullopt;
    return parent->player(owner);
}

bool Manager::SameUnit(Simulation::Int first, Simulation::Int second) const {
    return parent && parent->same_or_replacement
        ? parent->same_or_replacement(first, second) : first == second;
}

} // namespace GameCore::Boost

namespace Simulation::Research {

namespace {
bool MatchesBuilding(const GameCore::City::Instance& city, Int reference, Int type) {
    const auto* buildings = city.queue.effects.buildings;
    if (!buildings || !buildings->player) return false;
    const auto build = buildings->player->GetBuildBuilding(reference);
    return build != -1 && build == type;
}
} // namespace

}

namespace GameCore::Boost {

// Linux XP2 RVA 0x2842da0
void Manager::CheckAirbaseForeignContinent(Simulation::Int index, const Simulation::Research::BoostRule& row) const {
    if (!parent || !parent->build || index < 0) return;
    const auto& build = *parent->build;
    const auto& plot = build.yields.plots.at(index);
    const Simulation::Int district = plot.GetDistrictType();
    Simulation::Int owner = plot.GetOwner();
    if (district == -1) {
        owner = build.game.plots.at(index).GetImprovementOwner();
        if (plot.GetImprovementType() == -1 || owner == -1) return;
    }
    const auto player = FindPlayer(owner);
    if (!player) return;
    if (district != -1) {
        if (static_cast<unsigned>(district) >= parent->district_air_slots.size() ||
            parent->district_air_slots[district] <= 0 ||
            plot.IsCity(build.yields.defs)) return;
    } else if (build.definitions.at(plot.GetImprovementType()).air_slots <= 0) return;
    const auto cities = build.game.players.find(owner);
    if (cities == build.game.players.end()) return;
    const Simulation::Int capital = cities->second.home_continent;
    if (district != -1 && capital == -1) return;
    if (capital != plot.GetContinentType()) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2842ed0
void Manager::CheckCoastalCity(const GameCore::City::Instance& city, bool copied, const Simulation::Research::BoostRule& row) const {
    if (copied || !parent || !parent->build) return;
    const auto player = FindPlayer(city.key.owner);
    const auto& cities = parent->build->game;
    const auto* plot = city.GetPlot(parent->build->yields.map);
    if (plot && cities.IsCoastalLand(*plot, -1)) TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2843160
void Manager::CheckGreatPersonCount(const Simulation::Research::BoostUnit& unit, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(unit.owner);
    if (player && player->stats && player->stats->score &&
        player->stats->score->GetNumGreatPeopleEarned() >= row.num_items) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843750
void Manager::CheckDistrictMinAppeal(const Simulation::Research::BoostDistrict& district, const Simulation::Research::BoostRule& row) const {
    if (row.district == -1 || !parent || !parent->build) return;
    const auto player = FindPlayer(district.owner);
    const auto& yields = parent->build->yields;
    if (!player || !yields.defs.AreSameOrReplacement(row.district, district.type)) return;
    const auto* plot = yields.map.GetPlot(district.plot);
    if (plot && yields.GetAppeal(*plot) >= row.num_items) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843940
void Manager::CheckNumImprovements(const Simulation::PlotYield::Plot& plot, Simulation::Int, const Simulation::Research::BoostRule& row) const {
    if (plot.GetOwner() == -1) return;
    const auto player = FindPlayer(plot.GetOwner());
    if (player && player->stats && parent->build &&
        player->stats->GetNumImprovedTiles(parent->build->yields, parent->barbarian_camp) >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x28440a0
void Manager::CheckNumCitiesFollowingYourReligion(Simulation::Int type, const Simulation::Research::BoostRule& row) const {
    if (!parent || !parent->religions) return;
    const auto* religion = parent->religions->GetReligion(type);
    if (!religion) return;
    const auto player = FindPlayer(religion->founder);
    const auto* score = player && player->stats ? player->stats->score : nullptr;
    if (score && score->faith && score->faith->GetNumCitiesFollowingReligion(true) >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2844300
void Manager::CheckUnitAndImprovement(Simulation::Int owner, const Simulation::Research::BoostRule& row) const {
    if (row.unit == -1 || row.improvement == -1 || owner == -1) return;
    const auto player = FindPlayer(owner);
    if (!player || !parent->build) return;
    const auto& units = Simulation::LiveUnits(*player);
    const Simulation::Int build = units.GetBuildUnit(row.unit);
    if (units.GetNumUnitsOfType(build) <= 0) return;
    const auto& yields = parent->build->yields;
    for (Simulation::Int x = 0; x < yields.map.GetGridWidth(); ++x) {
        for (Simulation::Int y = 0; y < yields.map.GetGridHeight(); ++y) {
            const auto& plot = yields.plots.at(yields.map.GetPlot(x, y)->index);
            if (plot.GetOwner() == owner && plot.GetImprovementType() == row.improvement &&
                (row.resource == -1 || row.resource == plot.resource)) TriggerBoost(row, &*player);
        }
    }
}

// Linux XP2 RVA 0x2844690
void Manager::OnDOW(Simulation::Int initiator, Simulation::Int target, std::uint32_t war, const Simulation::Research::BoostRule& row) const {
    if (row.kind == 53) {
        switch (war) {
        case 0xfb189687: case 0x01f4de45: case 0x1d3fe969: case 0x4396d725: case 0x73b8c966:
            return;
        }
        TriggerFromPlayer(initiator, row);
    } else if (row.kind == 27) {
        const auto first = FindPlayer(initiator);
        if (first && first->major) TriggerFromPlayer(target, row);
    }
}

// Linux XP2 RVA 0x2844750
void Manager::OnAllianceDeclared(Simulation::Int first, Simulation::Int second, const Simulation::Research::BoostRule& row) const {
    const auto a = FindPlayer(first);
    const auto b = FindPlayer(second);
    if (!a || !b || !a->major || !b->major) return;
    TriggerBoost(row, &*a);
    TriggerBoost(row, &*b);
}

// Linux XP2 RVA 0x2844ec0
void Manager::OnContinentDiscovered(Simulation::Int owner, Simulation::Int, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(owner);
    if (player && player->roster && player->roster->HasFoundAnyNewContinent()) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2844f00
void Manager::HaveAllianceLevelNum(Simulation::Int first, Simulation::Int second, const Simulation::Research::BoostRule& row) const {
    if (first == -1 || second == -1 || !parent || !parent->relations) return;
    const auto a = FindPlayer(first);
    const auto b = FindPlayer(second);
    const auto& relations = *parent->relations;
    const auto check = [&](Simulation::Int owner, const std::optional<Simulation::Research::BoostPlayer>& player) {
        if (!player) return;
        for (const auto& other : parent->alive_majors) {
            const Simulation::Int id = other.effects.player;
            const auto& diplomacy = relations.player(owner);
            if (diplomacy.GetAllianceLevelWithPlayer(id, relations) >= row.num_items &&
                diplomacy.HasAllied(id, relations)) TriggerBoost(row, &*player);
        }
    };
    check(first, a);
    check(second, b);
}

// Linux XP2 RVA 0x2845060
void Manager::CheckGovernmentTier(const Simulation::Research::BoostPlayer* player, Simulation::Int government, const Simulation::Research::BoostRule& row) const {
    if (!player || government == -1 || !row.government_tier_hash || !parent || !parent->policies) return;
    const auto& rules = *parent->policies;
    const auto index = rules.GetGovernmentIndex(government);
    if (index == -1) return;
    const auto tier = rules.governments.at(index).tier;
    if (static_cast<unsigned>(tier) < parent->government_tier_hashes.size() &&
        parent->government_tier_hashes[tier] == *row.government_tier_hash) TriggerBoost(row, player);
}

// Linux XP2 RVA 0x2843570
void Manager::CheckNumBuildings(const GameCore::City::Instance& city, Simulation::Int type, const Simulation::Research::BoostRule& row) const {
    if (row.building == -1) return;
    const auto player = FindPlayer(city.key.owner);
    if (!player || !Simulation::Research::MatchesBuilding(city, row.building, type)) return;
    if (player->stats && player->stats->GetNumBuildingsOfType(type) >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843620
void Manager::CheckBuildingMountain(const GameCore::City::Instance& city, Simulation::Int type, const Simulation::Research::BoostRule& row) const {
    if (row.building == -1) return;
    const auto player = FindPlayer(city.key.owner);
    if (!player || !Simulation::Research::MatchesBuilding(city, row.building, type)) return;
    const auto definitions = city.queue.effects.buildings->definitions;
    const auto* districts = city.queue.effects.districts;
    if (!districts || std::size_t(row.building) >= definitions.size()) return;
    const auto prereq = definitions[row.building].rules.prerequisite_district;
    const auto* district = districts->GetDistrict(districts->player.GetBuildDistrict(prereq), false);
    if (!district) return;
    const auto& world = districts->world;
    const auto location = district->GetLocation(world.map);
    for (Simulation::Int direction = 0; direction < 6; ++direction) {
        const auto* plot = world.map.GetAdjacentPlot(location, direction);
        if (plot && Simulation::Stats::IsMountain(world.plots.at(plot->index))) {
            TriggerBoost(row, &*player);
            return;
        }
    }
}

// Linux XP2 RVA 0x2843b50
void Manager::CheckNumThemedBuildings(const GameCore::City::Instance& city, Simulation::Int, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(city.key.owner);
    if (player && player->stats && player->stats->GetNumThemedBuildings() >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843c30
void Manager::CheckNumWonders(const GameCore::City::Instance& city, Simulation::Int, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(city.key.owner);
    if (player && player->stats && player->stats->score &&
        player->stats->score->GetNumWonders() >= row.num_items) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843c90
void Manager::CheckWonderPastEra(const GameCore::City::Instance& city, Simulation::Int type, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(city.key.owner);
    const auto* buildings = city.queue.effects.buildings;
    if (!player || !buildings || std::size_t(type) >= buildings->definitions.size()) return;
    const auto& building = buildings->definitions[type];
    Simulation::Int chronology = 0;
    if (building.civic != Simulation::Civics::no_civic) {
        const auto era = parent->culture.definitions.at(building.civic).era;
        chronology = parent->culture.eras.at(era).chronology;
    }
    if (building.technology != Simulation::Research::no_tech) {
        const auto era = parent->techs.definitions.at(building.technology).era;
        chronology = std::max(chronology, parent->techs.eras.at(era).chronology);
    }
    if (chronology >= row.num_items && building.rules.wonder) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x28444b0
void Manager::OnBuildingConstructed(const GameCore::City::Instance& city, Simulation::Int type, const Simulation::Research::BoostRule& row) const {
    if (row.building == -1) return;
    const auto owner = FindPlayer(city.key.owner);
    if (!owner || !Simulation::Research::MatchesBuilding(city, row.building, type)) return;
    const auto player = FindPlayer(city.key.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2842f40
void Manager::CheckForTwoUnitTypes(const Simulation::Research::BoostUnit& unit, const Simulation::Research::BoostRule& row) const {
    if (row.unit == -1 || row.unit2 == -1) return;
    const auto player = FindPlayer(unit.owner);
    if (!player) return;
    const auto& units = Simulation::LiveUnits(*player);
    // Both replacement lookups run, but XP2 counts the original types.
    (void)units.GetBuildUnit(row.unit);
    (void)units.GetBuildUnit(row.unit2);
    const Simulation::Int first = units.GetNumUnitsOfType(row.unit);
    const Simulation::Int second = units.GetNumUnitsOfType(row.unit2);
    if (first > 0 && second > 0) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x28431c0
void Manager::CheckKillSpecificUnit(const Simulation::Research::BoostCombat& result, const Simulation::Research::BoostRule& row) const {
    if (row.unit == -1 || !result.attacker) return;
    const auto player = FindPlayer(result.attacker->owner);
    if (result.defender && result.defender->dead && SameUnit(result.defender->type, row.unit))
        TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2843280
void Manager::CheckKillWith(const Simulation::Research::BoostCombat& result, const Simulation::Research::BoostRule& row) const {
    if (row.unit == -1) return;
    if (result.attacker && SameUnit(result.attacker->type, row.unit)) {
        const auto player = FindPlayer(result.attacker->owner);
        if ((result.defender && result.defender->dead) ||
            (result.defending_district && result.defending_district->max_damage)) {
            TriggerBoost(row, player ? &*player : nullptr);
            return;
        }
    }
    if (result.defender && SameUnit(result.defender->type, row.unit)) {
        const auto player = FindPlayer(result.defender->owner);
        if (result.attacker && result.attacker->dead)
            TriggerBoost(row, player ? &*player : nullptr);
    }
}

// Linux XP2 RVA 0x28433f0
void Manager::CheckNumBarbKills(const Simulation::Research::BoostCombat& result, const Simulation::Research::BoostRule& row) const {
    const auto credit = [&](const Simulation::Research::BoostUnit* killed, const Simulation::Research::BoostUnit* killer,
                            const Simulation::Research::BoostDistrict* district) {
        if (!killed || !killed->dead || !killed->barbarian || (!killer && !district)) return;
        const auto player = FindPlayer(killer ? killer->owner : district->owner);
        if (!player || !player->stats) return;
        player->stats->ChangeBarbariansKilled(1);
        if (player->stats->GetBarbariansKilled() >= row.num_items) TriggerBoost(row, &*player);
    };
    credit(result.attacker, result.defender, result.defending_district);
    credit(result.defender, result.attacker, result.attacking_district);
}

// Linux XP2 RVA 0x2843810
void Manager::CheckNumCities(const Simulation::Research::BoostDistrict& district, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(district.owner);
    if (player && player->stats && player->stats->score &&
        player->stats->score->GetNumCities() >= row.num_items) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843880
void Manager::CheckNumDistricts(const Simulation::Research::BoostDistrict& district, const Simulation::Research::BoostRule& row) const {
    if (row.district == -1) return;
    const auto player = FindPlayer(district.owner);
    if (!player || !player->stats || !player->stats->score) return;
    const auto& score = *player->stats->score;
    if (score.GetBuildDistrict(row.district) == district.type &&
        score.GetNumDistrictsOfType(district.type, false, true, true) >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x28439b0
void Manager::CheckNumLandUnits(const Simulation::Research::BoostUnit& unit, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(unit.owner);
    if (player && player->stats && player->stats->GetNumLandUnits() >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843a10
void Manager::CheckNumArmies(const Simulation::Research::BoostUnit& unit, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(unit.owner);
    if (!player || !player->stats) return;
    const auto army = static_cast<std::uint32_t>(player->stats->GetNumArmy());
    if (static_cast<Simulation::Int>(army + player->stats->GetNumArmada()) >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843a90
void Manager::CheckNumCorps(const Simulation::Research::BoostUnit& unit, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(unit.owner);
    if (player && player->stats && player->stats->GetNumCorps() >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843bb0
void Manager::CheckNumTradeRoutes(Simulation::WorkerCityID from, Simulation::WorkerCityID, const Simulation::Research::BoostRule& row) const {
    if (from.owner == -1 || !parent || !parent->trade ||
        parent->trade->CountOutgoingRoutes(from.owner) < row.num_items) return;
    const auto player = FindPlayer(from.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2843e10
void Manager::CheckPercentCivsMetAndDistrict(const Simulation::Research::BoostPlayer& first,
        const Simulation::Research::BoostPlayer* second, const Simulation::Research::BoostRule& row) const {
    const Simulation::Int alive = parent ? static_cast<Simulation::Int>(parent->alive_majors.size()) : 0;
    if (row.district == -1 || alive <= 0) return;
    const auto check = [&](const Simulation::Research::BoostPlayer& player) {
        const auto met = static_cast<std::uint32_t>(player.majors_met());
        if (static_cast<Simulation::Int>(met * 100u) / alive >= row.num_items && player.districts(row.district))
            TriggerBoost(row, &player);
    };
    check(first);
    if (second) check(*second);
}

// Linux XP2 RVA 0x2843f20
void Manager::CheckNumCityStatesMet(const Simulation::Research::BoostPlayer& first, const Simulation::Research::BoostPlayer* second,
                                         const Simulation::Research::BoostRule& row) const {
    if (!second) return;
    if (first.minors_met() >= row.num_items) TriggerBoost(row, &first);
    if (second->minors_met() >= row.num_items) TriggerBoost(row, second);
}

} // namespace GameCore::Boost

namespace Simulation::Research {

// Linux XP2 RVA 0x2b823d0
Int BoostPlayer::GetNumUniqueDistrictsCompleted(bool specialty) const {
    const auto& score = *stats->score;
    Int total = 0;
    for (std::size_t i = 0; i < score.DistrictDefinitionCount(); ++i) {
        const auto type = static_cast<Int>(i);
        if (specialty && !score.IsSpecialtyDistrict(type)) continue;
        if (score.GetNumDistrictsOfType(type, false, false, true) > 0) ++total;
    }
    return total;
}

}

namespace GameCore::Boost {

// Linux XP2 RVA 0x2844010
void Manager::CheckUniqueSpecialtyDistricts(Simulation::Int owner, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(owner);
    if (player && player->stats && player->stats->score &&
        player->GetNumUniqueDistrictsCompleted(true) >= row.num_items) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2844540
void Manager::OnCampDestroyed(Simulation::Int type, const Simulation::Research::BoostUnit& unit, const Simulation::Research::BoostRule& row) const {
    if (!parent || type != parent->barbarian_camp) return;
    const auto player = FindPlayer(unit.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x28445a0
void Manager::OnCityPopulationChanged(Simulation::Int owner, const Simulation::City& city, Simulation::Int, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(owner);
    Simulation::Int population = city.GetPopulation();
    if (row.kind == 29) {
        if (!player || !player->stats || !player->stats->score) return;
        population = player->stats->score->GetPopulation();
    }
    if (population >= row.num_items) TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844630
void Manager::OnCivsMet(const Simulation::Research::BoostPlayer& first, const Simulation::Research::BoostPlayer& second,
                              const Simulation::Research::BoostRule& row) const {
    if (!first.major || !second.major) return;
    TriggerBoost(row, &first);
    TriggerBoost(row, &second);
}

// Linux XP2 RVA 0x2844870
void Manager::OnEncounterUnit(Simulation::Int owner, Simulation::Int type, const Simulation::Research::BoostRule& row) const {
    if (row.unit == -1 || !SameUnit(row.unit, type)) return;
    const auto player = FindPlayer(owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844a40
void Manager::PlayerResourceCheck(const Simulation::Research::BoostPlayer& player, Simulation::Int resource,
        const Simulation::PlotYield::Plot& plot, const Simulation::Research::BoostRule& row) const {
    if (row.resource == -1 || row.improvement == -1 || row.kind != 11 ||
        plot.owner != player.effects.player || row.resource != resource) return;
    for (const Simulation::Int valid : row.valid_improvements) {
        if (valid == plot.GetImprovementType() && !plot.IsImprovementPillaged())
            TriggerBoost(row, &player);
    }
}

// Linux XP2 RVA 0x2844b60
void Manager::OnResearchedTech(Simulation::Int owner, Simulation::Research::TechId id, const Simulation::Research::BoostRule& row) const {
    if (row.boosting_tech == Simulation::Research::no_tech || row.boosting_tech != id) return;
    if (!parent || !parent->player) return;
    const auto player = parent->player(owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844bc0
void Manager::OnCulturvatedCivic(Simulation::Int owner, Simulation::Civics::CivicId id, const Simulation::Research::BoostRule& row) const {
    if (row.boosting_civic == Simulation::Civics::no_civic || row.boosting_civic != id) return;
    if (!parent || !parent->player) return;
    const auto player = parent->player(owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844ca0
void Manager::TriggerFromPlayer(Simulation::Int owner, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844cd0
void Manager::TriggerFromPlot(const Simulation::PlotYield::Plot& plot, const Simulation::Research::BoostRule& row) const {
    if (plot.owner == -1) return;
    const auto player = FindPlayer(plot.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844d20
void Manager::TriggerFromUnit(const Simulation::Research::BoostUnit& unit, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(unit.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844d50
void Manager::OnUnitCreated(const Simulation::Research::BoostUnit& unit, const Simulation::Research::BoostRule& row) const {
    if (row.unit == -1) return;
    const auto owner = FindPlayer(unit.owner);
    if (!owner) return;
    const auto& units = Simulation::LiveUnits(*owner);
    const Simulation::Int build = units.GetBuildUnit(row.unit);
    if (!SameUnit(row.unit, unit.type) || units.GetNumUnitsOfType(build) < row.num_items) return;
    const auto player = FindPlayer(unit.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844e40
void Manager::OnArtifactExtracted(const Simulation::Research::BoostUnit& unit, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(unit.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

void Manager::TechAcquired(Simulation::Int owner, Simulation::Research::TechId id) const {
    signals.technology.Emit(owner, id);
}

void Manager::CivicAcquired(Simulation::Int owner, Simulation::Civics::CivicId id) const {
    signals.civic.Emit(owner, id);
}

// XP2 pending 0x283eae0
GameCore::Boost::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x283eae0: push   rbp
    0x283eae1: push   r14
    0x283eae3: push   rbx
    0x283eae4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x283eae9: mov    ebp,eax
    0x283eaeb: lea    rdx,[rip+0x6e10bf]        # 2f1fbb1 <typeinfo name for GameCore::Boost::Manager::Initialize(GameCore::Game::IInstance*)::$_74+0x41>
    0x283eaf2: mov    edi,0x48
    0x283eaf7: mov    ecx,0x49
    0x283eafc: mov    r8d,0x33
    0x283eb02: xor    r9d,r9d
    0x283eb05: mov    esi,ebp
    0x283eb07: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x283eb0c: mov    rbx,rax
    0x283eb0f: xorps  xmm0,xmm0
    0x283eb12: movups XMMWORD PTR [rbx+0x30],xmm0
    0x283eb16: movups XMMWORD PTR [rbx+0x20],xmm0
    0x283eb1a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x283eb1e: movups XMMWORD PTR [rbx],xmm0
    0x283eb21: mov    QWORD PTR [rbx+0x40],0x0
    0x283eb29: mov    rdi,rbx
    0x283eb2c: call   1e1b010 <GameCore::Boost::Manager::Manager()@plt>
    0x283eb31: mov    rax,rbx
    0x283eb34: pop    rbx
    0x283eb35: pop    r14
    0x283eb37: pop    rbp
    0x283eb38: ret
    0x283eb39: mov    r14,rax
    0x283eb3c: lea    rdx,[rip+0x6e106e]        # 2f1fbb1 <typeinfo name for GameCore::Boost::Manager::Initialize(GameCore::Game::IInstance*)::$_74+0x41>
    0x283eb43: mov    ecx,0x49
    0x283eb48: mov    r8d,0x33
    0x283eb4e: xor    r9d,r9d
    0x283eb51: mov    rdi,rbx
    0x283eb54: mov    esi,ebp
    0x283eb56: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x283eb5b: mov    rdi,r14
    0x283eb5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x283eae0);
}

// XP2 pending 0x2842390
void Manager::PublishTelemetry(const GameCore::Player::Instance * player, const char * systemBoosted) {
    /* XP2 assembly
    0x2842390: push   rbp
    0x2842391: push   r15
    0x2842393: push   r14
    0x2842395: push   r12
    0x2842397: push   rbx
    0x2842398: sub    rsp,0x38f0
    0x284239f: mov    r14,rdx
    0x28423a2: mov    r12,rsi
    0x28423a5: lea    rbx,[rsp+0x8]
    0x28423aa: mov    esi,0x4
    0x28423af: mov    rdi,rbx
    0x28423b2: call   1e47800 <Telemetry::TagData::TagData(unsigned int)@plt>
    0x28423b7: lea    rsi,[rip+0x5f2f2a]        # 2e352e8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x2c8>
    0x28423be: mov    rdi,rbx
    0x28423c1: call   1e1db80 <Telemetry::TagData::SetTelemetryEventType(char const*)@plt>
    0x28423c6: lea    rsi,[rip+0x6dd859]        # 2f1fc26 <typeinfo name for GameCore::Boost::Manager::Initialize(GameCore::Game::IInstance*)::$_74+0xb6>
    0x28423cd: mov    rdi,rbx
    0x28423d0: call   1f3cf90 <Telemetry::TagData::SetTelemetryEventName(char const*)@plt>
    0x28423d5: call   1f11370 <Telemetry::GetSessionHash()@plt>
    0x28423da: lea    rsi,[rip+0x6ed7c0]        # 2f2fba1 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x281>
    0x28423e1: mov    rdi,rbx
    0x28423e4: mov    rdx,rax
    0x28423e7: call   1f586b0 <void Telemetry::TagData::Add<unsigned long>(char const*, unsigned long)@plt>
    0x28423ec: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x28423f1: mov    r15,rax
    0x28423f4: test   r15,r15
    0x28423f7: je     2842554
    0x28423fd: mov    rdi,r15
    0x2842400: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2842405: movsxd rdx,eax
    0x2842408: lea    rsi,[rip+0x5e80d2]        # 2e2a4e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2c1>
    0x284240f: lea    rbx,[rsp+0x8]
    0x2842414: mov    rdi,rbx
    0x2842417: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x284241c: mov    rdi,r12
    0x284241f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2842424: movsxd rdx,eax
    0x2842427: lea    rsi,[rip+0x6cae5f]        # 2f0d28d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x43d>
    0x284242e: mov    rdi,rbx
    0x2842431: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x2842436: mov    rdi,r12
    0x2842439: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x284243e: lea    rcx,[rip+0x6ed8fe]        # 2f2fd43 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x423>
    0x2842445: lea    rdx,[rip+0x6ed8c8]        # 2f2fd14 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x3f4>
    0x284244c: test   al,al
    0x284244e: cmovne rdx,rcx
    0x2842452: lea    rsi,[rip+0x661ca4]        # 2ea40fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe9cd>
    0x2842459: mov    rdi,rbx
    0x284245c: call   1f5c620 <void Telemetry::TagData::Add<char const*>(char const*, char const*)@plt>
    0x2842461: mov    rdi,r12
    0x2842464: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x2842469: mov    rbx,rax
    0x284246c: xor    esi,esi
    0x284246e: mov    rdi,rbx
    0x2842471: call   1fb8f28 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const@plt>
    0x2842476: test   rax,rax
    0x2842479: je     2842499
    0x284247b: xor    esi,esi
    0x284247d: mov    rdi,rbx
    0x2842480: call   1fb8f28 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const@plt>
    0x2842485: lea    rsi,[rip+0x6dd7a5]        # 2f1fc31 <typeinfo name for GameCore::Boost::Manager::Initialize(GameCore::Game::IInstance*)::$_74+0xc1>
    0x284248c: lea    rdi,[rsp+0x8]
    0x2842491: mov    rdx,rax
    0x2842494: call   1f5c620 <void Telemetry::TagData::Add<char const*>(char const*, char const*)@plt>
    0x2842499: mov    rdi,rbx
    0x284249c: call   1fb89a8 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeName() const@plt>
    0x28424a1: test   rax,rax
    0x28424a4: je     28424c2
    0x28424a6: mov    rdi,rbx
    0x28424a9: call   1fb89a8 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeName() const@plt>
    0x28424ae: lea    rsi,[rip+0x659886]        # 2e9bd3b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x660b>
    0x28424b5: lea    rdi,[rsp+0x8]
    0x28424ba: mov    rdx,rax
    0x28424bd: call   1f5c620 <void Telemetry::TagData::Add<char const*>(char const*, char const*)@plt>
    0x28424c2: mov    rdi,r12
    0x28424c5: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x28424ca: movsxd rdx,eax
    0x28424cd: lea    rsi,[rip+0x720364]        # 2f62838 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x258>
    0x28424d4: lea    rbx,[rsp+0x8]
    0x28424d9: mov    rdi,rbx
    0x28424dc: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x28424e1: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x28424e6: mov    rdi,rax
    0x28424e9: call   1f6d910 <GameCore::Configuration::Game::Instance::GetGameSpeedType() const@plt>
    0x28424ee: mov    edi,eax
    0x28424f0: call   1f07ef0 <GameCore::Types::GetIndex(GameCore::GameSpeedTypes)@plt>
    0x28424f5: mov    ebp,eax
    0x28424f7: call   1ef32a0 <GameCore::Definitions::GetGameSpeedDefinitions()@plt>
    0x28424fc: mov    rdi,rax
    0x28424ff: mov    esi,ebp
    0x2842501: call   1f139f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::At(unsigned int) const@plt>
    0x2842506: mov    rdi,rax
    0x2842509: call   1f7c7b0 <GameCore::Definition::GameSpeed::GetGameSpeedType() const@plt>
    0x284250e: lea    rsi,[rip+0x659a35]        # 2e9bf4a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x681a>
    0x2842515: mov    rdi,rbx
    0x2842518: mov    rdx,rax
    0x284251b: call   1f5c620 <void Telemetry::TagData::Add<char const*>(char const*, char const*)@plt>
    0x2842520: lea    rsi,[rip+0x5bf678]        # 2e01b9f <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x36f>
    0x2842527: mov    rdi,rbx
    0x284252a: mov    rdx,r14
    0x284252d: call   1f5c620 <void Telemetry::TagData::Add<char const*>(char const*, char const*)@plt>
    0x2842532: mov    rdi,r15
    0x2842535: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x284253a: movsxd rdx,eax
    0x284253d: lea    rsi,[rip+0x6b1156]        # 2ef369a <typeinfo name for GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u> >(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>))::{lambda(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)#1}+0xaa>
    0x2842544: mov    rdi,rbx
    0x2842547: call   1efc090 <void Telemetry::TagData::AddConfig<long>(char const*, long)@plt>
    0x284254c: mov    rdi,rbx
    0x284254f: call   1f75ba0 <Telemetry::PublishEvent(Telemetry::TagData&)@plt>
    0x2842554: add    rsp,0x38f0
    0x284255b: pop    rbx
    0x284255c: pop    r12
    0x284255e: pop    r14
    0x2842560: pop    r15
    0x2842562: pop    rbp
    0x2842563: ret
    */
    ::xp2::unimplemented(0x2842390);
}

// Linux XP2 RVA 0x2843050
void Manager::CheckGoldAndUnit(Simulation::Int owner, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(owner);
    if (!player) return;
    const auto& units = Simulation::LiveUnits(*player);
    if (FixedPointT<8>::AsInt(units.treasury.GetGoldBalance()) <= row.num_items) return;
    if (units.GetNumUnitsOfType(units.GetBuildUnit(row.unit)) > 0) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843100
void Manager::CheckGoldProfit(Simulation::Int owner, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(owner);
    if (player && player->unit_roster &&
        FixedPointT<8>::AsInt(player->unit_roster->treasury.GetLastIncome()) >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843af0
void Manager::CheckNumPolicies(const Simulation::Research::BoostPlayer* player, const Simulation::Research::BoostRule& row) const {
    if (player && player->unit_roster && player->unit_roster->policies.GetNumPolicySlots() >= row.num_items)
        TriggerBoost(row, player);
}

// Linux XP2 RVA 0x2843d60
void Manager::CheckUnitLevel(const GameCore::Unit::Instance* unit, Simulation::Int, const Simulation::Research::BoostRule& row) const {
    if (!unit) return;
    const auto owner = unit->GetOwner();
    const auto player = FindPlayer(owner);
    if (!player) return;
    const auto& roster = Simulation::LiveUnits(*player);
    auto* grants = roster.grants;
    if (!grants || !grants->experience) throw std::logic_error("unit level boost requires live experience");
    auto& current = grants->players.at(owner).units.at(unit->id);
    if (&current != unit || grants->GetExperience(current).GetLevel() < row.num_items) return;
    const auto domain = roster.movement.units.at(unit->id).GetDomain();
    if ((domain == 0 && row.kind == 24) || (domain == 2 && row.kind == 23))
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843fb0
void Manager::CheckNumCityStatesSuzerain(const Simulation::Research::BoostPlayer* player, const Simulation::Research::BoostRule& row) const {
    if (player && parent &&
        Simulation::Influence::CountTributaries(player->effects.player, parent->alive_suzerains) >= row.num_items)
        TriggerBoost(row, player);
}

// Linux XP2 RVA 0x2844070
void Manager::CheckNationalPark(Simulation::Int owner, Simulation::PlotCoord, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844120
void Manager::CheckTurnNumber(Simulation::Int owner, const Simulation::Research::BoostRule& row) const {
    if (parent && parent->game && parent->game->GetCurrentGameTurn() >= row.num_items)
        TriggerFromPlayer(owner, row);
}

// Linux XP2 RVA 0x2844180
void Manager::CheckResourceRevealed(Simulation::Int owner, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(owner);
    if (!player || !parent->game || !parent->game->map || !parent->visibility) return;
    const auto& map = *parent->game->map;
    const auto& visibility = *parent->visibility;
    const auto& view = visibility.GetVisibility(owner);
    Simulation::Int count = 0;
    for (Simulation::Int x = 0; x < map.GetGridWidth(); ++x) {
        for (Simulation::Int y = 0; y < map.GetGridHeight(); ++y) {
            const auto* plot = map.GetPlot(x, y);
            if (view.IsRevealed(x, y) &&
                visibility.GetRevealedResourceType(owner, plot->GetIndex(map)) == row.resource &&
                ++count >= row.num_items) {
                TriggerBoost(row, &*player);
                return;
            }
        }
    }
}

// Linux XP2 RVA 0x28447e0
void Manager::OnResearchAgreement(const GameCore::Player::Instance* first, const GameCore::Player::Instance* second,
                                       const Simulation::Research::BoostRule& row) const {
    if (!first || !second) return;
    const auto a = FindPlayer(first->GetID());
    const auto b = FindPlayer(second->GetID());
    if (!a || !b || !a->major || !b->major) return;
    TriggerBoost(row, &*a);
    TriggerBoost(row, &*b);
}

// Linux XP2 RVA 0x2844c20
void Manager::OnPolicyEnacted(const Simulation::Research::BoostPlayer* player, Simulation::Int policy, const Simulation::Research::BoostRule& row) const {
    if (!player || policy == -1 || !parent || !parent->policies) return;
    const auto& definitions = parent->policies->policies;
    if (static_cast<std::size_t>(policy) < definitions.size() && row.government_slot_type != -1 &&
        definitions[policy].type == row.government_slot_type) TriggerBoost(row, player);
}

// Linux XP2 RVA 0x2844e70
void Manager::OnHaveMajorityReligion(Simulation::Int owner, const Simulation::Research::BoostRule& row) const {
    const auto player = FindPlayer(owner);
    if (player && player->unit_roster && parent->religions &&
        player->unit_roster->religion.GetReligionInMajorityOfCities(*parent->religions) != Simulation::Religion::none)
        TriggerBoost(row, &*player);
}

// XP2 pending 0x2849d10
// XP2 pending 0x2849d40
void Manager::Destruct() {
    /* XP2 assembly
    0x2849d10: push   rbx
    0x2849d11: mov    rbx,rdi
    0x2849d14: mov    rax,QWORD PTR [rip+0x12cbebd]        # 3b15bd8 <vtable for GameCore::Boost::Manager+0x5a188>
    0x2849d1b: add    rax,0x10
    0x2849d1f: mov    QWORD PTR [rbx],rax
    0x2849d22: lea    rdi,[rbx+0x30]
    0x2849d26: call   1f1d340 <std::__1::__vector_base<std::__1::tuple<GameCore::Message::Handle, std::__1::shared_ptr<GameEffects::IRequirementSet> >, std::__1::allocator<std::__1::tuple<GameCore::Message::Handle, std::__1::shared_ptr<GameEffects::IRequirementSet> > > >::~__vector_base()@plt>
    0x2849d2b: lea    rdi,[rbx+0x18]
    0x2849d2f: call   1e769b0 <Types::Vector<GameCore::Message::Handle, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2849d34: mov    rdi,rbx
    0x2849d37: pop    rbx
    0x2849d38: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2849d40: push   rbx
    0x2849d41: mov    rbx,rdi
    0x2849d44: call   1efa320 <GameCore::Boost::Manager::~Manager()@plt>
    0x2849d49: mov    rdi,rbx
    0x2849d4c: pop    rbx
    0x2849d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2849d10);
}

void Manager::Initialize() { Initialize(parent); }

} // namespace GameCore::Boost
