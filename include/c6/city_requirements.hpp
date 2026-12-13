#pragma once

#include "c6/identity.hpp"
#include "c6/requirements.hpp"

namespace c6::requirements {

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

struct CityView {
    std::uint32_t id;
    const identity::CulturalIdentity& identity;
    std::span<const GarrisonDistrict* const> districts{};
    [[nodiscard]] WorkerCityID key() const { return {identity.owner, id}; }
};

struct CitySignals {
    Signal<const CityView*, std::int32_t> population;
    Signal<const CityView&> loyalty;
    Signal<const GarrisonUnit&, PlotCoord, PlotCoord> moved;
};

struct CityQueries {
    CitySignals& signals;
    // Empty means no city interface. A present interface can return a null city.
    std::function<std::optional<const CityView*>(const Object&)> city;
    const identity::Rules* rules = nullptr;
};

class CityRequirement : public SimpleRequirement {
public:
    explicit CityRequirement(CityQueries queries) : queries_(std::move(queries)) {}
    ~CityRequirement() override;
protected:
    const CityView* Subject() const;
    void Unsubscribe();
    CityQueries queries_;
    requirements::Unsubscribe stop_;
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
