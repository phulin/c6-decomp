#pragma once

#include "c6/auto_archive.hpp"
#include "c6/geometry.hpp"
#include "c6/growth.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace c6::civics { struct PlayerCulture; }

namespace c6::initialization { struct Player; struct Initializer; }
namespace c6::trade { struct Manager; struct CityTrade; struct Route; }

namespace c6::identity {

using Int = std::int32_t;
struct CulturalIdentity;
struct Context;

struct Rules {
    Int maximum = 100;
    Int radius = 10, great_work_radius = 10, wonder_radius = 10;
    Int pressure_base = 1, pressure_capital = 1, dominance_percent = 25;
    Int domestic_capital = 0, domestic_city = 0, foreign_capital = 0, foreign_city = 0;
    Int neutral_loyalty = 0, max_loyalty = 20;
    float neutral_ratio = 1, max_ratio = 3;
    Int capital_radius = 10, minimum_radius = 1, capital_max = 0, capital_min = 0;
    float excess_score_multiplier = 0;
    Int martial_law = 8, occupation_multiplier = 25, occupation_min = 0, occupation_max = 10;
    Int starvation = -4, matching_religion = 3, mismatching_religion = -3;
    Int per_token = 2, free_city = 10, city_state = 20;
    Int original_owner = 0, before_occupation = 0;
    std::array<std::optional<Int>, 7> happiness{-6, -6, -6, -3, std::nullopt, 3, 6};

    [[nodiscard]] Int GetHappinessIdentityPerTurnChange(Happiness) const;
};

struct Governor {
    const CulturalIdentity* assigned = nullptr;
    bool ignore_pressure = false;
    Int domestic = 0, foreign = 0, domestic_once = 0, foreign_once = 0;
};

// The player view supplies roster and map queries around the owned loyalty fields.
struct PlayerCulturalIdentity {
    PlayerCulturalIdentity();
    Int extra_capital_radius = 0, domestic_route_q8 = 0, martial_law_modifier = 0;
    Int combat_foreign = 0, combat_local = 0, combat_golden = 0;
    Int pillage_foreign = 0, pillage_local = 0, skip_free_city = 0;
    Int foreign_work_q8 = 0, domestic_work_q8 = 0;
    Int foreign_wonder_q8 = 0, domestic_wonder_q8 = 0, loyal_coast = 0;
    const initialization::Player* parent = nullptr;
    std::uint64_t archive_id = UINT32_MAX;
};

struct Player : PlayerCulturalIdentity {
    Int id = -1;
    bool major = true, minor = false, free_cities = false;
    Int home_continent = -1, cultural_ally = -1;
    std::vector<Int> met{}, teammates{};
    const civics::PlayerCulture* culture = nullptr;
    std::vector<Governor> governors{};
    const CulturalIdentity* capital = nullptr;
    Int excess_score = 0;
    Int founded_religion = -1, most_tokens = 0;
    std::optional<float> free_city_factor{};  // Difficulty property 0xdaee0b65.
    Int extra_starting_population_off_continent = 0;

