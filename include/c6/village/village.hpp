#pragma once

#include "xp2/types.hpp"

#include "c6/espionage.hpp"
#include "c6/influence/influence.hpp"
#include "c6/initialization/starting_grants.hpp"
#include "c6/stockpile.hpp"

#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string_view>
#include <vector>

namespace c6 {
struct CityTraining;
struct DistrictProduction;
struct UnitTraining;
namespace builder { struct World; }
namespace congress { struct Player; }
namespace found_city { struct Record; }
namespace harvest { struct World; }
namespace plot_yield { struct Rules; }
namespace player_effects { struct Bonuses; }
namespace relics { struct Player; }
namespace stats { struct Training; }
namespace trade { struct Manager; }
namespace unit_lifetime { struct Manager; }
}

namespace c6::village {

using Int = std::int32_t;
using Hash = std::uint32_t;
using Unit = initialization::StartingUnit;

struct Experience {
    UnitExperience& state;
    bool can_earn = true;
    std::optional<bool> xp2_can_earn{};
    Int& general_q8 = state.general_q8;
    Int& attacking_percent_q8 = state.attacking_q8;
    Int government_bonus = 0;
    const player_effects::Bonuses* bonuses = nullptr;

    [[nodiscard]] bool CanEarnExperience() const;
    [[nodiscard]] Int GetExperienceModifier(bool attacking) const;
};

struct Plot {
    PlotCoord location;
    Int owner = -1;
    Hash city_id = initialization::none;
};

struct GoodyHut;
struct Subject {
    Int player;
    Unit* unit = nullptr;
    Hash city = initialization::none;
    PlotCoord location = initialization::invalid;
};

// One resolved modifier per entry, in definition order. Each attachment
// creates a fresh effect instance and discards its return value.
using Modifier = std::function<bool(GoodyHut&, const Subject&)>;
struct GrantYield {
    Int yield = -1, amount = 0;
    bool scale = false;
    bool Initialize(Int amount_q8 = 0, bool scale_amount = false, Int yield_type = -1);
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;
    bool operator()(GoodyHut&, const Subject&);

public:
    // XP2 declaration 0x236ebd0
    static const char * GetTypeName();
    // XP2 declaration 0x236ebe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434a30
    void Destruct();
    // XP2 declaration 0x24f2550
    static void Construct();
};

struct GrantYieldBasedOnCurrentYieldRate {
    Int grant = -1, base = -1, multiplier_q8 = 0;
    bool Initialize(Int yield_to_grant = -1, Int yield_to_base_on = -1, Int multiplier = 0);
    bool operator()(GoodyHut&, const Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236ed60
    static const char * GetTypeName();
    // XP2 declaration 0x236ed70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434a50
    void Destruct();
    // XP2 declaration 0x24f2af0
    static void Construct();
};

struct AdjustUnitHeal {
    Int amount;
    bool operator()(GoodyHut&, const Subject&) const;
};

struct AdjustUnitGrantExperience {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool operator()(GoodyHut&, const Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x2357bb0
    static const char * GetTypeName();
    // XP2 declaration 0x2357bc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433060
    void Destruct();
    // XP2 declaration 0x24bad50
    static void Construct();
};

struct GrantRelic {
    Int count = 0;
    Hash source = initialization::none;
    bool Initialize(Int amount_q8 = 0, const char* relic_source = "");
    bool Apply(const initialization::Player*, const relics::Player*) const;
    bool operator()(GoodyHut&, const Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236cf20
    static const char * GetTypeName();
    // XP2 declaration 0x236cf30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434860
    void Destruct();
    // XP2 declaration 0x24ee9e0
    static void Construct();
};

struct AdjustPlayerRandomTechnologyBoostGoodyHut {
    Int count = 0;
    Int source = 1;
    bool Initialize(Int amount_q8 = 0, std::string_view source_name = {});
    bool operator()(GoodyHut&, const Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x234fdf0
    static const char * GetTypeName();
    // XP2 declaration 0x234fe00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432310
    void Destruct();
    // XP2 declaration 0x249ba10
    static void Construct();
};

struct AdjustPlayerRandomCivicBoostGoodyHut {
    Int count = 0;
    Int source = 1;
    bool Initialize(Int amount_q8 = 0, std::string_view source_name = {});
    bool operator()(GoodyHut&, const Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x234fc70
    static const char * GetTypeName();
    // XP2 declaration 0x234fc80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24322f0
    void Destruct();
    // XP2 declaration 0x249b4b0
    static void Construct();
};

struct GrantInfluenceToken {
    influence::PlayerInfluence& player;
    Int amount = 0;
    influence::Observer observer{};
    bool Initialize(Int amount_q8 = 0);
    bool operator()(GoodyHut&, const Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236ba10
    static const char * GetTypeName();
    // XP2 declaration 0x236ba20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434650
    void Destruct();
    // XP2 declaration 0x24e91b0
    static void Construct();
};

struct AddFavor {
    congress::Player& player;
    Int amount;
    bool emergency = false;
    bool operator()(GoodyHut&, const Subject&) const;
};

struct GrantPlayerRandomTechnology {
    Int count;
    bool operator()(GoodyHut&, const Subject&) const;
};

struct AdjustMostAdvancedStrategicResourceCount {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;
    ResourceEffects effects{};
    bool operator()(GoodyHut&, const Subject&) const;

public:
    // XP2 declaration 0x23d1eb0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1ec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437b80
    void Destruct();
    // XP2 declaration 0x25f8950
    static void Construct();
};

struct Upgrade {
    builder::World& build;
    unit_lifetime::Manager& lifetime;
    skip_turn::Effects* operations = nullptr;
    std::function<void(Unit&, bool)> set_embarked{};
    std::function<void(Unit&)> processed{};
    Unit* GoodyHutUpgradeUnit(GoodyHut&, Unit*) const;
};

struct AdjustUnitUpgradeGoodyHut {
    const Upgrade& manager;
    Int count = 0;
    bool Initialize(Int amount_q8 = 0);
    bool operator()(GoodyHut&, const Subject&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x235be20
    static const char * GetTypeName();
    // XP2 declaration 0x235be30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24337e0
    void Destruct();
    // XP2 declaration 0x24cb0c0
    static void Construct();
};

using CityRecord = found_city::Record;
struct UnitNearestOwnerCity {
    harvest::World& cities;
    std::function<bool(CityRecord&)> apply;
    bool GetItems(const Subject&, std::vector<CityRecord*>&) const;
    bool operator()(GoodyHut&, const Subject&) const;
};

struct AdjustCityPopulation {
    Int amount = 0;
    std::function<const PopulationEffects*(CityRecord&)> effects{};
    bool Initialize(Int amount_q8 = 0);
    bool operator()(CityRecord&) const;
    bool Remove(CityRecord&) const;

public:
    // XP2 declaration 0x2347330
    static const char * GetTypeName();
    // XP2 declaration 0x2347340
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24313a0
    void Destruct();
    // XP2 declaration 0x2475d80
    static void Construct();
};

struct TrainingView {
    CityTraining& live;
    const UnitTraining* units;
    const DistrictProduction* districts = nullptr;
};

struct GrantFreeUnitInCity {
    std::function<TrainingView(CityRecord&)> training;
    Int type = -1, count = 0;
    bool use_replacement = true;
    bool Initialize(Int unit_type = -1, Int amount_q8 = 0, bool allow_unique_override = true);
    bool Remove(CityRecord&) const;
    [[nodiscard]] bool SupportsRemove() const;
    bool operator()(CityRecord&) const;

public:
    // XP2 declaration 0x236b380
    static const char * GetTypeName();
    // XP2 declaration 0x236b390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24345c0
    void Destruct();
    // XP2 declaration 0x24e81b0
    static void Construct();
};

struct GrantFreeUnitByClass {
    std::function<TrainingView(CityRecord&)> training;
    const stats::Training& rules;
    Int promotion_class = -1;
    bool Initialize(Int unit_promotion_class = -1);
    bool Remove(CityRecord&) const;
    [[nodiscard]] bool SupportsRemove() const;
    bool operator()(CityRecord&) const;

public:
    // XP2 declaration 0x236aff0
    static const char * GetTypeName();
    // XP2 declaration 0x236b000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434550
    void Destruct();
    // XP2 declaration 0x24e75b0
    static void Construct();
};

struct SubType {
    Int index, weight; // Global collection index and weight within the parent.
    Int turn = 0, heal = 0;
    bool min_one_city = false, requires_unit = false, upgrade = false, experience = false;
    bool relic = false, trader = false;
    bool city_state = false, strategic_resources = false; // Resolved XP2 extension.
    Hash type_hash = 0, subtype_hash = 0;
    std::vector<Modifier> modifiers{};
};

struct Type {
    Int weight;
    Int improvement = -1; // Unresolved references apply to every improvement.
    std::vector<SubType> subtypes{};
};

struct Report {
    static constexpr Hash type = 0xc08fc0f9;
    Subject target;
    Hash type_hash, subtype_hash;
};

struct GoodyHut {
    GoodyHut(initialization::StartingGrants&, initialization::Player* parent = nullptr);
    initialization::Player* parent;
    initialization::StartingGrants& grants;
    std::vector<Type> types{}; // In GoodyHut collection order.
    std::vector<bool> ignore_turn{}; // StartEra flags by collection index.
    Int owner = -1;
    Hash archive_id = initialization::none;
    bool applying = false;
    std::vector<Int> player_goodies{};

