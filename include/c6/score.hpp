#pragma once

#include "c6/plot_yield.hpp"
#include "c6/religion.hpp"
#include "c6/treasury.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace c6 { struct PlayerDistrictProduction; }

namespace c6::score {

using Int = std::int32_t;

// Independent definition flags. A line may have several flags set.
enum Source : std::uint32_t {
    buildings = 1, cities = 2, civics = 4, converted = 8,
    districts = 16, era_score = 32, gold_per_turn = 64, great_people = 128,
    pillage = 256, population = 512, religion = 1024,
    scenario1 = 4096, scenario2 = 8192, scenario3 = 16384,
    techs = 32768, trade = 65536, wonders = 131072
};

struct LineItem {
    std::uint32_t flags;
    float multiplier = 1;
    [[nodiscard]] bool IsBuildings() const;
    [[nodiscard]] bool IsCities() const;
    [[nodiscard]] bool IsCivics() const;
    [[nodiscard]] bool IsConverted() const;
    [[nodiscard]] bool IsDistricts() const;
    [[nodiscard]] bool IsEraScore() const;
    [[nodiscard]] bool IsGoldPerTurn() const;
    [[nodiscard]] bool IsGreatPeople() const;
    [[nodiscard]] float GetMultiplier() const;
    [[nodiscard]] bool IsPillage() const;
    [[nodiscard]] bool IsPopulation() const;
    [[nodiscard]] bool IsReligion() const;
    [[nodiscard]] bool IsScoringScenario1() const;
    [[nodiscard]] bool IsScoringScenario2() const;
    [[nodiscard]] bool IsScoringScenario3() const;
    [[nodiscard]] bool IsTechs() const;
    [[nodiscard]] bool IsTrade() const;
    [[nodiscard]] bool IsWonders() const;
};

struct Category {
    float multiplier;
    std::vector<LineItem> items{};
};

[[nodiscard]] std::span<const Category> StandardCategories();

struct PlayerScores {
    std::vector<Int> points;
    std::array<Int, 22> modifiers;

    PlayerScores();
    PlayerScores(const PlayerScores&);
    PlayerScores(PlayerScores&&) noexcept;
    PlayerScores& operator=(const PlayerScores&);
    PlayerScores& operator=(PlayerScores&&) noexcept;
    void Reset();
    [[nodiscard]] Int GetTotalScore() const;

#if 0 // XP2 scaffold
// GameCore::Game::Eras::PlayerScores
public:
    // XP2 declaration 0x299e170
    ~PlayerScores();
    // XP2 declaration 0x2994290
    String::Basic GetLogString() const;
    // XP2 declaration 0x29943c0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Eras {
    std::vector<PlayerScores> current{}, previous{};
    std::vector<Int> extra_per_pride_moment{}, minimum_for_extra{};
    std::function<void(Int player, Int delta)> report{}; // 0x788b7534
    std::function<bool(Int player)> is_human{};
    std::function<void(Int player, Int score_type)> quest_recorded{};

    [[nodiscard]] Int GetPlayerCurrentScore(Int player) const;
    [[nodiscard]] Int GetPlayerPreviousScore(Int player) const;
    void ChangeEraScore(Int player, Int delta, Int score_type);
    void ChangeExtraScorePerPrideMoment(Int player, Int delta);
    [[nodiscard]] Int GetExtraScorePerPrideMoment(Int player) const;
    void SetMinScoreForExtraEraScore(Int player, Int minimum);
    [[nodiscard]] Int GetMinScoreForExtraEraScore(Int player) const;
};

[[nodiscard]] Int GetNumPeopleReceived(const plot_yield::GreatPeople& people, Int player);

struct CityView {
    const City& city;
    const CityBuildings& buildings;
};

struct BuildingDefinition {
    bool wonder;
};

struct DistrictDefinition {
    bool requires_population;
};

struct District {
    Int type;
    bool complete;
    bool pillaged;
};

// A player's persistent scenario values and the live inputs to its statistics.
// Definitions are indexed by collection index. Keep all views alive for a query.
// Culture, tech and treasury pointers are required for lines using those managers.
struct Player {
    Int id = -1;
    bool major = true;
    std::span<const Category> categories = StandardCategories();
    std::span<const CityView> cities{};
    std::span<const BuildingDefinition> building_definitions{};
    std::span<const DistrictDefinition> district_definitions{};
    std::span<const Int> build_districts{}; // Player replacement table, empty for identity.
    std::span<const District> districts{};
    const plot_yield::GreatPeople* great_people = nullptr;
    const Eras* eras = nullptr;
    const civics::GameCulture* game_culture = nullptr;
    const civics::PlayerCulture* culture = nullptr;
    const research::PlayerTechs* techs = nullptr;
    const Treasury* treasury = nullptr;
    const TreasuryInputs* gold = nullptr;
    const religion::ReligionStats* faith = nullptr;
    std::span<const Int> beliefs{}; // Belief IDs on the founded religion.
    Int tiles_pillaged = 0;
    Int outgoing_route_capacity = 0;
    std::function<void(Int player)> report_capacity{}; // 0xa5423bfe
    Int scenario1 = 0, scenario2 = 0, scenario3 = 0;

    // When bound, use this player's definitions, replacements and occupied slots.
    const PlayerDistrictProduction* zoning = nullptr;
    [[nodiscard]] std::size_t DistrictDefinitionCount() const;
    [[nodiscard]] Int GetNumUniqueDistrictsAvailable(bool specialty) const;
    [[nodiscard]] Int GetAverageNumConstructableDistricts() const; // Q8
    [[nodiscard]] Int GetNumCities() const;
    [[nodiscard]] Int GetPopulation() const;
    [[nodiscard]] Int GetNumBuildings(Int type) const;
    [[nodiscard]] Int GetNumBuildingsCompleted() const;
    [[nodiscard]] Int GetNumWonders() const;
    [[nodiscard]] bool IsSpecialtyDistrict(Int type) const;
    [[nodiscard]] Int GetBuildDistrict(Int type) const;
    [[nodiscard]] Int GetNumDistrictsOfType(Int type, bool incomplete, bool replacements,
                                            bool pillaged) const;
    [[nodiscard]] Int GetNumDistrictsCompleted(bool specialty, bool replacements) const;
    [[nodiscard]] Int GetNumGreatPeopleEarned() const;
    [[nodiscard]] Int GetNumBeliefsInReligion() const;
    [[nodiscard]] const religion::ReligionData* GetReligionCreated() const;
    [[nodiscard]] Int GetNumtTilesPillaged() const;
    [[nodiscard]] Int GetOutgoingRouteCapacity() const;
    void ChangeOutgoingRouteCapacity(Int delta);
    [[nodiscard]] Int GetScoringScenario1() const;
    [[nodiscard]] Int GetScoringScenario2() const;
    [[nodiscard]] Int GetScoringScenario3() const;
    void ChangeScoringScenario1(Int delta);
    void ChangeScoringScenario2(Int delta);
    void ChangeScoringScenario3(Int delta);
};

struct Scoring {
    const Player& player;
    Int cached_turn;
    Int cached_score;

    explicit Scoring(const Player& owner);
    Int CalculateScore(Int turn, bool force);
    [[nodiscard]] Int GetScore(Int turn) const;
    [[nodiscard]] Int GetCategoryScore(std::size_t index) const;
    [[nodiscard]] Int GetRawScore(const LineItem& item) const;

#if 0 // XP2 scaffold
// GameCore::Player::Scoring
public:
    // XP2 declaration 0x2b7bf00
    ~Scoring();
#endif // XP2 scaffold
};

} // namespace c6::score