    void Initialize(const initialization::Player&);
    void Reset();
    void Uninitialize();
    [[nodiscard]] const initialization::Player& GetPlayer() const;
    void ChangeExtraCapitalPressureRadius(Int delta);
    [[nodiscard]] Int GetIdentityPerTurnForDomesticTradeRouteOrigin() const;
    void ChangeIdentityPerTurnForTradeRouteOrigin(Int delta_q8);
    [[nodiscard]] Int GetMartialLawModifier() const;
    void ChangeMartialLawModifier(Int delta);
    [[nodiscard]] Int GetPostCombatLocalLoyalty() const;
    void ChangePostCombatLocalLoyalty(Int delta);
    [[nodiscard]] Int GetPostCombatForeignLoyalty() const;
    void ChangePostCombatForeignLoyalty(Int delta);
    [[nodiscard]] Int GetAdditionalGoldenAgePostCombatLoyalty() const;
    void ChangeAdditionalGoldenAgePostCombatLoyalty(Int delta);
    [[nodiscard]] Int GetPostPillageLocalLoyalty() const;
    void ChangePostPillageLocalLoyalty(Int delta);
    [[nodiscard]] Int GetPostPillageForeignLoyalty() const;
    void ChangePostPillageForeignLoyalty(Int delta);
    [[nodiscard]] bool GetSkipFreeCityStep() const;
    void ChangeGetSkipFreeCityStep(Int delta);
    [[nodiscard]] Int GetDomesticIdentityPerTurnFromNearbyGreatWorks() const;
    void ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(Int delta_q8);
    [[nodiscard]] Int GetForeignIdentityPerTurnFromNearbyGreatWorks() const;
    void ChangeForeignIdentityPerTurnFromNearbyGreatWorks(Int delta_q8);
    [[nodiscard]] Int GetDomesticIdentityPerTurnFromNearbyWonders() const;
    void ChangeDomesticIdentityPerTurnFromNearbyWonders(Int delta_q8);
    [[nodiscard]] Int GetForeignIdentityPerTurnFromNearbyWonders() const;
    void ChangeForeignIdentityPerTurnFromNearbyWonders(Int delta_q8);
    [[nodiscard]] bool IsAlwaysLoyalCoastalHomeContinent() const;
    void ChangeAlwaysLoyalCoastalHomeContinentCount(Int delta);
    [[nodiscard]] Int GetCapitalPressureRadius(const Rules&) const;
    [[nodiscard]] Int GetCivWideLoyaltyPerCivilian(const Rules&, bool has_parent = true) const;

#if 0 // XP2 scaffold
// GameCore::Player::CulturalIdentity
public:
    // XP2 declaration 0x2b341e0
    ~Player();
    // XP2 declaration 0x2a6c060
    AutoVariableString toString() const;
    // No separate body
    GameCore::Player::Instance & EditPlayer();
#endif // XP2 scaffold
};

struct Context {
    // Borrowed collections in manager order. Include the activated city.
    const Map* map = nullptr;
    std::span<const Player> alive{};
    std::span<const CulturalIdentity* const> cities{};
    Rules rules{};
    Economic economic{100};
    // Without these world queries, assume no starvation and content citizens.
    std::function<Int(const CulturalIdentity&)> food_yield_q8{}, amenities{};
    std::function<Int(Int loyalty_q8)> loyalty_level = CityGrowth::GetLoyaltyLevel;
    std::function<void(const CulturalIdentity&)> signal{};
    std::function<void(const CulturalIdentity&, std::uint32_t, std::optional<Int>)> event{};
    std::function<void(const CulturalIdentity&, std::uint32_t)> notify{};
    // Plot queries default to the city owner and continent on occupied plots.
    std::function<Int(PlotCoord)> plot_owner{}, continent{};
    Int starting_capital_population = 0, starting_other_population = 0;

    // An allocated owner may receive a city before its revival signal.
    // Keep these identities out of living-player iteration and find().
    std::span<const Player> inactive{};
    const trade::Manager* routes = nullptr;
    std::function<bool(PlotCoord)> coastal_land{};
    [[nodiscard]] const Player* find(Int id) const;
    [[nodiscard]] const Player& player(Int id) const;
    [[nodiscard]] const CulturalIdentity* at(PlotCoord location) const;
};

struct Presence {
    Int player, amount_q8;
    bool rejected;
};

struct CityIdentityPressure {
    const CulturalIdentity* source;
    Int ownership_q8 = 0, population_q8 = 0, age_q8 = 0, modifiers_q8 = 0;

    CityIdentityPressure(const CulturalIdentity* city) : source(city) {}
    CityIdentityPressure(const CityIdentityPressure&);
    CityIdentityPressure(CityIdentityPressure&&) noexcept;
    CityIdentityPressure& operator=(const CityIdentityPressure&) = default;
    CityIdentityPressure& operator=(CityIdentityPressure&&) = default;
    [[nodiscard]] Int GetIdentityPressureTotal() const;

#if 0 // XP2 scaffold
// GameCore::City::CityIdentityPressure
public:
    // XP2 declaration 0x287ec60
    CityIdentityPressure();
    // XP2 declaration 0x287eec0
    GameCore::City::CityIdentityPressure & operator=(const GameCore::City::CityIdentityPressure &);
    // XP2 declaration 0x287f070
    GameCore::City::CityIdentityPressure & operator=(GameCore::City::CityIdentityPressure &&);
#endif // XP2 scaffold
};

struct NearbyPressure {
    const CulturalIdentity* source;
    Int player, amount_q8;
};
using Nearby = std::vector<NearbyPressure>;

struct PressureQuery {
    const Context& world;
    Int owner;
    PlotCoord location;
    Int liberator = -1;
    bool assume_owner = false;