    Int max_hit_points = 100, activation_experience = 5;
    std::set<Int> recon_types{}; // Types whose promotion class is PROMOTION_CLASS_RECON.
    UnitStart* unit_start = nullptr;
    combat::HealthEffects* health_effects = nullptr;
    const relics::Player* relics = nullptr;
    const trade::Manager* trade = nullptr;
    const diplomacy::DiplomaticRelations* relations = nullptr;
    const plot_yield::Rules* plots = nullptr;
    std::map<Int, PlayerResources*> resources{};
    std::function<Experience&(const Unit&)> experience{};
    std::function<void(Unit&)> complete_movement{};
    std::function<void(Unit&, const SubType&)> unit_triggered{};
    std::function<void(const Plot&, const SubType&)> plot_triggered{};
    std::function<void(Report)> report{};

    // Supply the live participant flag if it differs from the configured slot.
    void Initialize(Int player, std::optional<bool> participant = {});
    void Reset();
    void Uninitialize();
    [[nodiscard]] bool GetIgnoreGoodyHutTurn() const;
    [[nodiscard]] Int GetUpgradeUnitTypeForGoodyHut(const Unit*) const;
    [[nodiscard]] bool CanUpgradeUnitWithGoodyHut(const Unit*) const;
    [[nodiscard]] bool IsValid(const SubType&, const Unit*, const Plot*) const;
    [[nodiscard]] const SubType* GetNewType(const Unit*, const Plot*, Int improvement);
    void OnUnitGoodyHutTriggered_AttachGameEffects(Unit*, const SubType*);
    void OnPlotGoodyHutTriggered_AttachGameEffects(const Plot*, const SubType*);
    void GrantRandomTechs(Int player, Int count);
    void ApplyGoodyHut(Unit*, const Plot*, Int improvement);

public:
    // XP2 declaration 0x2b06290
    void Destruct();
};

} // namespace c6::village
