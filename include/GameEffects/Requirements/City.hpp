#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/CulturalIdentity.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <array>
#include <map>

namespace Simulation::CityTransfer { struct World; }
namespace GameCore::Game { struct NationalParks; }

namespace Simulation {

struct CaptureDistrict;
}

namespace GameCore::City { struct Buildings; }

namespace Simulation {
struct PlayerBuildingProduction;
}

namespace GameCore::City { struct Districts; }

namespace Simulation {
struct DistrictWork;
struct DistrictYields;
struct PowerCity;
}

namespace GameCore::Rules::Districts::Shared {

struct Instance {
    // The referenced definition rows are in collection order.
    std::map<std::int32_t, std::vector<std::int32_t>> replaces;
    std::map<const Simulation::DistrictWork*, const Simulation::CaptureDistrict*> capture;
    std::map<const Simulation::DistrictWork*, const Simulation::DistrictYields*> yields;
    [[nodiscard]] std::int32_t GetGenericEquivalent(std::int32_t) const;
    [[nodiscard]] std::int32_t GetGenericEquivalent(const Simulation::DistrictWork*) const;
    [[nodiscard]] bool DistrictsMatch(std::int32_t, std::int32_t, bool exact) const;
    [[nodiscard]] bool DistrictsMatch(const Simulation::DistrictWork*, std::int32_t, bool exact) const;
    [[nodiscard]] bool IsActive(const Simulation::DistrictWork*) const;
    [[nodiscard]] bool IsFunctioning(const Simulation::DistrictWork*) const;

public:
    // XP2 declaration 0x26ad550
    static void Construct();
    [[nodiscard]] bool DistrictsMatch(const Simulation::DistrictWork*, const Simulation::DistrictWork*, bool exact) const;
};

} // namespace GameCore::Rules::Districts::Shared

namespace Simulation::Requirements {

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
    const GameCore::City::Buildings& buildings;
    const PlayerBuildingProduction& player;
    std::span<const std::optional<std::uint32_t>> government_tiers{};
    [[nodiscard]] bool HasGovernmentTierBuilding(std::uint32_t tier) const;
};

struct CityView {
    std::uint32_t id;
    const GameCore::City::CulturalIdentity& identity;
    std::span<const GarrisonDistrict* const> districts{};
    const GameCore::City::Districts* zoning = nullptr;
    const BuildingView* buildings = nullptr;
    const PowerCity* power = nullptr;
    [[nodiscard]] WorkerCityID key() const { return {identity.owner, id}; }
};

struct CitySignals {
    Signal<const CityView*, std::int32_t> population;
    Signal<const CityView&> loyalty;
    Signal<const WorkerCityID*, bool> constructed;
    Signal<const WorkerCityID*> destroyed, pillaged, repaired;
    Signal<const CityView&, std::int32_t, std::int32_t, bool> building_constructed, building_destroyed;
    Signal<const CityView&, std::int32_t, bool> building_pillaged;
    Signal<const GameCore::Map::IInstance::Plot*, std::int32_t> feature_placed, feature_removed;
    Signal<std::int32_t, const CityView*, const GameCore::Map::IInstance::Plot*, WorkerCityID> plot_annexed;
    Signal<const CityView*, bool> city_built;
    Signal<const CityView*> city_destroyed;
    Signal<std::int32_t, PlotCoord> park_constructed;
    Signal<const CityView&> capital_changed;
    Signal<const CityView&, bool> power_changed;
    Signal<std::int32_t, const CityView*> city_conquered;
    Signal<const GarrisonUnit&, PlotCoord, PlotCoord> moved;
};

struct CityQueries {
    CitySignals& signals;
    // Empty means no city interface. A present interface can return a null city.
    std::function<std::optional<const CityView*>(const Object&)> city;
    const Identity::Rules* rules = nullptr;
    const GameCore::Rules::Districts::Shared::Instance* district_rules = nullptr;
    const CityTransfer::World* world = nullptr;
    const GameCore::Map::Improvement::Yields* plots = nullptr;
    const GameCore::Game::NationalParks* parks = nullptr;
    std::function<std::int32_t(const Object&)> player{};
};

