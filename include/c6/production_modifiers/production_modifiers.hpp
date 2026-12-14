#pragma once

#include "xp2/types.hpp"

#include "c6/production.hpp"

namespace c6::city_transfer { struct CityRules; }
namespace c6::production_commands { struct Player; }
namespace c6::found_city { struct Player; }

namespace c6::production_modifiers {

using Index = std::int32_t;

// Resolved argument processor results. Scalar Amount and the Amount list are raw Q8.
struct Arguments {
    Index amount_q8 = 0;
    bool not_specialty = false;
    std::optional<bool> is_wonder{};
    Index district = -1, project = -1, feature = -1;
    std::span<const Index> buildings{}, districts{}, units{}, amounts_q8{};
    Index start_era = -1, end_era = -1, era = -1;
    std::string promotion_class = "XXX_NO_PROMOTION_CLASS_GIVEN_XXX";
    std::string domain{}, unit_domain{}, unit_promotion_class{};
    Index unit = -1, building = -1;
    std::string tag{};
    bool ignore_prereqs = true, include_wonder = true;
    std::optional<Index> yield{}; // Completion effects default to 0, other effects to -1.
    Index unit_production_percent_q8 = 0, building_production_percent_q8 = 0;
    Index civic = -1, tech = -1, improvement = -1;
    bool keep_overflow = true, ban_district_buildings = false;
    bool yield_based_on_appeal = false, must_replace_improvement = false;
    Index unit_promotion_class_index = -1, unit_ability = -1;
};

struct UnitTarget {
    // A present city interface with a null instance still takes priority.
    std::optional<CityBuildQueue*> city{};
    const UnitTraining* player = nullptr;
};

[[nodiscard]] Index GetEra(const TrainingDefinition*, const initialization::Configuration&,
    bool has_context = true);

struct AdjustAllDistrictProductionModifier {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x2344910
    static const char * GetTypeName();
    // XP2 declaration 0x2344920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430fb0
    void Destruct();
    // XP2 declaration 0x246cb10
    static void Construct();
};

struct AdjustRiverDistrictProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x2353ec0
    static const char * GetTypeName();
    // XP2 declaration 0x2353ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432960
    void Destruct();
    // XP2 declaration 0x24aaf20
    static void Construct();
};

struct AdjustRiverWonderProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x2353fa0
    static const char * GetTypeName();
    // XP2 declaration 0x2353fb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432980
    void Destruct();
    // XP2 declaration 0x24ab480
    static void Construct();
};

struct AdjustWonderProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x235cbb0
    static const char * GetTypeName();
    // XP2 declaration 0x235cbc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24338e0
    void Destruct();
    // XP2 declaration 0x24cdbc0
    static void Construct();
};

struct AdjustAllUnitProductionModifier {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x23a1960
    static const char * GetTypeName();
    // XP2 declaration 0x23a1970
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435850
    void Destruct();
    // XP2 declaration 0x25746d0
    static void Construct();
};

struct AdjustAdjacentCityRiverBuildingProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x23cce90
    static const char * GetTypeName();
    // XP2 declaration 0x23ccea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437320
    void Destruct();
    // XP2 declaration 0x25e2e60
    static void Construct();
};

struct AdjustAdjacentCityRiverDistrictProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x23ccf70
    static const char * GetTypeName();
    // XP2 declaration 0x23ccf80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437340
    void Destruct();
    // XP2 declaration 0x25e33c0
    static void Construct();
};

struct AdjustCityStrategicResourceRequirementModifier {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x23cf3c0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf3d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437750
    void Destruct();
    // XP2 declaration 0x25eda60
    static void Construct();
};

struct AdjustAllBuildingProductionModifier {
    Index amount = 0;
    bool is_wonder = true;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x23a1690
    static const char * GetTypeName();
    // XP2 declaration 0x23a16a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435810
    void Destruct();
    // XP2 declaration 0x2573c10
    static void Construct();
};

struct AdjustCityProductionBuilding {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityYields* city) const;
    bool Remove(CityYields* city) const;

