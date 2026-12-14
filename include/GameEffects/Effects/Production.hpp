#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityEffect.hpp"
#include "Types/Vector.hpp"
#include "GameCore/City/BuildQueue.hpp"

#include <string>

namespace Simulation::CityTransfer { struct CityRules; }
namespace Simulation::ProductionCommands { struct Player; }
namespace Simulation::FoundCity { struct Player; }

namespace Simulation::ProductionModifiers {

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
    std::optional<GameCore::City::BuildQueue*> city{};
    const UnitTraining* player = nullptr;
};

[[nodiscard]] Index GetEra(const TrainingDefinition*, const GameCore::Configuration::Game::Instance&,
    bool has_context = true);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2430fb0
struct AdjustAllDistrictProductionModifier {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246cb10
    static void Construct();
};

// Linux XP2 RVA 0x2432960
struct AdjustRiverDistrictProduction {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24aaf20
    static void Construct();
};

// Linux XP2 RVA 0x2432980
struct AdjustRiverWonderProduction {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ab480
    static void Construct();
};

// Linux XP2 RVA 0x24338e0
struct AdjustWonderProduction {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24cdbc0
    static void Construct();
};

// Linux XP2 RVA 0x2435850
struct AdjustAllUnitProductionModifier {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25746d0
    static void Construct();
};

// Linux XP2 RVA 0x2437320
struct AdjustAdjacentCityRiverBuildingProduction {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e2e60
    static void Construct();
};

// Linux XP2 RVA 0x2437340
struct AdjustAdjacentCityRiverDistrictProduction {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e33c0
    static void Construct();
};

// Linux XP2 RVA 0x2437750
struct AdjustCityStrategicResourceRequirementModifier {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25eda60
    static void Construct();
};

// Linux XP2 RVA 0x2435810
struct AdjustAllBuildingProductionModifier {
    Simulation::ProductionModifiers::Index amount = 0;
    bool is_wonder = true;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2573c10
    static void Construct();
};

