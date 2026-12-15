#pragma once

#include "XP2/Types.hpp"

#include "FAutoArchive.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/City/Growth.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace GameCore::Player {

struct Culture;

struct Instance;

} // namespace GameCore::Player

namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Trade { struct Manager; }
namespace GameCore::City { struct Trade; }
namespace GameCore::Trade { struct Route; }

namespace Simulation::Identity {

using Int = std::int32_t;
}

namespace GameCore::City { struct CulturalIdentity; }

namespace Simulation::Identity {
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
    const GameCore::City::CulturalIdentity* assigned = nullptr;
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
    const GameCore::Player::Instance* parent = nullptr;
    std::uint64_t archive_id = UINT32_MAX;
};

}

namespace GameCore::Player {

struct CulturalIdentity : Simulation::Identity::PlayerCulturalIdentity {
    Simulation::Identity::Int id = -1;
    bool major = true, minor = false, free_cities = false;
    Simulation::Identity::Int home_continent = -1, cultural_ally = -1;
    std::vector<Simulation::Identity::Int> met{}, teammates{};
    const Culture* culture = nullptr;
    std::vector<Simulation::Identity::Governor> governors{};
    const GameCore::City::CulturalIdentity* capital = nullptr;
    Simulation::Identity::Int excess_score = 0;
    Simulation::Identity::Int founded_religion = -1, most_tokens = 0;
    std::optional<float> free_city_factor{};  // Difficulty property 0xdaee0b65.
    Simulation::Identity::Int extra_starting_population_off_continent = 0;

    void Initialize(const Instance&);
    void Reset();
    void Uninitialize();
    [[nodiscard]] const Instance& GetPlayer() const;
    void ChangeExtraCapitalPressureRadius(Simulation::Identity::Int delta);
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnForDomesticTradeRouteOrigin() const;
    void ChangeIdentityPerTurnForTradeRouteOrigin(Simulation::Identity::Int delta_q8);
    [[nodiscard]] Simulation::Identity::Int GetMartialLawModifier() const;
    void ChangeMartialLawModifier(Simulation::Identity::Int delta);
    [[nodiscard]] Simulation::Identity::Int GetPostCombatLocalLoyalty() const;
    void ChangePostCombatLocalLoyalty(Simulation::Identity::Int delta);
    [[nodiscard]] Simulation::Identity::Int GetPostCombatForeignLoyalty() const;
    void ChangePostCombatForeignLoyalty(Simulation::Identity::Int delta);
    [[nodiscard]] Simulation::Identity::Int GetAdditionalGoldenAgePostCombatLoyalty() const;
    void ChangeAdditionalGoldenAgePostCombatLoyalty(Simulation::Identity::Int delta);
    [[nodiscard]] Simulation::Identity::Int GetPostPillageLocalLoyalty() const;
    void ChangePostPillageLocalLoyalty(Simulation::Identity::Int delta);
    [[nodiscard]] Simulation::Identity::Int GetPostPillageForeignLoyalty() const;
    void ChangePostPillageForeignLoyalty(Simulation::Identity::Int delta);
    [[nodiscard]] bool GetSkipFreeCityStep() const;
    void ChangeGetSkipFreeCityStep(Simulation::Identity::Int delta);
    [[nodiscard]] Simulation::Identity::Int GetDomesticIdentityPerTurnFromNearbyGreatWorks() const;
    void ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(Simulation::Identity::Int delta_q8);
    [[nodiscard]] Simulation::Identity::Int GetForeignIdentityPerTurnFromNearbyGreatWorks() const;
    void ChangeForeignIdentityPerTurnFromNearbyGreatWorks(Simulation::Identity::Int delta_q8);
    [[nodiscard]] Simulation::Identity::Int GetDomesticIdentityPerTurnFromNearbyWonders() const;
    void ChangeDomesticIdentityPerTurnFromNearbyWonders(Simulation::Identity::Int delta_q8);
    [[nodiscard]] Simulation::Identity::Int GetForeignIdentityPerTurnFromNearbyWonders() const;
    void ChangeForeignIdentityPerTurnFromNearbyWonders(Simulation::Identity::Int delta_q8);
    [[nodiscard]] bool IsAlwaysLoyalCoastalHomeContinent() const;
    void ChangeAlwaysLoyalCoastalHomeContinentCount(Simulation::Identity::Int delta);
    [[nodiscard]] Simulation::Identity::Int GetCapitalPressureRadius(const Simulation::Identity::Rules&) const;
    [[nodiscard]] Simulation::Identity::Int GetCivWideLoyaltyPerCivilian(const Simulation::Identity::Rules&, bool has_parent = true) const;

public:
    // XP2 declaration 0x2a6c060
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2b341e0
    void Destruct();
};

} // namespace GameCore::Player