public:
    // XP2 declaration 0x2347410
    static const char * GetTypeName();
    // XP2 declaration 0x23474a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24313c0
    void Destruct();
    // XP2 declaration 0x24762e0
    static void Construct();
};

struct AdjustCityProductionDistrict {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityYields* city) const;
    bool Remove(CityYields* city) const;

public:
    // XP2 declaration 0x23474f0
    static const char * GetTypeName();
    // XP2 declaration 0x2347500
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24313e0
    void Destruct();
    // XP2 declaration 0x2476840
    static void Construct();
};

struct AdjustCityProductionUnit {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityYields* city) const;
    bool Remove(CityYields* city) const;

public:
    // XP2 declaration 0x23475d0
    static const char * GetTypeName();
    // XP2 declaration 0x23475e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431400
    void Destruct();
    // XP2 declaration 0x2476da0
    static void Construct();
};

struct AdjustDistrictAdjacentNaturalWonderProduction {
    Index feature = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x23cfcc0
    static const char * GetTypeName();
    // XP2 declaration 0x23cfcd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437850
    void Destruct();
    // XP2 declaration 0x25f0560
    static void Construct();
};

struct AdjustWonderAdjacentNaturalWonderProduction {
    Index feature = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x23d8860
    static const char * GetTypeName();
    // XP2 declaration 0x23d8870
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24386e0
    void Destruct();
    // XP2 declaration 0x2615e60
    static void Construct();
};

struct AdjustDistrictBuildingProduction {
    Index district = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x23cff10
    static const char * GetTypeName();
    // XP2 declaration 0x23cff20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437890
    void Destruct();
    // XP2 declaration 0x25f1020
    static void Construct();
};

struct AdjustAllProjectsProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x2344c00
    static const char * GetTypeName();
    // XP2 declaration 0x2344c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430ff0
    void Destruct();
    // XP2 declaration 0x246d5d0
    static void Construct();
};

struct AdjustSpaceRaceProjectsProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x2354080
    static const char * GetTypeName();
    // XP2 declaration 0x2354090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24329a0
    void Destruct();
    // XP2 declaration 0x24ab9e0
    static void Construct();
};

struct AdjustProjectProduction {
    Index project = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x23a84d0
    static const char * GetTypeName();
    // XP2 declaration 0x23a84e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24363d0
    void Destruct();
    // XP2 declaration 0x2591750
    static void Construct();
};

struct AdjustDistrictProduction {
    Index district = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue);
    bool Remove(CityBuildQueue& queue);

public:
    // XP2 declaration 0x234a880
    static const char * GetTypeName();
    // XP2 declaration 0x234a890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431960
    void Destruct();
    // XP2 declaration 0x2483950
    static void Construct();
};

struct AdjustAllDistrictsProduction {
    Index amount = 0;
    bool not_specialty = false;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x23449f0
    static const char * GetTypeName();
    // XP2 declaration 0x2344a00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430fd0
    void Destruct();
    // XP2 declaration 0x246d070
    static void Construct();
};

struct AdjustBuildingProduction {
    Index amount = 0;
    std::vector<Index> buildings{}, districts{};
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x2344f80
    static const char * GetTypeName();
    // XP2 declaration 0x2344f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431050
    // XP2 declaration 0x2431080
    void Destruct();
    // XP2 declaration 0x246e630
    static void Construct();
};

struct AdjustWonderEraProduction {
    Index amount = 0, start_era = -1, end_era = -1;
    bool is_wonder = false;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue, const initialization::Configuration& config) const;
    bool Remove(CityBuildQueue& queue, const initialization::Configuration& config) const;

public:
    // XP2 declaration 0x235c700
    static const char * GetTypeName();
    // XP2 declaration 0x235c710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24338c0
    void Destruct();
    // XP2 declaration 0x24cd660
    static void Construct();
};

struct AdjustCityAllMilitaryUnitsProduction {
    Index amount = 0, start_era = -1, end_era = -1;
    std::string promotion_class{};
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue, const initialization::Configuration& config) const;
    bool Remove(CityBuildQueue& queue, const initialization::Configuration& config) const;

