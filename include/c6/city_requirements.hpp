#pragma once

#include "c6/identity.hpp"
#include "c6/requirements.hpp"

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

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Rules::Districts::Shared::Instance
public:
    // XP2 declaration 0x26ad550
    DistrictRules();
    // XP2 declaration 0x26ad670
    bool DistrictsMatch(const GameCore::District::Instance * district1, const GameCore::District::Instance * district2, bool bExactMatch);
#endif // XP2 scaffold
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
    CityHasBuilding(CityQueries queries, std::int32_t building)
        : CityRequirement(std::move(queries)), building_(building) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnBuildingChanged(const CityView&, std::int32_t);
private:
    std::int32_t building_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasBuilding
public:
    // XP2 declaration 0x24fff90
    CityHasBuilding();
    // XP2 declaration 0x2375620
    // XP2 declaration 0x23756d0
    virtual ~CityHasBuilding();  // virtual slot 0
    // XP2 declaration 0x23753d0
    static const char * GetTypeName();
    // XP2 declaration 0x23753e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasBuildingTier
public:
    // XP2 declaration 0x262c290
    CityHasBuildingTier();
    // XP2 declaration 0x23f1ef0
    // XP2 declaration 0x23f1f70
    virtual ~CityHasBuildingTier();  // virtual slot 0
    // XP2 declaration 0x23f1d00
    static const char * GetTypeName();
    // XP2 declaration 0x23f1d10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasDistrict
public:
    // XP2 declaration 0x25a6c80
    CityHasDistrict();
    // XP2 declaration 0x23b0720
    // XP2 declaration 0x23b07f0
    virtual ~CityHasDistrict();  // virtual slot 0
    // XP2 declaration 0x23b0340
    static const char * GetTypeName();
    // XP2 declaration 0x23b0350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXSpecialtyDistricts
public:
    // XP2 declaration 0x25aba90
    CityHasXSpecialtyDistricts();
    // XP2 declaration 0x23b2e60
    // XP2 declaration 0x23b2f30
    virtual ~CityHasXSpecialtyDistricts();  // virtual slot 0
    // XP2 declaration 0x23b2ac0
    static const char * GetTypeName();
    // XP2 declaration 0x23b2ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXPopulation
public:
    // XP2 declaration 0x25ab260
    CityHasXPopulation();
    // XP2 declaration 0x23b2980
    // XP2 declaration 0x23b29e0
    virtual ~CityHasXPopulation();  // virtual slot 0
    // XP2 declaration 0x23b2830
    static const char * GetTypeName();
    // XP2 declaration 0x23b2840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class CityHasFullLoyalty final : public CityRequirement {
public:
    using CityRequirement::CityRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityLoyaltyScoreChanged(const CityView&);

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasFullLoyalty
public:
    // XP2 declaration 0x25a74b0
    CityHasFullLoyalty();
    // XP2 declaration 0x23b0b40
    // XP2 declaration 0x23b0ba0
    virtual ~CityHasFullLoyalty();  // virtual slot 0
    // XP2 declaration 0x23b0950
    static const char * GetTypeName();
    // XP2 declaration 0x23b0960
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasGarrisonUnit
public:
    // XP2 declaration 0x25a7d10
    CityHasGarrisonUnit();
    // XP2 declaration 0x23b0e50
    // XP2 declaration 0x23b0eb0
    virtual ~CityHasGarrisonUnit();  // virtual slot 0
    // XP2 declaration 0x23b0cd0
    static const char * GetTypeName();
    // XP2 declaration 0x23b0ce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class CityHasFeature final : public CityRequirement {
public:
    explicit CityHasFeature(CityQueries queries, std::int32_t feature = -1)
        : CityRequirement(std::move(queries)), feature_(feature) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnFeatureChanged(const Map::Plot*, std::int32_t);
    void OnCityChanged(const CityView*);
    void OnPlotChanged(const Map::Plot*);
private:
    std::int32_t feature_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasFeature
public:
    // XP2 declaration 0x2501030
    CityHasFeature();
    // XP2 declaration 0x2376190
    // XP2 declaration 0x2376280
    virtual ~CityHasFeature();  // virtual slot 0
    // XP2 declaration 0x2375e20
    static const char * GetTypeName();
    // XP2 declaration 0x2375e30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class CityHasNationalPark final : public CityRequirement {