    [[nodiscard]] bool CanIgnoreIdentityPressureFromPlayer(Int source) const;
    void VisitPlot(const Map::Plot*, Int& domestic_q8, Int& foreign_q8,
        std::vector<CityIdentityPressure>* details) const;
    [[nodiscard]] Int GetLoyaltyPerTurnFromIdentityPressureRatio(
        std::vector<CityIdentityPressure>* details = nullptr, bool raw = false) const;
};

struct District {
    bool defensible, garrisoned;
};

enum class Trend : Int { steady = 0, falling = 1, rising = 2 };

struct CulturalIdentityState {
    const City& city;
    Int owner;
    PlotCoord location;
    Int original_owner = -1, owner_before_occupation = -1, liberator = -1;
    bool capital = false, occupied = false, city_state = false, coastal = false;
    Int continent = -1;
    std::vector<District> districts{};
    Int grievances = 0;
    std::vector<Int> outgoing_destinations{};
    std::optional<Int> assigned_governor_pressure{};
    Int majority_religion = -1, great_works = 0, wonders = 0, citizens_per_work = 0;
    std::optional<float> project_per_citizen{};

    Int loyalty_q8 = 100 * 256, last_change_q8 = 0;
    std::vector<Presence> accumulated{};
    Int age_q8 = 0, pressure_modifier_q8 = 0, transfer_player = -1;
    Int always_loyal = 0, per_turn_q8 = 0, cached_level = -1, extra_citizen_q8 = 0;
    Trend trend = Trend::steady;
    Int turns = -1;
    const trade::CityTrade* trade_city = nullptr;

    Int governor_domestic_q8 = 0, governor_foreign_q8 = 0;
    Int last_loss_notification = INT32_MIN, martial_law_target = -1;
    // Standalone pressure calculations use citizens_per_work until bound to a city.
    Int* culture_citizens_per_work = nullptr;

};

struct CulturalIdentity : CulturalIdentityState {
    AutoArchive archive;
    CulturalIdentity(const City&, Int owner, PlotCoord, Int original = -1, Int previous = -1,
                     Int liberated_by = -1, Int starting_loyalty = 100, ArchiveSync* = nullptr);
    CulturalIdentity(const CulturalIdentity&);
    ~CulturalIdentity();
    void BindArchive(ArchiveSync*);
    [[nodiscard]] const City& GetCity() const;
    void Initialize(Int starting_loyalty);
    void Uninitialize();
    [[nodiscard]] Int GetMartialLawTarget() const;
    [[nodiscard]] bool IsMartialLaw() const;
    void BeginMartialLaw(const initialization::Initializer&, Int previous);
    void EndMartialLaw();
    [[nodiscard]] static Int CalculateIdentityPerTurnAtLocation(const Context&, Int owner, Int source, PlotCoord);
    [[nodiscard]] static Int CalculateLoyaltyPerTurnAtPlot(const Context&, Int owner, PlotCoord, bool assume_owner);
    [[nodiscard]] static bool MatchesAccumulation(Int player, const Presence&);
    [[nodiscard]] static bool MatchesRejectionQuery(Int player, const Presence&);
    [[nodiscard]] static bool MatchesRejectionUpdate(Int player, const Presence&);

    void VisitOutgoingRoute(const trade::Route&, Int rate_q8, Int& total_q8) const;
    [[nodiscard]] Int GetLoyaltyFromGreatWorksCitizen() const;
    void ChangeLoyaltyFromGreatWorksCitizen(Int delta);

    [[nodiscard]] Int GetLoyalty() const;
    [[nodiscard]] Int GetLastLoyaltyChnage() const;
    [[nodiscard]] Int GetTransferPlayer() const;
    [[nodiscard]] Int GetExtraIdentityPerTurnPerCitizen() const;
    void ChangeExtraIdentityPerTurnPerCitizen(Int delta_q8);
    [[nodiscard]] Int GetIdentityPerTurnFromModifiers() const;
    void ChangeIdentityPerTurnFromModifiers(const Context&, Int delta_q8);
    [[nodiscard]] Int GetIdentityPressureFromAges(Int target) const;
    void ChangeIdentityPressureFromAges(Int delta_q8);
    [[nodiscard]] Int GetIdentityPressureFromModifiers(Int target) const;
    void ChangeIdentityPressureFromModifiers(Int delta_q8);