namespace Simulation::Identity {

struct Context {
    // Borrowed collections in manager order. Include the activated city.
    const GameCore::Map::IInstance* map = nullptr;
    std::span<const GameCore::Player::CulturalIdentity> alive{};
    std::span<const GameCore::City::CulturalIdentity* const> cities{};
    Rules rules{};
    Economic economic{100};
    // Without these world queries, assume no starvation and content citizens.
    std::function<Int(const GameCore::City::CulturalIdentity&)> food_yield_q8{}, amenities{};
    std::function<void(const GameCore::City::CulturalIdentity&)> signal{};
    std::function<void(const GameCore::City::CulturalIdentity&, std::uint32_t, std::optional<Int>)> event{};
    std::function<void(const GameCore::City::CulturalIdentity&, std::uint32_t)> notify{};
    // Plot queries default to the city owner and continent on occupied plots.
    std::function<Int(PlotCoord)> plot_owner{}, continent{};
    Int starting_capital_population = 0, starting_other_population = 0;

    // An allocated owner may receive a city before its revival signal.
    // Keep these identities out of living-player iteration and find().
    std::span<const GameCore::Player::CulturalIdentity> inactive{};
    const GameCore::Trade::Manager* routes = nullptr;
    std::function<bool(PlotCoord)> coastal_land{};
    [[nodiscard]] const GameCore::Player::CulturalIdentity* find(Int id) const;
    [[nodiscard]] const GameCore::Player::CulturalIdentity& player(Int id) const;
    [[nodiscard]] const GameCore::City::CulturalIdentity* at(PlotCoord location) const;
};

struct Presence {
    Int player, amount_q8;
    bool rejected;
};

}

namespace GameCore::City {

struct CityIdentityPressure {
    const CulturalIdentity* source;
    Simulation::Identity::Int ownership_q8 = 0, population_q8 = 0, age_q8 = 0, modifiers_q8 = 0;

    CityIdentityPressure(const CulturalIdentity* city) : source(city) {}
    CityIdentityPressure(const CityIdentityPressure&);
    CityIdentityPressure(CityIdentityPressure&&) noexcept;
    CityIdentityPressure& operator=(const CityIdentityPressure&) = default;
    CityIdentityPressure& operator=(CityIdentityPressure&&) = default;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPressureTotal() const;

public:
    // XP2 declaration 0x287ec60
    static void Construct();
    // XP2 declaration 0x287eec0
    GameCore::City::CityIdentityPressure & Assign(const GameCore::City::CityIdentityPressure &);
    // XP2 declaration 0x287f070
    GameCore::City::CityIdentityPressure & Assign(GameCore::City::CityIdentityPressure &&);
};

} // namespace GameCore::City

namespace Simulation::Identity {

struct NearbyPressure {
    const GameCore::City::CulturalIdentity* source;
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
    void VisitPlot(const GameCore::Map::IInstance::Plot*, Int& domestic_q8, Int& foreign_q8,
        std::vector<GameCore::City::CityIdentityPressure>* details) const;
    [[nodiscard]] Int GetLoyaltyPerTurnFromIdentityPressureRatio(
        std::vector<GameCore::City::CityIdentityPressure>* details = nullptr, bool raw = false) const;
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
    const GameCore::City::Trade* trade_city = nullptr;