public:
    // XP2 declaration 0x23459d0
    static const char * GetTypeName();
    // XP2 declaration 0x23459e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431140
    // XP2 declaration 0x2431170
    void Destruct();
    // XP2 declaration 0x2470710
    static void Construct();
};

struct AdjustUnitDomainProduction {
    std::string domain{};
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x2356aa0
    static const char * GetTypeName();
    // XP2 declaration 0x2356ab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432db0
    // XP2 declaration 0x2432de0
    void Destruct();
    // XP2 declaration 0x24b51f0
    static void Construct();
};

struct AdjustCityCorpsArmyProduction {
    Index amount = 0;
    std::string unit_domain{};
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x23463a0
    static const char * GetTypeName();
    // XP2 declaration 0x23463b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431210
    // XP2 declaration 0x2431240
    void Destruct();
    // XP2 declaration 0x2472220
    static void Construct();
};

struct AdjustUnitTagEraProduction {
    std::string unit_promotion_class{};
    Index era = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue, const initialization::Configuration& config) const;
    bool Remove(CityBuildQueue& queue, const initialization::Configuration& config) const;

public:
    // XP2 declaration 0x235b940
    static const char * GetTypeName();
    // XP2 declaration 0x235b950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433770
    // XP2 declaration 0x24337a0
    void Destruct();
    // XP2 declaration 0x24ca5f0
    static void Construct();
};

struct AdjustUnitProduction {
    std::vector<Index> units{}, amounts{};
    bool Initialize(const Arguments& args);
    void AttachModifier(Index);
    void DetachModifier(Index);
    void BeforeUpdate(Index);
    void AfterUpdate(Index);
    [[nodiscard]] bool SupportsRemove() const;
    bool Apply(UnitTarget target) const;
    bool Apply(CityBuildQueue& queue) const;
    bool Apply(const UnitTraining& training) const;
    bool Remove(UnitTarget target) const;
    bool Remove(CityBuildQueue& queue) const;
    bool Remove(const UnitTraining& training) const;

public:
    // XP2 declaration 0x235a210
    static const char * GetTypeName();
    // XP2 declaration 0x235a220
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235a810
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x235a820
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x235a830
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, ::xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x2433520
    // XP2 declaration 0x2433550
    void Destruct();
    // XP2 declaration 0x24c59c0
    static void Construct();
};

struct AdjustExtraUnitCopy {
    Index unit = -1, amount = 0;
    bool Initialize(const Arguments& args);
    void AttachModifier(Index);
    void DetachModifier(Index);
    void BeforeUpdate(Index);
    void AfterUpdate(Index);
    [[nodiscard]] bool SupportsRemove() const;
    bool Apply(UnitTarget target) const;
    bool Apply(CityBuildQueue& queue) const;
    bool Apply(const UnitTraining& training) const;
    bool Remove(UnitTarget target) const;
    bool Remove(CityBuildQueue& queue) const;
    bool Remove(const UnitTraining& training) const;

public:
    // XP2 declaration 0x234b890
    static const char * GetTypeName();
    // XP2 declaration 0x234b8a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234baf0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x234bb00
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x234bb10
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, ::xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x2431b50
    // XP2 declaration 0x2431b60
    void Destruct();
    // XP2 declaration 0x2488490
    static void Construct();
};

struct AdjustExtraUnitCopyTag {
    std::string tag{};
    Index amount = 0;
    bool Initialize(const Arguments& args);
    void AttachModifier(Index);
    void DetachModifier(Index);
    void BeforeUpdate(Index);
    void AfterUpdate(Index);
    [[nodiscard]] bool SupportsRemove() const;
    bool Apply(UnitTarget target) const;
    bool Apply(CityBuildQueue& queue) const;
    bool Apply(const UnitTraining& training) const;
    bool Remove(UnitTarget target) const;
    bool Remove(CityBuildQueue& queue) const;
    bool Remove(const UnitTraining& training) const;

public:
    // XP2 declaration 0x234bb20
    static const char * GetTypeName();
    // XP2 declaration 0x234bb30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234bf40
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x234bf50
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x234bf60
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, ::xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x2431bb0
    // XP2 declaration 0x2431bd0
    void Destruct();
    // XP2 declaration 0x2488a10
    static void Construct();
};