class CityRequirement : public GameEffects::Requirements::SimpleRequirement {
public:
    explicit CityRequirement(CityQueries queries) : queries_(std::move(queries)) {}
    ~CityRequirement() override;
protected:
    const CityView* Subject() const;
    void Unsubscribe();
    CityQueries queries_;
    std::array<Requirements::Unsubscribe, 5> subscriptions_{};
    std::optional<const CityView*> SubjectOrContext() const;
    void SubscribeDistricts(bool functioning, Signal<const WorkerCityID*, bool>::Callback constructed,
                            Signal<const WorkerCityID*>::Callback changed);
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2375620
// Linux XP2 RVA 0x23756d0
class CityHasBuilding final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x24fff90
    CityHasBuilding(Simulation::Requirements::CityQueries queries, std::int32_t building)
        : Simulation::Requirements::CityRequirement(std::move(queries)), building_(building) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnBuildingChanged(const Simulation::Requirements::CityView&, std::int32_t);
private:
    std::int32_t building_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23f1ef0
// Linux XP2 RVA 0x23f1f70
class CityHasBuildingTier final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x262c290
    CityHasBuildingTier(Simulation::Requirements::CityQueries queries, std::uint32_t tier)
        : Simulation::Requirements::CityRequirement(std::move(queries)), tier_(tier) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnBuildingConstructed(const Simulation::Requirements::CityView&, std::int32_t);
    void OnBuildingDestroyed(const Simulation::Requirements::CityView&, std::int32_t);
private:
    std::uint32_t tier_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b0720
// Linux XP2 RVA 0x23b07f0
class CityHasDistrict final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x25a6c80
    CityHasDistrict(Simulation::Requirements::CityQueries queries, std::int32_t type, bool exact = false, bool functioning = true)
        : Simulation::Requirements::CityRequirement(std::move(queries)), type_(type), exact_(exact), functioning_(functioning) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    void Changed(const Simulation::WorkerCityID*);
    std::int32_t type_;
    bool exact_, functioning_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b2e60
// Linux XP2 RVA 0x23b2f30
class CityHasXSpecialtyDistricts final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x25aba90
    explicit CityHasXSpecialtyDistricts(Simulation::Requirements::CityQueries queries, std::int32_t amount_q8 = 0,
                                        bool functioning = true)
        : Simulation::Requirements::CityRequirement(std::move(queries)), amount_q8_(amount_q8), functioning_(functioning) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnDistrictUpdated(const Simulation::WorkerCityID*);
private:
    std::int32_t amount_q8_, amount_ = 0;
    bool functioning_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b2980
// Linux XP2 RVA 0x23b29e0
class CityHasXPopulation final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x25ab260
    explicit CityHasXPopulation(Simulation::Requirements::CityQueries queries, std::int32_t amount_q8 = 0)
        : Simulation::Requirements::CityRequirement(std::move(queries)), amount_q8_(amount_q8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityPopulationChanged(const Simulation::Requirements::CityView*, std::int32_t);
private:
    std::int32_t amount_q8_, amount_ = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b0b40
// Linux XP2 RVA 0x23b0ba0
class CityHasFullLoyalty final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x25a74b0
    explicit CityHasFullLoyalty(Simulation::Requirements::CityQueries queries) : Simulation::Requirements::CityRequirement(std::move(queries)) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityLoyaltyScoreChanged(const Simulation::Requirements::CityView&);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b0e50
// Linux XP2 RVA 0x23b0eb0
class CityHasGarrisonUnit final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x25a7d10
    explicit CityHasGarrisonUnit(Simulation::Requirements::CityQueries queries, std::int32_t military_formation = -1)
        : Simulation::Requirements::CityRequirement(std::move(queries)), formation_(military_formation) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitMoved(const Simulation::Requirements::GarrisonUnit&, Simulation::PlotCoord from, Simulation::PlotCoord to);
private:
    std::int32_t formation_;
    const Simulation::Requirements::GarrisonUnit* moved_ = nullptr;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2376190
// Linux XP2 RVA 0x2376280
class CityHasFeature final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x2501030
    explicit CityHasFeature(Simulation::Requirements::CityQueries queries, std::int32_t feature = -1)
        : Simulation::Requirements::CityRequirement(std::move(queries)), feature_(feature) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnFeatureChanged(const GameCore::Map::IInstance::Plot*, std::int32_t);
    void OnCityChanged(const Simulation::Requirements::CityView*);
    void OnPlotChanged(const GameCore::Map::IInstance::Plot*);
private:
    std::int32_t feature_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2376660
// Linux XP2 RVA 0x23766c0
class CityHasNationalPark final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x2501cb0
    explicit CityHasNationalPark(Simulation::Requirements::CityQueries queries) : Simulation::Requirements::CityRequirement(std::move(queries)) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnNationalParkBuilt(std::int32_t, Simulation::PlotCoord);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2377360
// Linux XP2 RVA 0x23773c0
class CityIsOwnerCapitalContinent final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x2503970
    explicit CityIsOwnerCapitalContinent(Simulation::Requirements::CityQueries queries) : Simulation::Requirements::CityRequirement(std::move(queries)) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCapitalChanged(std::int32_t);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b1db0
// Linux XP2 RVA 0x23b1e30
class CityHasHighAdjacencyDistrict final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x25a9a00
    CityHasHighAdjacencyDistrict(Simulation::Requirements::CityQueries queries, std::int32_t district, std::int32_t yield,
                                 std::int32_t amount_q8 = 0)
        : Simulation::Requirements::CityRequirement(std::move(queries)), district_(district), yield_(yield), amount_q8_(amount_q8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnDistrictConstructed(const Simulation::WorkerCityID*);
    void OnDistrictDestroyed(const Simulation::WorkerCityID*);
private:
    std::int32_t district_, yield_, amount_q8_, amount_ = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b2600
// Linux XP2 RVA 0x23b2680
class CityHasXFeatureType final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x25aaa40
    CityHasXFeatureType(Simulation::Requirements::CityQueries queries, std::int32_t feature, std::int32_t amount_q8 = 0)
        : Simulation::Requirements::CityRequirement(std::move(queries)), feature_(feature), amount_q8_(amount_q8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnConstCityInstancePlayerTypes(const Simulation::Requirements::CityView*, std::int32_t);
private:
    std::int32_t feature_, amount_q8_, amount_ = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b32c0
// Linux XP2 RVA 0x23b3340
class CityHasXTerrainType final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x25ac300
    CityHasXTerrainType(Simulation::Requirements::CityQueries queries, std::int32_t terrain, std::int32_t amount_q8 = 0,
                        bool hills = false)
        : Simulation::Requirements::CityRequirement(std::move(queries)), terrain_(terrain), amount_q8_(amount_q8), hills_(hills) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnConstCityInstancePlayerTypes(const Simulation::Requirements::CityView*, std::int32_t);
private:
    std::int32_t terrain_, amount_q8_, amount_ = 0;
    bool hills_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23f21d0
// Linux XP2 RVA 0x23f2230
class CityIsPowered final : public Simulation::Requirements::CityRequirement {
public:
    // Linux XP2 RVA 0x262cab0
    explicit CityIsPowered(Simulation::Requirements::CityQueries queries) : Simulation::Requirements::CityRequirement(std::move(queries)) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityPowerChanged(const Simulation::Requirements::CityView&, bool);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