    Int governor_domestic_q8 = 0, governor_foreign_q8 = 0;
    Int last_loss_notification = INT32_MIN, martial_law_target = -1;
    // Standalone pressure calculations use citizens_per_work until bound to a city.
    Int* culture_citizens_per_work = nullptr;

};

}

namespace GameCore::City {

struct CulturalIdentity : Simulation::Identity::CulturalIdentityState {
    FAutoArchive archive;
    CulturalIdentity(const Simulation::City&, Simulation::Identity::Int owner, Simulation::PlotCoord, Simulation::Identity::Int original = -1, Simulation::Identity::Int previous = -1,
                     Simulation::Identity::Int liberated_by = -1, Simulation::Identity::Int starting_loyalty = 100, Simulation::ArchiveSync* = nullptr);
    CulturalIdentity(const CulturalIdentity&);
    ~CulturalIdentity();
    void BindArchive(Simulation::ArchiveSync*);
    [[nodiscard]] const Simulation::City& GetCity() const;
    void Initialize(Simulation::Identity::Int starting_loyalty);
    void Uninitialize();
    [[nodiscard]] Simulation::Identity::Int GetMartialLawTarget() const;
    [[nodiscard]] bool IsMartialLaw() const;
    void BeginMartialLaw(const Simulation::Initialization::Initializer&, Simulation::Identity::Int previous);
    void EndMartialLaw();
    [[nodiscard]] static Simulation::Identity::Int CalculateIdentityPerTurnAtLocation(const Simulation::Identity::Context&, Simulation::Identity::Int owner, Simulation::Identity::Int source, Simulation::PlotCoord);
    [[nodiscard]] static Simulation::Identity::Int CalculateLoyaltyPerTurnAtPlot(const Simulation::Identity::Context&, Simulation::Identity::Int owner, Simulation::PlotCoord, bool assume_owner);
    [[nodiscard]] static bool MatchesAccumulation(Simulation::Identity::Int player, const Simulation::Identity::Presence&);
    [[nodiscard]] static bool MatchesRejectionQuery(Simulation::Identity::Int player, const Simulation::Identity::Presence&);
    [[nodiscard]] static bool MatchesRejectionUpdate(Simulation::Identity::Int player, const Simulation::Identity::Presence&);

    void VisitOutgoingRoute(const GameCore::Trade::Route&, Simulation::Identity::Int rate_q8, Simulation::Identity::Int& total_q8) const;
    [[nodiscard]] Simulation::Identity::Int GetLoyaltyFromGreatWorksCitizen() const;

    [[nodiscard]] Simulation::Identity::Int GetLoyalty() const;
    [[nodiscard]] Simulation::Identity::Int GetLastLoyaltyChnage() const;
    [[nodiscard]] Simulation::Identity::Int GetTransferPlayer() const;
    [[nodiscard]] Simulation::Identity::Int GetExtraIdentityPerTurnPerCitizen() const;
    void ChangeExtraIdentityPerTurnPerCitizen(Simulation::Identity::Int delta_q8);
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromModifiers() const;
    void ChangeCountAlwaysLoyalFlags(const Simulation::Identity::Context&, Simulation::Identity::Int delta);
    void ChangeIdentityPerTurnFromModifiers(const Simulation::Identity::Context&, Simulation::Identity::Int delta_q8);
    [[nodiscard]] Simulation::Identity::Int GetIdentityPressureFromAges(Simulation::Identity::Int target) const;
    void ChangeIdentityPressureFromAges(Simulation::Identity::Int delta_q8);
    [[nodiscard]] Simulation::Identity::Int GetIdentityPressureFromModifiers(Simulation::Identity::Int target) const;
    void ChangeIdentityPressureFromModifiers(Simulation::Identity::Int delta_q8);