public:
    using CityRequirement::CityRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnNationalParkBuilt(std::int32_t, PlotCoord);

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasNationalPark
public:
    // XP2 declaration 0x2501cb0
    CityHasNationalPark();
    // XP2 declaration 0x2376660
    // XP2 declaration 0x23766c0
    virtual ~CityHasNationalPark();  // virtual slot 0
    // XP2 declaration 0x2376590
    static const char * GetTypeName();
    // XP2 declaration 0x23765a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class CityIsOwnerCapitalContinent final : public CityRequirement {
public:
    using CityRequirement::CityRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCapitalChanged(std::int32_t);

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityIsOwnerCapitalContinent
public:
    // XP2 declaration 0x2503970
    CityIsOwnerCapitalContinent();
    // XP2 declaration 0x2377360
    // XP2 declaration 0x23773c0
    virtual ~CityIsOwnerCapitalContinent();  // virtual slot 0
    // XP2 declaration 0x2377270
    static const char * GetTypeName();
    // XP2 declaration 0x2377280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class CityHasHighAdjacencyDistrict final : public CityRequirement {
public:
    CityHasHighAdjacencyDistrict(CityQueries queries, std::int32_t district, std::int32_t yield,
                                 std::int32_t amount_q8 = 0)
        : CityRequirement(std::move(queries)), district_(district), yield_(yield), amount_q8_(amount_q8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDistrictConstructed(const WorkerCityID*);
    void OnDistrictDestroyed(const WorkerCityID*);
private:
    std::int32_t district_, yield_, amount_q8_, amount_ = 0;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasHighAdjacencyDistrict
public:
    // XP2 declaration 0x25a9a00
    CityHasHighAdjacencyDistrict();
    // XP2 declaration 0x23b1db0
    // XP2 declaration 0x23b1e30
    virtual ~CityHasHighAdjacencyDistrict();  // virtual slot 0
    // XP2 declaration 0x23b1b60
    static const char * GetTypeName();
    // XP2 declaration 0x23b1b70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class CityHasXFeatureType final : public CityRequirement {
public:
    CityHasXFeatureType(CityQueries queries, std::int32_t feature, std::int32_t amount_q8 = 0)
        : CityRequirement(std::move(queries)), feature_(feature), amount_q8_(amount_q8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnConstCityInstancePlayerTypes(const CityView*, std::int32_t);
private:
    std::int32_t feature_, amount_q8_, amount_ = 0;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXFeatureType
public:
    // XP2 declaration 0x25aaa40
    CityHasXFeatureType();
    // XP2 declaration 0x23b2600
    // XP2 declaration 0x23b2680
    virtual ~CityHasXFeatureType();  // virtual slot 0
    // XP2 declaration 0x23b23e0
    static const char * GetTypeName();
    // XP2 declaration 0x23b23f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class CityHasXTerrainType final : public CityRequirement {
public:
    CityHasXTerrainType(CityQueries queries, std::int32_t terrain, std::int32_t amount_q8 = 0,
                        bool hills = false)
        : CityRequirement(std::move(queries)), terrain_(terrain), amount_q8_(amount_q8), hills_(hills) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnConstCityInstancePlayerTypes(const CityView*, std::int32_t);
private:
    std::int32_t terrain_, amount_q8_, amount_ = 0;
    bool hills_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXTerrainType
public:
    // XP2 declaration 0x25ac300
    CityHasXTerrainType();
    // XP2 declaration 0x23b32c0
    // XP2 declaration 0x23b3340
    virtual ~CityHasXTerrainType();  // virtual slot 0
    // XP2 declaration 0x23b3070
    static const char * GetTypeName();
    // XP2 declaration 0x23b3080
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class CityIsPowered final : public CityRequirement {
public:
    using CityRequirement::CityRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityPowerChanged(const CityView&, bool);

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityIsPowered
public:
    // XP2 declaration 0x262cab0
    CityIsPowered();
    // XP2 declaration 0x23f21d0
    // XP2 declaration 0x23f2230
    virtual ~CityIsPowered();  // virtual slot 0
    // XP2 declaration 0x23f2100
    static const char * GetTypeName();
    // XP2 declaration 0x23f2110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Rules::Districts::Instance
namespace GameCore::Rules::Districts {
class Instance : public GameCore::Rules::Districts::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2be2d50
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2be2c50
    Instance();
    // XP2 declaration 0x2be2c20
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2be2c40
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2be2d70
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2be2cc0
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2be2c80
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2be2c90
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
protected:
    uint m_uiLastReadVersion;  // offset 0x8
};
}
#endif // XP2 scaffold