struct GrantCityYieldUnitCreated {
    Index yield = 0, percent = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CompletionYields& city) const;
    bool Remove(CompletionYields& city) const;

public:
    // XP2 declaration 0x2369f70
    static const char * GetTypeName();
    // XP2 declaration 0x2369f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434410
    void Destruct();
    // XP2 declaration 0x24e3f00
    static void Construct();
};

struct GrantCityYieldBuildingCreated {
    Index yield = 0, percent = 0;
    bool include_wonder = true;
    bool Initialize(const Arguments& args);
    bool Apply(CompletionYields& city, wonders::Construction& wonders) const;
    bool Remove(CompletionYields& city, wonders::Construction& wonders) const;

public:
    // XP2 declaration 0x2369de0
    static const char * GetTypeName();
    // XP2 declaration 0x2369df0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24343f0
    void Destruct();
    // XP2 declaration 0x24e39a0
    static void Construct();
};

struct GrantFreeBuilding {
    Index building = -1;
    bool ignore_prereqs = true;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236a150
    static const char * GetTypeName();
    // XP2 declaration 0x236a160
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434450
    void Destruct();
    // XP2 declaration 0x24e49c0
    static void Construct();
};

struct GrantFreeBuildingIgnore {
    Index building = -1;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236a2d0
    static const char * GetTypeName();
    // XP2 declaration 0x236a2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434470
    void Destruct();
    // XP2 declaration 0x24e4f20
    static void Construct();
};

struct GrantFreeCheapestBuilding {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    [[nodiscard]] static bool MatchesCivic(std::uint32_t candidate, std::uint32_t hash);
    [[nodiscard]] static bool MatchesTech(std::uint32_t candidate, std::uint32_t hash);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236a420
    static const char * GetTypeName();
    // XP2 declaration 0x236a430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434490
    void Destruct();
    // XP2 declaration 0x24e5480
    static void Construct();
};

struct AdjustCityExtraDistricts {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(DistrictProduction& city) const;
    bool Remove(DistrictProduction& city) const;

public:
    // XP2 declaration 0x23468a0
    static const char * GetTypeName();
    // XP2 declaration 0x23468b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431280
    void Destruct();
    // XP2 declaration 0x2472cf0
    static void Construct();
};

struct AdjustPlayerUnitProjectPercent {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(production_commands::Player& player) const;
    bool Remove(production_commands::Player& player) const;

public:
    // XP2 declaration 0x23a82e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a82f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436390
    void Destruct();
    // XP2 declaration 0x2590c50
    static void Construct();
};

struct AdjustPlayerUnitWonderPercent {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(production_commands::Player& player) const;
    bool Remove(production_commands::Player& player) const;

public:
    // XP2 declaration 0x2351f60
    static const char * GetTypeName();
    // XP2 declaration 0x2351f70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24325f0
    void Destruct();
    // XP2 declaration 0x24a2ce0
    static void Construct();
};

struct AdjustValidFeaturesDistricts {
    Index district = -1, feature = -1;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

public:
    // XP2 declaration 0x235c260
    static const char * GetTypeName();
    // XP2 declaration 0x235c270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433840
    void Destruct();
    // XP2 declaration 0x24cc0e0
    static void Construct();
};

struct AdjustDistrictPrereq {
    Index district = -1, civic = -1, tech = -1;
    bool Initialize(const Arguments& args);
    bool Apply(PlayerDistrictProduction& player) const;
    bool Remove(PlayerDistrictProduction& player) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x23d0050
    static const char * GetTypeName();
    // XP2 declaration 0x23d0060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24378b0
    void Destruct();
    // XP2 declaration 0x25f1580
    static void Construct();
};

struct PlayerAdjustEnvoysNonSpecialty {
    Index amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;

public:
    // XP2 declaration 0x236fdb0
    static const char * GetTypeName();
    // XP2 declaration 0x236fdc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434b80
    void Destruct();
    // XP2 declaration 0x24f5670
    static void Construct();
};

