#pragma once

#include "xp2/types.hpp"

#include "c6/identity/identity.hpp"
#include "c6/requirements/requirements.hpp"

#include <array>
#include <map>

namespace c6 {
namespace city_transfer { struct World; }
namespace culture_operations { struct NationalParks; }
struct CaptureDistrict;
struct CityBuildings;
struct PlayerBuildingProduction;
struct DistrictProduction;
struct DistrictWork;
struct DistrictYields;
struct PowerCity;
}

namespace c6::requirements {

struct DistrictRules {
    // The referenced definition rows are in collection order.
    std::map<std::int32_t, std::vector<std::int32_t>> replaces;
    std::map<const DistrictWork*, const CaptureDistrict*> capture;
    std::map<const DistrictWork*, const DistrictYields*> yields;
    [[nodiscard]] std::int32_t GetGenericEquivalent(std::int32_t) const;
    [[nodiscard]] std::int32_t GetGenericEquivalent(const DistrictWork*) const;
    [[nodiscard]] bool DistrictsMatch(std::int32_t, std::int32_t, bool exact) const;
    [[nodiscard]] bool DistrictsMatch(const DistrictWork*, std::int32_t, bool exact) const;
    [[nodiscard]] bool IsActive(const DistrictWork*) const;
    [[nodiscard]] bool IsFunctioning(const DistrictWork*) const;

public:
    // XP2 declaration 0x26ad550
    static void Construct();
    // XP2 declaration 0x26ad670
    bool DistrictsMatch(const GameCore::District::Instance * district1, const GameCore::District::Instance * district2, bool bExactMatch);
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
    Signal<const Map::Plot*, std::int32_t> feature_placed, feature_removed;
    Signal<std::int32_t, const CityView*, const Map::Plot*, WorkerCityID> plot_annexed;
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
    const identity::Rules* rules = nullptr;
    const DistrictRules* district_rules = nullptr;
    const city_transfer::World* world = nullptr;
    const plot_yield::Rules* plots = nullptr;
    const culture_operations::NationalParks* parks = nullptr;
    std::function<std::int32_t(const Object&)> player{};
};

class CityRequirement : public SimpleRequirement {
public:
    explicit CityRequirement(CityQueries queries) : queries_(std::move(queries)) {}
    ~CityRequirement() override;
protected:
    const CityView* Subject() const;
    void Unsubscribe();
    CityQueries queries_;
    std::array<requirements::Unsubscribe, 5> subscriptions_{};
    std::optional<const CityView*> SubjectOrContext() const;
    void SubscribeDistricts(bool functioning, Signal<const WorkerCityID*, bool>::Callback constructed,
                            Signal<const WorkerCityID*>::Callback changed);
};

class CityHasBuilding final : public CityRequirement {
public:
    // Linux XP2 RVA 0x24fff90
    CityHasBuilding(CityQueries queries, std::int32_t building)
        : CityRequirement(std::move(queries)), building_(building) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnBuildingChanged(const CityView&, std::int32_t);
private:
    std::int32_t building_;

public:
    // XP2 declaration 0x23753d0
    static const char * GetTypeName();
    // XP2 declaration 0x23753e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2375620
    // XP2 declaration 0x23756d0
    void Destruct();
};

class CityHasBuildingTier final : public CityRequirement {
public:
    // Linux XP2 RVA 0x262c290
    CityHasBuildingTier(CityQueries queries, std::uint32_t tier)
        : CityRequirement(std::move(queries)), tier_(tier) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnBuildingConstructed(const CityView&, std::int32_t);
    void OnBuildingDestroyed(const CityView&, std::int32_t);
private:
    std::uint32_t tier_;

public:
    // XP2 declaration 0x23f1d00
    static const char * GetTypeName();
    // XP2 declaration 0x23f1d10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f1ef0
    // XP2 declaration 0x23f1f70
    void Destruct();
};

class CityHasDistrict final : public CityRequirement {
public:
    // Linux XP2 RVA 0x25a6c80
    CityHasDistrict(CityQueries queries, std::int32_t type, bool exact = false, bool functioning = true)
        : CityRequirement(std::move(queries)), type_(type), exact_(exact), functioning_(functioning) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
private:
    void Changed(const WorkerCityID*);
    std::int32_t type_;
    bool exact_, functioning_;

public:
    // XP2 declaration 0x23b0340
    static const char * GetTypeName();
    // XP2 declaration 0x23b0350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b0720
    // XP2 declaration 0x23b07f0
    void Destruct();
};

class CityHasXSpecialtyDistricts final : public CityRequirement {
public:
    // Linux XP2 RVA 0x25aba90
    explicit CityHasXSpecialtyDistricts(CityQueries queries, std::int32_t amount_q8 = 0,
                                        bool functioning = true)
        : CityRequirement(std::move(queries)), amount_q8_(amount_q8), functioning_(functioning) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDistrictUpdated(const WorkerCityID*);
private:
    std::int32_t amount_q8_, amount_ = 0;
    bool functioning_;

public:
    // XP2 declaration 0x23b2ac0
    static const char * GetTypeName();
    // XP2 declaration 0x23b2ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b2e60
    // XP2 declaration 0x23b2f30
    void Destruct();
};

class CityHasXPopulation final : public CityRequirement {
public:
    // Linux XP2 RVA 0x25ab260
    explicit CityHasXPopulation(CityQueries queries, std::int32_t amount_q8 = 0)
        : CityRequirement(std::move(queries)), amount_q8_(amount_q8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityPopulationChanged(const CityView*, std::int32_t);
private:
    std::int32_t amount_q8_, amount_ = 0;

public:
    // XP2 declaration 0x23b2830
    static const char * GetTypeName();
    // XP2 declaration 0x23b2840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b2980
    // XP2 declaration 0x23b29e0
    void Destruct();
};

class CityHasFullLoyalty final : public CityRequirement {
public:
    // Linux XP2 RVA 0x25a74b0
    explicit CityHasFullLoyalty(CityQueries queries) : CityRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityLoyaltyScoreChanged(const CityView&);

public:
    // XP2 declaration 0x23b0950
    static const char * GetTypeName();
    // XP2 declaration 0x23b0960
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b0b40
    // XP2 declaration 0x23b0ba0
    void Destruct();
};

class CityHasGarrisonUnit final : public CityRequirement {
public:
    // Linux XP2 RVA 0x25a7d10
    explicit CityHasGarrisonUnit(CityQueries queries, std::int32_t military_formation = -1)
        : CityRequirement(std::move(queries)), formation_(military_formation) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitMoved(const GarrisonUnit&, PlotCoord from, PlotCoord to);
private:
    std::int32_t formation_;
    const GarrisonUnit* moved_ = nullptr;

public:
    // XP2 declaration 0x23b0cd0
    static const char * GetTypeName();
    // XP2 declaration 0x23b0ce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b0e50
    // XP2 declaration 0x23b0eb0
    void Destruct();
};

class CityHasFeature final : public CityRequirement {
public:
    // Linux XP2 RVA 0x2501030
    explicit CityHasFeature(CityQueries queries, std::int32_t feature = -1)
        : CityRequirement(std::move(queries)), feature_(feature) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnFeatureChanged(const Map::Plot*, std::int32_t);
    void OnCityChanged(const CityView*);
    void OnPlotChanged(const Map::Plot*);
private:
    std::int32_t feature_;

public:
    // XP2 declaration 0x2375e20
    static const char * GetTypeName();
    // XP2 declaration 0x2375e30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2376190
    // XP2 declaration 0x2376280
    void Destruct();
};

class CityHasNationalPark final : public CityRequirement {
public:
    // Linux XP2 RVA 0x2501cb0
    explicit CityHasNationalPark(CityQueries queries) : CityRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnNationalParkBuilt(std::int32_t, PlotCoord);

public:
    // XP2 declaration 0x2376590
    static const char * GetTypeName();
    // XP2 declaration 0x23765a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2376660
    // XP2 declaration 0x23766c0
    void Destruct();
};

class CityIsOwnerCapitalContinent final : public CityRequirement {
public:
    // Linux XP2 RVA 0x2503970
    explicit CityIsOwnerCapitalContinent(CityQueries queries) : CityRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCapitalChanged(std::int32_t);

public:
    // XP2 declaration 0x2377270
    static const char * GetTypeName();
    // XP2 declaration 0x2377280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2377360
    // XP2 declaration 0x23773c0
    void Destruct();
};

class CityHasHighAdjacencyDistrict final : public CityRequirement {
public:
    // Linux XP2 RVA 0x25a9a00
    CityHasHighAdjacencyDistrict(CityQueries queries, std::int32_t district, std::int32_t yield,
                                 std::int32_t amount_q8 = 0)
        : CityRequirement(std::move(queries)), district_(district), yield_(yield), amount_q8_(amount_q8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDistrictConstructed(const WorkerCityID*);
    void OnDistrictDestroyed(const WorkerCityID*);
private:
    std::int32_t district_, yield_, amount_q8_, amount_ = 0;

public:
    // XP2 declaration 0x23b1b60
    static const char * GetTypeName();
    // XP2 declaration 0x23b1b70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b1db0
    // XP2 declaration 0x23b1e30
    void Destruct();
};

class CityHasXFeatureType final : public CityRequirement {
public:
    // Linux XP2 RVA 0x25aaa40
    CityHasXFeatureType(CityQueries queries, std::int32_t feature, std::int32_t amount_q8 = 0)
        : CityRequirement(std::move(queries)), feature_(feature), amount_q8_(amount_q8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnConstCityInstancePlayerTypes(const CityView*, std::int32_t);
private:
    std::int32_t feature_, amount_q8_, amount_ = 0;

public:
    // XP2 declaration 0x23b23e0
    static const char * GetTypeName();
    // XP2 declaration 0x23b23f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b2600
    // XP2 declaration 0x23b2680
    void Destruct();
};

class CityHasXTerrainType final : public CityRequirement {
public:
    // Linux XP2 RVA 0x25ac300
    CityHasXTerrainType(CityQueries queries, std::int32_t terrain, std::int32_t amount_q8 = 0,
                        bool hills = false)
        : CityRequirement(std::move(queries)), terrain_(terrain), amount_q8_(amount_q8), hills_(hills) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnConstCityInstancePlayerTypes(const CityView*, std::int32_t);
private:
    std::int32_t terrain_, amount_q8_, amount_ = 0;
    bool hills_;

public:
    // XP2 declaration 0x23b3070
    static const char * GetTypeName();
    // XP2 declaration 0x23b3080
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b32c0
    // XP2 declaration 0x23b3340
    void Destruct();
};

class CityIsPowered final : public CityRequirement {
public:
    // Linux XP2 RVA 0x262cab0
    explicit CityIsPowered(CityQueries queries) : CityRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityPowerChanged(const CityView&, bool);

public:
    // XP2 declaration 0x23f2100
    static const char * GetTypeName();
    // XP2 declaration 0x23f2110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f21d0
    // XP2 declaration 0x23f2230
    void Destruct();
};

} // namespace c6::requirements
