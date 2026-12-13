#pragma once

#include "c6/city_operation_requests.hpp"
#include "c6/initialization.hpp"

namespace c6 { struct PlayerCitiesStream; }
namespace c6::research::stream { struct CultureCatalog; }
namespace c6::player_effects { struct Bonuses; }

namespace c6::initialization {

// Each component callback handles one native substream or a legacy initialization call.
// The excluded component at 0x2b4f16b remains entirely host-owned.
enum class PlayerPart {
    congress, cities, diplomacy, districts, names, culture, espionage, religion,
    resources, stats, techs, treasury, units, trade, great_people_points, influence,
    quests, excluded_component, improvements, governors, cultural_identity, heroes,
    control, influence_map, planning, city_manager, culture_ai, diplomatic, economic,
    governors_ai, grand_strategic, homeland, military, research, tactical, targets,
    behavior_trees, properties,
    // Legacy host calls. Only legacy_flavors has a serialized payload.
    reset_espionage, update_influence_map, legacy_flavors, initialize_city_manager
};

struct TreasuryStream;
struct ResourcesStream;
struct DistrictStream;
struct PlayerDiplomacyStream;
struct PlayerUnitStream;
struct PlayerTradeStream;
struct NameManager;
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

// These borrow live state, including GoodyHut::player_goodies. A roster can
// also be supplied before the player has an activation manager.
struct PlayerRecords {
    Player::Formations& formations;
    std::vector<Id>& player_goodies;
    player_effects::Bonuses& bonuses;
    const PlayerCitiesStream* cities = nullptr; // Otherwise delegated at PlayerPart::cities.
    const DistrictStream* district_stream = nullptr;
    const PlayerUnitStream* unit_stream = nullptr;
    NameManager* name_manager = nullptr;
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
    const research::GameTechs* tech_rules = nullptr;
    const research::stream::CultureCatalog* culture_catalog = nullptr;
    const PlayerGovernorStream* governor_stream = nullptr;
    const PlayerSpyStream* spy_stream = nullptr;
    const PlayerQuestsStream* quests_stream = nullptr;
    const PlayerImprovementsStream* improvements_stream = nullptr;
};

struct PlayerStream {
    const Configuration& config;
    city_operations::Types<ProductionKind::district> districts{};
    city_operations::Types<ProductionKind::project> projects{};
    std::function<void(Player&)> initialize_influence_map{};

    using Definitions = std::span<const Hash>;
    Definitions goodies{}, units{}, features{}, continents{}, agendas{};
    Definitions promotion_classes{}, improvements{}, random_events{};
    std::function<void(Player&, Id)> initialize_agenda{};
    using Writer = std::function<bool(PlayerPart, std::ostream&, const Player&)>;
    using Reader = std::function<bool(PlayerPart, std::istream&, Player&)>;

    [[nodiscard]] Hash DifficultyHash(Id) const;
    [[nodiscard]] Id DifficultyIndex(Hash) const;
    std::ostream& WriteDifficulty(std::ostream&, Id) const;
    std::istream& ReadDifficulty(std::istream&, Id&) const;
    static std::ostream& WriteBlocking(std::ostream&, Id);
    static std::istream& ReadBlocking(std::istream&, Id&);

    static std::ostream& WriteNode(std::ostream&, const skip_turn::PathNode&);
    static std::istream& ReadNode(std::istream&, skip_turn::PathNode&);
    static std::ostream& WritePath(std::ostream&, const std::vector<skip_turn::PathNode>&);
    static std::istream& ReadPath(std::istream&, std::vector<skip_turn::PathNode>&);
    static std::ostream& WriteFormation(std::ostream&, const movement::Formation&);
    static std::istream& ReadFormation(std::istream&, movement::Formation&);
    static std::ostream& WriteContainer(std::ostream&, const Player::Formations&);
    static std::istream& ReadContainer(std::istream&, Player::Formations&);
    static std::ostream& WriteFormations(std::ostream&, const Player::Formations&);
    static std::istream& ReadFormations(std::istream&, Player::Formations&);
    std::ostream& WriteGoodies(std::ostream&, const std::vector<Id>&) const;
    std::istream& ReadGoodies(std::istream&, std::vector<Id>&) const;
    static std::ostream& WriteBonuses(std::ostream&, const player_effects::Bonuses&);
    static std::istream& ReadBonuses(std::istream&, player_effects::Bonuses&);
    std::ostream& WriteEras(std::ostream&, const Player&) const;
    std::istream& ReadEras(std::istream&, Player&) const;
    static std::ostream& WriteChop(std::ostream&, const Player::Chop&);
    std::istream& ReadChop(std::istream&, Player::Chop&) const;
    std::ostream& WritePillage(std::ostream&, const Player::Pillage&) const;
    std::istream& ReadPillage(std::istream&, Player::Pillage&) const;

    static player_effects::Bonuses& AssignBonuses(player_effects::Bonuses&, const player_effects::Bonuses&);
    static std::istream& ReadVersionedBonuses(std::istream&, player_effects::Bonuses&, Id, Id,
                                              const player_effects::Bonuses&);
    static std::istream& ReadVersionedEspionage(std::istream&, const PlayerSpyStream&, Id, Id,
                                                const PlayerSpyStream&);
    using Values = std::vector<Id>;
    static std::istream& ReadVisibility(std::istream&, Values&, Id, Id, const Values&);
    std::istream& ReadPromotionClasses(std::istream&, Values&, Id, Id, const Values&) const;
    std::istream& ReadNavalDistricts(std::istream&, Values&, Id, Id, const Values&) const;
    std::istream& ReadProjects(std::istream&, Values&, Id, Id, const Values&) const;
    std::istream& ReadChops(std::istream&, std::vector<Player::Chop>&, Id, Id,
                            const std::vector<Player::Chop>&) const;
    std::istream& ReadPillages(std::istream&, std::vector<Player::Pillage>&, Id, Id,
                               const std::vector<Player::Pillage>&) const;
    static std::istream& ReadIntegers(std::istream&, Values&, Id, Id, const Values&);
    std::istream& ReadReplacements(std::istream&, Values&, Id, Id, const Values&) const;

    std::ostream& WritePlayer(std::ostream&, const Player&, const PlayerRecords&, const Writer&) const;
    std::istream& ReadPlayer(std::istream&, Player&, PlayerRecords, const Reader&) const;
    std::ostream& WritePrefix(std::ostream&, const Player&) const;
    Id ReadPrefix(std::istream&, Player&) const;
};

} // namespace c6::initialization
