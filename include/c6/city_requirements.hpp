#pragma once

#include "c6/identity.hpp"
#include "c6/requirements.hpp"

#include <map>

namespace c6 {
struct CaptureDistrict;
struct CityBuildings;
struct PlayerBuildingProduction;
struct DistrictProduction;
struct DistrictWork;
}

namespace c6::requirements {

struct DistrictRules {
    // The referenced definition rows are in collection order.
    std::map<std::int32_t, std::vector<std::int32_t>> replaces;
    std::map<const DistrictWork*, const CaptureDistrict*> capture;
    [[nodiscard]] std::int32_t GetGenericEquivalent(std::int32_t) const;
    [[nodiscard]] std::int32_t GetGenericEquivalent(const DistrictWork*) const;
    [[nodiscard]] bool DistrictsMatch(std::int32_t, std::int32_t, bool exact) const;
    [[nodiscard]] bool DistrictsMatch(const DistrictWork*, std::int32_t, bool exact) const;
    [[nodiscard]] bool IsActive(const DistrictWork*) const;
    [[nodiscard]] bool IsFunctioning(const DistrictWork*) const;
};

struct GarrisonUnit {
    std::int32_t owner;
    PlotCoord location;
    std::int32_t military_formation;
    bool can_attack;
};

struct GarrisonDistrict {
    PlotCoord location;
    bool defensible, internal_only, has_garrison;
    const GarrisonUnit* garrison;
};

struct BuildingView {
    const CityBuildings& buildings;
    const PlayerBuildingProduction& player;
    std::span<const std::optional<std::uint32_t>> government_tiers{};
    [[nodiscard]] bool HasGovernmentTierBuilding(std::uint32_t tier) const;
};

struct CityView {
    std::uint32_t id;
    const identity::CulturalIdentity& identity;
    std::span<const GarrisonDistrict* const> districts{};
    const DistrictProduction* zoning = nullptr;
    const BuildingView* buildings = nullptr;
    [[nodiscard]] WorkerCityID key() const { return {identity.owner, id}; }
};

struct CitySignals {
    Signal<const CityView*, std::int32_t> population;
    Signal<const CityView&> loyalty;
    Signal<const WorkerCityID*, bool> constructed;
    Signal<const WorkerCityID*> destroyed, pillaged, repaired;
    Signal<const CityView&, std::int32_t, std::int32_t, bool> building_constructed, building_destroyed;
    Signal<const CityView&, std::int32_t, bool> building_pillaged;
    Signal<const GarrisonUnit&, PlotCoord, PlotCoord> moved;
};

struct CityQueries {
    CitySignals& signals;
    // Empty means no city interface. A present interface can return a null city.
    std::function<std::optional<const CityView*>(const Object&)> city;
    const identity::Rules* rules = nullptr;
    const DistrictRules* district_rules = nullptr;
};

class CityRequirement : public SimpleRequirement {
public:
    explicit CityRequirement(CityQueries queries) : queries_(std::move(queries)) {}
    ~CityRequirement() override;
protected:
    const CityView* Subject() const;
    void Unsubscribe();
    CityQueries queries_;
    requirements::Unsubscribe stop_, destroyed_, pillaged_, repaired_;
    std::optional<const CityView*> SubjectOrContext() const;
    void SubscribeDistricts(bool functioning, Signal<const WorkerCityID*, bool>::Callback constructed,
                            Signal<const WorkerCityID*>::Callback changed);
};

class CityHasBuilding final : public CityRequirement {
public:
    CityHasBuilding(CityQueries queries, std::int32_t building)
        : CityRequirement(std::move(queries)), building_(building) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnBuildingChanged(const CityView&, std::int32_t);
private:
    std::int32_t building_;
};

class CityHasBuildingTier final : public CityRequirement {
public:
    CityHasBuildingTier(CityQueries queries, std::uint32_t tier)
        : CityRequirement(std::move(queries)), tier_(tier) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnBuildingConstructed(const CityView&, std::int32_t);
    void OnBuildingDestroyed(const CityView&, std::int32_t);
private:
    std::uint32_t tier_;
};

class CityHasDistrict final : public CityRequirement {
public:
    CityHasDistrict(CityQueries queries, std::int32_t type, bool exact = false, bool functioning = true)
        : CityRequirement(std::move(queries)), type_(type), exact_(exact), functioning_(functioning) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
private:
    void Changed(const WorkerCityID*);
    std::int32_t type_;
    bool exact_, functioning_;
};

class CityHasXSpecialtyDistricts final : public CityRequirement {
public:
    explicit CityHasXSpecialtyDistricts(CityQueries queries, std::int32_t amount_q8 = 0,
                                        bool functioning = true)
        : CityRequirement(std::move(queries)), amount_q8_(amount_q8), functioning_(functioning) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDistrictUpdated(const WorkerCityID*);
private:
    std::int32_t amount_q8_, amount_ = 0;
    bool functioning_;
};

class CityHasXPopulation final : public CityRequirement {
public:
    explicit CityHasXPopulation(CityQueries queries, std::int32_t amount_q8 = 0)
        : CityRequirement(std::move(queries)), amount_q8_(amount_q8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityPopulationChanged(const CityView*, std::int32_t);
private:
    std::int32_t amount_q8_, amount_ = 0;
};

class CityHasFullLoyalty final : public CityRequirement {
public:
    using CityRequirement::CityRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityLoyaltyScoreChanged(const CityView&);
};

class CityHasGarrisonUnit final : public CityRequirement {
public:
    explicit CityHasGarrisonUnit(CityQueries queries, std::int32_t military_formation = -1)
        : CityRequirement(std::move(queries)), formation_(military_formation) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const GarrisonUnit&, PlotCoord from, PlotCoord to);
private:
    std::int32_t formation_;
    const GarrisonUnit* moved_ = nullptr;
};

} // namespace c6::requirements