    [[nodiscard]] Simulation::Identity::Int GetIdentityPressureFromOwnership(const Simulation::Identity::Rules&, Simulation::Identity::Int target) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnPerCitizen(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPressureFromPopulation(const Simulation::Identity::Context&, Simulation::PlotCoord target) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromOwnership(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromMartialLaw(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromOccupation(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromStarvation(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromTradeRoutes(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromGovernor() const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromHappiness(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromReligion(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromInfluenceTokens(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromFreeCities(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromCityStates(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromOriginalOwnership(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromOwnershipBeforeOccupation(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetIdentityPerTurnFromCapitalRadius(const Simulation::Identity::Context&, Simulation::Identity::Int source) const;

    // source == -1 enumerates all living players.
    Simulation::Identity::Int GetIdentityPerTurnFromNearbyGovernors(const Simulation::Identity::Context&, Simulation::Identity::Int source, Simulation::Identity::Nearby* = nullptr) const;
    Simulation::Identity::Int GetIdentityPerTurnFromNearbyGreatWorks(const Simulation::Identity::Context&, Simulation::Identity::Int source, Simulation::Identity::Nearby* = nullptr) const;
    Simulation::Identity::Int GetIdentityPerTurnFromNearbyWonders(const Simulation::Identity::Context&, Simulation::Identity::Int source, Simulation::Identity::Nearby* = nullptr) const;
    Simulation::Identity::Int GovernorPressure(const Simulation::Identity::Context&, const GameCore::Player::CulturalIdentity&, Simulation::Identity::Nearby*) const;
    Simulation::Identity::Int GreatWorkPressure(const Simulation::Identity::Context&, const GameCore::Player::CulturalIdentity&, Simulation::Identity::Nearby*) const;
    Simulation::Identity::Int WonderPressure(const Simulation::Identity::Context&, const GameCore::Player::CulturalIdentity&, Simulation::Identity::Nearby*) const;

    [[nodiscard]] bool IsAlwaysFullyLoyalAtLocation(const Simulation::Identity::Context&) const;
    [[nodiscard]] bool IsAlwaysFullyLoyal(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int CalculateIdentityPerTurn(const Simulation::Identity::Context&, Simulation::Identity::Int source) const;
    [[nodiscard]] Simulation::Identity::Int CalculateLoyaltyPerTurn(const Simulation::Identity::Context&) const;
    [[nodiscard]] Simulation::Identity::Int GetAccumulatedIdentity(const Simulation::Identity::Context&, Simulation::Identity::Int player) const;
    [[nodiscard]] Simulation::Identity::Int GetAccumulatedIdentityPercent(Simulation::Identity::Int player) const; // Q8
    void ResetAccumulatedIdentity();
    void ChangeAccumulatedIdentity(const Simulation::Identity::Context&, Simulation::Identity::Int player, Simulation::Identity::Int delta_q8);
    [[nodiscard]] bool HasBeenRejectedByPlayer(Simulation::Identity::Int player) const;
    void DoRejectedByPlayer(const Simulation::Identity::Context&, Simulation::Identity::Int player);
    [[nodiscard]] Simulation::Identity::Int GetPotentialTransferPlayer(const Simulation::Identity::Context&) const;
    void RecalculateConversionTrends(const Simulation::Identity::Context&);
    void ChangeLoyalty(const Simulation::Identity::Context&, Simulation::Identity::Int delta_q8);
    void DoTurnActivate(const Simulation::Identity::Context&);
    void DoCityCreated(const Simulation::Identity::Context&);
    void DoCityUnitChanged(const Simulation::Identity::Context&);
    void DoCityKept(const Simulation::Identity::Context&);
    void DoGovernorChanged(const Simulation::Identity::Context&);

public:
    const GameCore::IdentityConversionOutcome GetConversionOutcome() const;
    const int GetTurnsToConversion() const;
    // XP2 declaration 0x2873560
    void HandleLogging(String::Basic sEventType);
    // XP2 declaration 0x2877ee0
    String::Basic GetLogIdentity(unsigned int iIndex);
    // XP2 declaration 0x2877f70
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