    [[nodiscard]] Int GetIdentityPressureFromOwnership(const Rules&, Int target) const;
    [[nodiscard]] Int GetIdentityPerTurnPerCitizen(const Context&) const;
    [[nodiscard]] Int GetIdentityPressureFromPopulation(const Context&, PlotCoord target) const;
    [[nodiscard]] Int GetIdentityPerTurnFromOwnership(const Context&) const;
    [[nodiscard]] Int GetIdentityPerTurnFromMartialLaw(const Context&) const;
    [[nodiscard]] Int GetIdentityPerTurnFromOccupation(const Context&) const;
    [[nodiscard]] Int GetIdentityPerTurnFromStarvation(const Context&) const;
    [[nodiscard]] Int GetIdentityPerTurnFromTradeRoutes(const Context&) const;
    [[nodiscard]] Int GetIdentityPerTurnFromGovernor() const;
    [[nodiscard]] Int GetIdentityPerTurnFromHappiness(const Context&) const;
    [[nodiscard]] Int GetIdentityPerTurnFromReligion(const Context&) const;
    [[nodiscard]] Int GetIdentityPerTurnFromInfluenceTokens(const Context&) const;
    [[nodiscard]] Int GetIdentityPerTurnFromFreeCities(const Context&) const;
    [[nodiscard]] Int GetIdentityPerTurnFromCityStates(const Context&) const;
    [[nodiscard]] Int GetIdentityPerTurnFromOriginalOwnership(const Context&) const;
    [[nodiscard]] Int GetIdentityPerTurnFromOwnershipBeforeOccupation(const Context&) const;
    [[nodiscard]] Int GetIdentityPerTurnFromCapitalRadius(const Context&, Int source) const;

    // source == -1 enumerates all living players.
    Int GetIdentityPerTurnFromNearbyGovernors(const Context&, Int source, Nearby* = nullptr) const;
    Int GetIdentityPerTurnFromNearbyGreatWorks(const Context&, Int source, Nearby* = nullptr) const;
    Int GetIdentityPerTurnFromNearbyWonders(const Context&, Int source, Nearby* = nullptr) const;
    Int GovernorPressure(const Context&, const Player&, Nearby*) const;
    Int GreatWorkPressure(const Context&, const Player&, Nearby*) const;
    Int WonderPressure(const Context&, const Player&, Nearby*) const;

    [[nodiscard]] bool IsAlwaysFullyLoyalAtLocation(const Context&) const;
    [[nodiscard]] bool IsAlwaysFullyLoyal(const Context&) const;
    [[nodiscard]] Int CalculateIdentityPerTurn(const Context&, Int source) const;
    [[nodiscard]] Int CalculateLoyaltyPerTurn(const Context&) const;
    [[nodiscard]] Int GetAccumulatedIdentity(const Context&, Int player) const;
    void ResetAccumulatedIdentity();
    void ChangeAccumulatedIdentity(const Context&, Int player, Int delta_q8);
    [[nodiscard]] bool HasBeenRejectedByPlayer(Int player) const;
    void DoRejectedByPlayer(const Context&, Int player);
    [[nodiscard]] Int GetPotentialTransferPlayer(const Context&) const;
    void RecalculateConversionTrends(const Context&);
    void ChangeLoyalty(const Context&, Int delta_q8);
    void DoTurnActivate(const Context&);
    void DoCityCreated(const Context&);
    void DoCityUnitChanged(const Context&);
    void DoCityKept(const Context&);
    void DoGovernorChanged(const Context&);

#if 0 // XP2 scaffold
// GameCore::City::CulturalIdentity
public:
    // No separate body
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x28777d0
    GameCore::FixedPoint GetAccumulatedIdentityPercent(GameCore::PlayerTypes ePlayer) const;
    // No separate body
    bool HasAccumulatedIdentityMajority(GameCore::PlayerTypes) const;
    // XP2 declaration 0x20a12f0
    const GameCore::IdentityConversionOutcome GetConversionOutcome() const;
    // XP2 declaration 0x27132a0
    const int GetTurnsToConversion() const;
    // XP2 declaration 0x2873560
    void HandleLogging(String::Basic sEventType);
    // XP2 declaration 0x2877ee0
    String::Basic GetLogIdentity(uint iIndex);
    // XP2 declaration 0x2877f70
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

}  // namespace c6::identity
