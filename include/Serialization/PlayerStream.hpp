#pragma once

#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI { struct ValueManager; }
namespace Simulation { struct PlayerCitiesStream; }
namespace Simulation::Research::Stream { struct CultureCatalog; }

namespace Simulation::Initialization {

// Each external call must consume or produce one complete native substream.
enum class PlayerPart {
    congress, cities, diplomacy, districts, names, culture, espionage, religion,
    resources, stats, techs, treasury, units, trade, great_people_points, influence,
    quests, wmds, improvements, governors, cultural_identity, heroes,
    control, influence_map, planning, city_manager, culture_ai, diplomatic, economic,
    governors_ai, grand_strategic, homeland, military, research, tactical, targets,
    behavior_trees, properties
};

struct TreasuryStream;
struct ResourcesStream;
struct DistrictStream;
struct PlayerDiplomacyStream;
struct PlayerUnitStream;
struct PlayerTradeStream;
}

namespace GameCore::Player { struct NameManager; }

namespace Simulation::Initialization {
struct PlayerReligionStream;
struct GreatPeoplePointsStream;
struct PlayerStatsStream;
struct PlayerGovernorStream;
struct CongressStream;
struct InfluenceStream;
struct PlayerQuestsStream;
struct PlayerImprovementsStream;
struct PlayerHeroesStream;
struct PlayerSpyStream;
struct PlayerPropertyStream;

// These borrow live state, including the player's goody counts. A roster can
// also be supplied before the player has an activation manager.
struct PlayerRecords {
    GameCore::Player::Instance::Formations& formations;
    using Goodies = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    Goodies& player_goodies;
    GameCore::Player::Bonuses& bonuses;
    const PlayerCitiesStream* cities = nullptr; // Otherwise delegated at PlayerPart::cities.
    const DistrictStream* district_stream = nullptr;
    const PlayerUnitStream* unit_stream = nullptr;
    GameCore::Player::NameManager* name_manager = nullptr;
    const ResourcesStream* resources_stream = nullptr;
    const TreasuryStream* treasury_stream = nullptr;
    const PlayerReligionStream* religion_stream = nullptr;
    const GreatPeoplePointsStream* great_people_points_stream = nullptr;
    const PlayerStatsStream* stats_stream = nullptr;
    const CongressStream* congress_stream = nullptr;
    const InfluenceStream* influence_stream = nullptr;
    const PlayerHeroesStream* heroes_stream = nullptr;
    const PlayerTradeStream* trade_stream = nullptr;
    const PlayerDiplomacyStream* diplomacy_stream = nullptr;
    const GameCore::Game::Techs* tech_rules = nullptr;
    const Research::Stream::CultureCatalog* culture_catalog = nullptr;
    const PlayerGovernorStream* governor_stream = nullptr;
    const PlayerSpyStream* spy_stream = nullptr;
    const PlayerQuestsStream* quests_stream = nullptr;
    const PlayerImprovementsStream* improvements_stream = nullptr;
    const PlayerPropertyStream* property_stream = nullptr;
    const GameCore::AI::ValueManager* wmd_definitions = nullptr;
    // Supply the stream context to serialize the player's live AI control.
    const GameCore::AI::ValueManager* control_definitions = nullptr;
    const GameCore::AI::ValueManager* city_ai_definitions = nullptr;
    const GameCore::AI::ValueManager* culture_ai_definitions = nullptr;
    const GameCore::AI::ValueManager* diplomatic_definitions = nullptr;
    const GameCore::AI::ValueManager* economic_definitions = nullptr; // Economic, Governors and Research
    const GameCore::AI::ValueManager* strategic_definitions = nullptr;
    // Bind both movement receivers on the player and restore Control first.
    const GameCore::AI::ValueManager* movement_definitions = nullptr;
    // Live tree manager after Control. Node and trigger hashes use the active repository.
    const GameCore::AI::ValueManager* tree_definitions = nullptr;
    // Player supplies the live influence map and planning manager before ReadPrefix.
    const GameCore::AI::ValueManager* planning_definitions = nullptr;
    const GameCore::AI::ValueManager* military_definitions = nullptr;
    // Bind the live Targets receiver and its district services before reading.
    const GameCore::AI::ValueManager* target_definitions = nullptr;
};

struct PlayerStream {
    const GameCore::Configuration::Game::Instance& config;
    CityOperations::ProductionHashes districts{};
    CityOperations::ProductionHashes projects{};
    std::function<void(GameCore::Player::Instance&)> initialize_influence_map{};

