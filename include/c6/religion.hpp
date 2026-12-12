#pragma once

#include "c6/geometry.hpp"
#include "c6/growth.hpp"

#include <cstdint>
#include <span>
#include <vector>

namespace c6::religion {

using Id = std::int32_t;
using Q8 = std::int32_t;
inline constexpr Id none = -1;
inline constexpr std::uint32_t minor_level = 0xc2577075;

struct ReligionInCity {
    Id type = none;
    std::int32_t followers = 0;
    Q8 pressure = 0;
    Q8 remainder = 0;
    bool initiated = false;

    bool operator==(const ReligionInCity&) const = default;
};
using List = std::vector<ReligionInCity>;

struct ReligionData {
    Id type;
    Id founder;
    PlotCoord holy_city;
    bool awards_envoy = false;
};

struct CityReligion;
struct GameReligion;

struct PlayerReligion {
    Id id;
    std::uint32_t level = 0;
    bool is_major = true;
    Id suzerain = none;
    bool adopts_ally_religions = false;
    bool ally_capital_as_holy_city = false;
    bool holy_sites_as_holy_cities = false;
    std::int32_t spread_distance = 10;
    std::int32_t spread_modifier = 0;
    Id spread_tech = none;
    std::int32_t tech_modifier = 0;
    bool has_spread_tech = false;

    [[nodiscard]] bool HasCreatedReligion(const GameReligion&) const;
    [[nodiscard]] Id GetReligionTypeCreated(const GameReligion&) const;
    [[nodiscard]] std::int32_t GetSpreadModifier() const;
    [[nodiscard]] Q8 GetAdjacentCityReligiousPressure(Id type, const CityReligion& source,
        const CityReligion& target, const GameReligion&) const;
};

struct Site {
    bool allows_holy_city;
    bool present; // HasDistrict(type, true, false) or HasBuilding(type)
};

// The parent and its referenced city and player must outlive the component.
struct CityView {
    const City& city;
    const PlayerReligion& owner;
    PlotCoord location;
    std::span<const Site> districts{};
    std::span<const Site> buildings{};
    std::int32_t project_modifier = 0; // Active Project_XP2 row, zero if absent.
};

struct Effects {
    virtual ~Effects() = default;
    virtual void GiveFreeTokenToPlayer(Id sender, Id recipient) = 0;
    virtual void CityChangedReligion(CityReligion&, Id previous, Id current) = 0;
    virtual void ReportReligion(const CityReligion&, Id current) = 0; // 0x51c84cba
    virtual void PlayerSignal(Id responsible, Id owner, Id current) = 0;
    virtual void SetHasCityConvertedBy(Id owner, Id responsible, const CityReligion&) = 0;
    virtual void ReportFollowers(const CityReligion&) = 0; // 0x99e85ec6

    // True on a matching alliance definition (hash 0xd71225de) between founders.
    virtual bool ReligiousAlliance(Id first, Id second) const = 0;
    // Pressure from source to target. A reverse route originates at the target.
    // Return zero if the requested directed route does not exist.
    virtual Q8 TradePressure(const CityReligion& source, const CityReligion& target,
        Id type, bool reverse) const = 0;
};

struct Rules {
    std::int32_t atheism_per_pop = 50;
    std::int32_t holy_city_per_pop = 200;
    std::int32_t adjacent_per_turn = 1;
    std::int32_t holy_city_multiplier = 4;
    std::int32_t holy_site_multiplier = 2;
    std::int32_t adjacent_distance = 10;
    std::int32_t speed_percent = 100;

    [[nodiscard]] Q8 AdjustForGameSpeedInverted(Q8 amount) const;
};

struct GameReligion {
    const Map& map;
    Effects& effects;
    Rules rules{};
    std::span<const ReligionData> religions{};
    // Player order, then city order, for each manager query.
    std::span<CityReligion* const> alive_cities{};
    std::span<CityReligion* const> ever_alive_cities{};

    [[nodiscard]] const ReligionData* GetReligion(Id type) const;
    [[nodiscard]] const ReligionData* GetReligionCreatedByPlayer(Id player) const;
    void MarkNearbyCitiesDirty(PlotCoord location) const;
};

struct CityReligion {
    const CityView* parent = nullptr;
    List entries{};
    Id majority = none;
    Id previous_majority = none;
    Id next = none;
    std::int32_t turns = 0;
    std::int32_t pressure_modifier = 0;
    bool ignore_pressure = false;

    void Initialize(const CityView&);
    void DoConquest(Id previous, Id responsible, const CityView&, const GameReligion&);
    [[nodiscard]] Id GetMajorityReligion() const;
    void SetMajorityReligion(Id type);
    [[nodiscard]] std::int32_t GetNumFollowers(Id type) const;
    [[nodiscard]] bool HasBeenInitiated(Id type) const;
    void SetInitiated(Id type, bool initiated);
    [[nodiscard]] bool CanConvert(const GameReligion&) const;
    [[nodiscard]] Id ComputeReligiousMajority(const GameReligion&, const List* list = nullptr) const;
    // The population on parent->city must already include the change.
    void DoPopulationChange(std::int32_t delta, const GameReligion&);
    void RecomputeFollowers(Id previous, Id responsible, const GameReligion&);
    void OnPlayerGaveInfluenceToken(const GameReligion&);
    static void AddReligiousPressureToList(Id type, Q8 amount, List&);
    static void RemoveOtherReligionsFromList(Id keep, std::int32_t percent, List&);
    void AddReligiousPressure(Id type, Q8 amount, Id responsible, const GameReligion&);
    void RemoveOtherReligions(Id keep, std::int32_t percent);
    void RemovePressureOneReligion(Id type, Q8 amount, Id responsible, const GameReligion&);
    [[nodiscard]] Q8 PressureNeededForMajority(Id type) const;
    void DoReligionFounded(Id type, const GameReligion&);
    void AddOneFollower(Id type, const GameReligion&);
    void SetAllCityToReligion(Id type, const GameReligion&);
    void RecomputeFollowersForList(List&) const;
    void SimulateSpreadReligion(Id type, std::int32_t remove_percent, Q8 amount,
        Id& projected_majority, std::int32_t& followers, const GameReligion&) const;

    void ChangePressureModifier(std::int32_t delta);
    void SetReligionIgnorePressure(bool value);
    [[nodiscard]] bool IsReligionIgnorePressure() const;
    [[nodiscard]] bool HasHolySite() const;
    [[nodiscard]] Q8 GetPressureFromCity(const GameReligion&) const;
    [[nodiscard]] Q8 GetTotalPressureOnCity(Id type, const GameReligion&) const;
    void SetNextReligionDirty();
    void RecomputeNextReligion(const GameReligion&);
};

} // namespace c6::religion