// Linux XP2 RVA 0x24313c0
struct AdjustCityProductionBuilding {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(Simulation::CityYields* city) const;
    bool Remove(Simulation::CityYields* city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24762e0
    static void Construct();
};

// Linux XP2 RVA 0x24313e0
struct AdjustCityProductionDistrict {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(Simulation::CityYields* city) const;
    bool Remove(Simulation::CityYields* city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2476840
    static void Construct();
};

// Linux XP2 RVA 0x2431400
struct AdjustCityProductionUnit {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(Simulation::CityYields* city) const;
    bool Remove(Simulation::CityYields* city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2476da0
    static void Construct();
};

// Linux XP2 RVA 0x2437850
struct AdjustDistrictAdjacentNaturalWonderProduction {
    Simulation::ProductionModifiers::Index feature = -1, amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f0560
    static void Construct();
};

// Linux XP2 RVA 0x24386e0
struct AdjustWonderAdjacentNaturalWonderProduction {
    Simulation::ProductionModifiers::Index feature = -1, amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2615e60
    static void Construct();
};

// Linux XP2 RVA 0x2437890
struct AdjustDistrictBuildingProduction {
    Simulation::ProductionModifiers::Index district = -1, amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f1020
    static void Construct();
};

// Linux XP2 RVA 0x2430ff0
struct AdjustAllProjectsProduction {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246d5d0
    static void Construct();
};

// Linux XP2 RVA 0x24329a0
struct AdjustSpaceRaceProjectsProduction {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ab9e0
    static void Construct();
};

// Linux XP2 RVA 0x24363d0
struct AdjustProjectProduction {
    Simulation::ProductionModifiers::Index project = -1, amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2591750
    static void Construct();
};

// Linux XP2 RVA 0x2431960
struct AdjustDistrictProduction {
    Simulation::ProductionModifiers::Index district = -1, amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue);
    bool Remove(GameCore::City::BuildQueue& queue);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2483950
    static void Construct();
};

// Linux XP2 RVA 0x2430fd0
struct AdjustAllDistrictsProduction {
    Simulation::ProductionModifiers::Index amount = 0;
    bool not_specialty = false;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246d070
    static void Construct();
};

// Linux XP2 RVA 0x2431050 0x2431080
struct AdjustBuildingProduction : CityEffect {
    AdjustBuildingProduction();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1, 0>> m_Buildings;
    int m_ProductionModifier;
    Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1, 0>> m_Districts;
};

// Linux XP2 RVA 0x24338c0
struct AdjustWonderEraProduction {
    Simulation::ProductionModifiers::Index amount = 0, start_era = -1, end_era = -1;
    bool is_wonder = false;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config) const;
    bool Remove(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24cd660
    static void Construct();
};

// Linux XP2 RVA 0x2431140 0x2431170
struct AdjustCityAllMilitaryUnitsProduction {
    Simulation::ProductionModifiers::Index amount = 0, start_era = -1, end_era = -1;
    std::string promotion_class{};
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config) const;
    bool Remove(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2470710
    static void Construct();
};

// Linux XP2 RVA 0x2432db0 0x2432de0
struct AdjustUnitDomainProduction {
    std::string domain{};
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b51f0
    static void Construct();
};

// Linux XP2 RVA 0x2431210 0x2431240
struct AdjustCityCorpsArmyProduction {
    Simulation::ProductionModifiers::Index amount = 0;
    std::string unit_domain{};
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2472220
    static void Construct();
};

// Linux XP2 RVA 0x2433770 0x24337a0
struct AdjustUnitTagEraProduction {
    std::string unit_promotion_class{};
    Simulation::ProductionModifiers::Index era = -1, amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config) const;
    bool Remove(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ca5f0
    static void Construct();
};

// Linux XP2 RVA 0x2433520 0x2433550
struct AdjustUnitProduction {
    std::vector<Simulation::ProductionModifiers::Index> units{}, amounts{};
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    void AttachModifier(Simulation::ProductionModifiers::Index);
    void DetachModifier(Simulation::ProductionModifiers::Index);
    void BeforeUpdate(Simulation::ProductionModifiers::Index);
    void AfterUpdate(Simulation::ProductionModifiers::Index);
    [[nodiscard]] bool SupportsRemove() const;
    bool Apply(Simulation::ProductionModifiers::UnitTarget target) const;
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Apply(const Simulation::UnitTraining& training) const;
    bool Remove(Simulation::ProductionModifiers::UnitTarget target) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;
    bool Remove(const Simulation::UnitTraining& training) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235a810
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
    // XP2 declaration 0x24c59c0
    static void Construct();
};

// Linux XP2 RVA 0x2431b50 0x2431b60
struct AdjustExtraUnitCopy {
    Simulation::ProductionModifiers::Index unit = -1, amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    void AttachModifier(Simulation::ProductionModifiers::Index);
    void DetachModifier(Simulation::ProductionModifiers::Index);
    void BeforeUpdate(Simulation::ProductionModifiers::Index);
    void AfterUpdate(Simulation::ProductionModifiers::Index);
    [[nodiscard]] bool SupportsRemove() const;
    bool Apply(Simulation::ProductionModifiers::UnitTarget target) const;
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Apply(const Simulation::UnitTraining& training) const;
    bool Remove(Simulation::ProductionModifiers::UnitTarget target) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;
    bool Remove(const Simulation::UnitTraining& training) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234baf0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
    // XP2 declaration 0x2488490
    static void Construct();
};

// Linux XP2 RVA 0x2431bb0 0x2431bd0
struct AdjustExtraUnitCopyTag {
    std::string tag{};
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    void AttachModifier(Simulation::ProductionModifiers::Index);
    void DetachModifier(Simulation::ProductionModifiers::Index);
    void BeforeUpdate(Simulation::ProductionModifiers::Index);
    void AfterUpdate(Simulation::ProductionModifiers::Index);
    [[nodiscard]] bool SupportsRemove() const;
    bool Apply(Simulation::ProductionModifiers::UnitTarget target) const;
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Apply(const Simulation::UnitTraining& training) const;
    bool Remove(Simulation::ProductionModifiers::UnitTarget target) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;
    bool Remove(const Simulation::UnitTraining& training) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234bf40
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
    // XP2 declaration 0x2488a10
    static void Construct();
};

// Linux XP2 RVA 0x2434410
struct GrantCityYieldUnitCreated {
    Simulation::ProductionModifiers::Index yield = 0, percent = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(Simulation::CompletionYields& city) const;
    bool Remove(Simulation::CompletionYields& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e3f00
    static void Construct();
};

// Linux XP2 RVA 0x24343f0
struct GrantCityYieldBuildingCreated {
    Simulation::ProductionModifiers::Index yield = 0, percent = 0;
    bool include_wonder = true;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(Simulation::CompletionYields& city, Simulation::Wonders::Construction& wonders) const;
    bool Remove(Simulation::CompletionYields& city, Simulation::Wonders::Construction& wonders) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e39a0
    static void Construct();
};

// Linux XP2 RVA 0x2434450
struct GrantFreeBuilding {
    Simulation::ProductionModifiers::Index building = -1;
    bool ignore_prereqs = true;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e49c0
    static void Construct();
};

// Linux XP2 RVA 0x2434470
struct GrantFreeBuildingIgnore {
    Simulation::ProductionModifiers::Index building = -1;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e4f20
    static void Construct();
};

// Linux XP2 RVA 0x2434490
struct GrantFreeCheapestBuilding {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    [[nodiscard]] static bool MatchesCivic(std::uint32_t candidate, std::uint32_t hash);
    [[nodiscard]] static bool MatchesTech(std::uint32_t candidate, std::uint32_t hash);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e5480
    static void Construct();
};

// Linux XP2 RVA 0x2431280
struct AdjustCityExtraDistricts {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::Districts& city) const;
    bool Remove(GameCore::City::Districts& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2472cf0
    static void Construct();
};

// Linux XP2 RVA 0x2436390
struct AdjustPlayerUnitProjectPercent {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(Simulation::ProductionCommands::Player& player) const;
    bool Remove(Simulation::ProductionCommands::Player& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2590c50
    static void Construct();
};

// Linux XP2 RVA 0x24325f0
struct AdjustPlayerUnitWonderPercent {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(Simulation::ProductionCommands::Player& player) const;
    bool Remove(Simulation::ProductionCommands::Player& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a2ce0
    static void Construct();
};

// Linux XP2 RVA 0x2433840
struct AdjustValidFeaturesDistricts {
    Simulation::ProductionModifiers::Index district = -1, feature = -1;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24cc0e0
    static void Construct();
};

// Linux XP2 RVA 0x24378b0
struct AdjustDistrictPrereq {
    Simulation::ProductionModifiers::Index district = -1, civic = -1, tech = -1;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::Player::Districts& player) const;
    bool Remove(GameCore::Player::Districts& player) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f1580
    static void Construct();
};

// Linux XP2 RVA 0x2434b80
struct PlayerAdjustEnvoysNonSpecialty {
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments&);
    bool Apply(GameCore::Player::Districts&) const;
    bool Remove(GameCore::Player::Districts&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f5670
    static void Construct();
};

// Linux XP2 RVA 0x2434bc0
struct PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed {
    bool Initialize(const Simulation::ProductionModifiers::Arguments&);
    bool Apply(GameCore::Player::Districts&) const;
    bool Remove(GameCore::Player::Districts&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f6120
    static void Construct();
};

// Linux XP2 RVA 0x2434be0
struct PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept {
    Simulation::ProductionModifiers::Index district = -1;
    bool Initialize(const Simulation::ProductionModifiers::Arguments&);
    bool Apply(GameCore::Player::Districts&) const;
    bool Remove(GameCore::Player::Districts&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f6680
    static void Construct();
};

// Linux XP2 RVA 0x2434c20
struct PlayerAdjustSpecificDistrictGrantEnvoys {
    Simulation::ProductionModifiers::Index district = -1, amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments&);
    bool Apply(GameCore::Player::Districts&) const;
    bool Remove(GameCore::Player::Districts&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f7130
    static void Construct();
};

// Linux XP2 RVA 0x2434ca0
struct PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass {
    Simulation::ProductionModifiers::Index district = -1, promotion_class = -1, ability = -1;
    bool Initialize(const Simulation::ProductionModifiers::Arguments&);
    bool Apply(GameCore::Player::Districts&) const;
    bool Remove(GameCore::Player::Districts&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f86b0
    static void Construct();
};

// Linux XP2 RVA 0x2434cc0
struct PlayerDistrictCreateUnit {
    Simulation::ProductionModifiers::Index district = -1, unit = -1;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::Player::Districts& player);
    bool Remove(GameCore::Player::Districts& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f8c10
    static void Construct();
};

// Linux XP2 RVA 0x2434ce0
struct PlayerDistrictCreateYield {
    Simulation::ProductionModifiers::Index yield = -1, district = -1, amount = 0, improvement = -1;
    bool per_appeal = false, require_improvement = false;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::Player::Districts& player) const;
    bool Remove(GameCore::Player::Districts& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f9160
    static void Construct();
};

// Linux XP2 RVA 0x2436e10
struct PlayerUnitBuildDisabled {
    Simulation::ProductionModifiers::Index unit = -1;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(Simulation::PlayerUnitProduction& player) const;
    bool Remove(Simulation::PlayerUnitProduction& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a24d0
    static void Construct();
};

// Linux XP2 RVA 0x2437d20
struct AdjustPlayerBuffUnitProductionYield {
    Simulation::PurchaseYield yield = Simulation::PurchaseYield::none;
    Simulation::ProductionModifiers::Index amount = 0;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(Simulation::PlayerUnitProduction& player) const;
    bool Remove(Simulation::PlayerUnitProduction& player) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fcf10
    static void Construct();
};

// Linux XP2 RVA 0x2437c80
struct AdjustPlayerBanCityProduction {
    Simulation::ProductionModifiers::Index building = -1, district = -1, project = -1;
    bool ban_district_buildings = false;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(Simulation::CityTransfer::CityRules& rules, Simulation::FoundCity::Player& cities) const;
    bool Remove(Simulation::CityTransfer::CityRules& rules, Simulation::FoundCity::Player& cities) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fb430
    static void Construct();
};

// Linux XP2 RVA 0x2434770
struct GrantProductionInCity {
    Simulation::ProductionModifiers::Index amount = 0;
    bool keep_overflow = true;
    bool Initialize(const Simulation::ProductionModifiers::Arguments& args);
    bool Apply(GameCore::City::BuildQueue& queue, const Simulation::ProductionRules& rules) const;
    bool Remove(GameCore::City::BuildQueue& queue) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ec770
    static void Construct();
};

} // namespace GameEffects::Effects