struct PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed {
    bool Initialize(const Arguments&);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;

public:
    // XP2 declaration 0x236ff90
    static const char * GetTypeName();
    // XP2 declaration 0x236ffa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434bc0
    void Destruct();
    // XP2 declaration 0x24f6120
    static void Construct();
};

struct PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept {
    Index district = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;

public:
    // XP2 declaration 0x2370010
    static const char * GetTypeName();
    // XP2 declaration 0x2370020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434be0
    void Destruct();
    // XP2 declaration 0x24f6680
    static void Construct();
};

struct PlayerAdjustSpecificDistrictGrantEnvoys {
    Index district = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;

public:
    // XP2 declaration 0x2370220
    static const char * GetTypeName();
    // XP2 declaration 0x2370230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434c20
    void Destruct();
    // XP2 declaration 0x24f7130
    static void Construct();
};

struct PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass {
    Index district = -1, promotion_class = -1, ability = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;

public:
    // XP2 declaration 0x23707f0
    static const char * GetTypeName();
    // XP2 declaration 0x2370800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434ca0
    void Destruct();
    // XP2 declaration 0x24f86b0
    static void Construct();
};

struct PlayerDistrictCreateUnit {
    Index district = -1, unit = -1;
    bool Initialize(const Arguments& args);
    bool Apply(PlayerDistrictProduction& player);
    bool Remove(PlayerDistrictProduction& player) const;

public:
    // XP2 declaration 0x2370990
    static const char * GetTypeName();
    // XP2 declaration 0x23709a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434cc0
    void Destruct();
    // XP2 declaration 0x24f8c10
    static void Construct();
};

struct PlayerDistrictCreateYield {
    Index yield = -1, district = -1, amount = 0, improvement = -1;
    bool per_appeal = false, require_improvement = false;
    bool Initialize(const Arguments& args);
    bool Apply(PlayerDistrictProduction& player) const;
    bool Remove(PlayerDistrictProduction& player) const;

public:
    // XP2 declaration 0x2370b40
    static const char * GetTypeName();
    // XP2 declaration 0x2370b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434ce0
    void Destruct();
    // XP2 declaration 0x24f9160
    static void Construct();
};

struct PlayerUnitBuildDisabled {
    Index unit = -1;
    bool Initialize(const Arguments& args);
    bool Apply(PlayerUnitProduction& player) const;
    bool Remove(PlayerUnitProduction& player) const;

public:
    // XP2 declaration 0x23aec80
    static const char * GetTypeName();
    // XP2 declaration 0x23aec90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436e10
    void Destruct();
    // XP2 declaration 0x25a24d0
    static void Construct();
};

struct AdjustPlayerBuffUnitProductionYield {
    PurchaseYield yield = PurchaseYield::none;
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(PlayerUnitProduction& player) const;
    bool Remove(PlayerUnitProduction& player) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x23d2e10
    static const char * GetTypeName();
    // XP2 declaration 0x23d2e20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437d20
    void Destruct();
    // XP2 declaration 0x25fcf10
    static void Construct();
};

struct AdjustPlayerBanCityProduction {
    Index building = -1, district = -1, project = -1;
    bool ban_district_buildings = false;
    bool Initialize(const Arguments& args);
    bool Apply(city_transfer::CityRules& rules, found_city::Player& cities) const;
    bool Remove(city_transfer::CityRules& rules, found_city::Player& cities) const;

public:
    // XP2 declaration 0x23d2800
    static const char * GetTypeName();
    // XP2 declaration 0x23d2810
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437c80
    void Destruct();
    // XP2 declaration 0x25fb430
    static void Construct();
};

struct GrantProductionInCity {
    Index amount = 0;
    bool keep_overflow = true;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue, const ProductionRules& rules) const;
    bool Remove(CityBuildQueue& queue) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236c620
    static const char * GetTypeName();
    // XP2 declaration 0x236c630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434770
    void Destruct();
    // XP2 declaration 0x24ec770
    static void Construct();
};

} // namespace c6::production_modifiers