    using Definitions = std::span<const Hash>;
    Definitions goodies{}, units{}, features{}, continents{}, agendas{};
    Definitions promotion_classes{}, improvements{}, random_events{};
    std::function<void(GameCore::Player::Instance&, Id)> initialize_agenda{};
    using Writer = std::function<bool(PlayerPart, std::ostream&, const GameCore::Player::Instance&)>;
    using Reader = std::function<bool(PlayerPart, std::istream&, GameCore::Player::Instance&)>;

    [[nodiscard]] Hash DifficultyHash(Id) const;
    [[nodiscard]] Id DifficultyIndex(Hash) const;
    std::ostream& WriteDifficulty(std::ostream&, Id) const;
    std::istream& ReadDifficulty(std::istream&, Id&) const;
    static std::ostream& WriteBlocking(std::ostream&, Id);
    static std::istream& ReadBlocking(std::istream&, Id&);

    static std::ostream& WriteNode(std::ostream&, const GameCore::Pathfinder::ResultNode&);
    static std::istream& ReadNode(std::istream&, GameCore::Pathfinder::ResultNode&);
    static std::ostream& WritePath(std::ostream&, const std::vector<GameCore::Pathfinder::ResultNode>&);
    static std::istream& ReadPath(std::istream&, std::vector<GameCore::Pathfinder::ResultNode>&);
    static std::ostream& WriteFormation(std::ostream&, const GameCore::Formation::Instance&);
    static void LoadFormationArchive(Serialization::IStream&, GameCore::Formation::Instance&);
    static std::istream& ReadFormation(std::istream&, GameCore::Formation::Instance&);
    static std::ostream& WriteContainer(std::ostream&, const GameCore::Player::Instance::Formations&);
    static std::istream& ReadContainer(std::istream&, GameCore::Player::Instance::Formations&);
    static std::ostream& WriteFormations(std::ostream&, const GameCore::Player::Instance::Formations&);
    static std::istream& ReadFormations(std::istream&, GameCore::Player::Instance::Formations&);
    std::ostream& WriteGoodies(std::ostream&, const PlayerRecords::Goodies&) const;
    std::istream& ReadGoodies(std::istream&, PlayerRecords::Goodies&) const;
    static std::ostream& WriteBonuses(std::ostream&, const GameCore::Player::Bonuses&);
    static std::istream& ReadBonuses(std::istream&, GameCore::Player::Bonuses&);
    std::ostream& WriteEras(std::ostream&, const GameCore::Player::Instance&) const;
    std::istream& ReadEras(std::istream&, GameCore::Player::Instance&) const;
    static std::ostream& WriteChop(std::ostream&, const GameCore::Player::Instance::Chop&);
    std::istream& ReadChop(std::istream&, GameCore::Player::Instance::Chop&) const;
    std::ostream& WritePillage(std::ostream&, const GameCore::Player::Instance::Pillage&) const;
    std::istream& ReadPillage(std::istream&, GameCore::Player::Instance::Pillage&) const;

    std::ostream& WritePlayer(std::ostream&, const GameCore::Player::Instance&, const PlayerRecords&, const Writer&) const;
    std::istream& ReadPlayer(std::istream&, GameCore::Player::Instance&, PlayerRecords, const Reader&) const;
    std::ostream& WritePrefix(std::ostream&, const GameCore::Player::Instance&) const;
    Id ReadPrefix(std::istream&, GameCore::Player::Instance&) const;
};

} // namespace Simulation::Initialization
