#pragma once

#include "c6/attribute.hpp"
#include "c6/estimates.hpp"
#include "c6/geometry.hpp"
#include "c6/growth.hpp"
#include "c6/slot_order.hpp"
#include "c6/stockpile.hpp"

#include <array>
#include <cstdint>
#include <deque>
#include <functional>
#include <iosfwd>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace c6 {

[[nodiscard]] std::int32_t AdjustWholeForGameSpeed(const Economic& economic, std::int32_t cost);

enum class PurchaseYield : std::int32_t { none = -1, production = 1, gold = 2, faith = 5 };

enum class ProductionKind : std::int32_t { unit, building, district, project };

struct ProductionItem {
    ProductionKind kind;
    std::int32_t index;
    bool operator==(const ProductionItem&) const = default;
};

using BuildFields = std::map<std::uint32_t, std::uint32_t>;
struct ProductionStream;

struct BuildQueueNode {
    ProductionItem item{static_cast<ProductionKind>(-1), -1};
    std::int32_t formation = -1;
    std::int32_t plot = -1; // Resolved order location, separate from the zoning plot.
    std::uint32_t modifiers = 0;
    // The native subtype selects one slot. Operation copies retain all four.
    std::array<std::int32_t, 4> other_types{{-1, -1, -1, -1}};
    std::optional<PlotCoord> raw_location{};
    std::int32_t flags = 0; // Queue flags are separate from operation flags and build modifiers.
    [[nodiscard]] std::int32_t Type(ProductionKind kind) const {
        return item.kind == kind ? item.index : other_types.at(static_cast<std::size_t>(kind));
    }

    // Linux XP2 RVA 0x285ed00
    BuildQueueNode() = default;
    // Linux XP2 RVA 0x270bf00
    BuildQueueNode(const BuildQueueNode&) = default;
    // Linux XP2 RVA 0x270bfe0
    BuildQueueNode(BuildQueueNode&&) noexcept = default;
    // Linux XP2 RVA 0x2861a10
    BuildQueueNode& operator=(BuildQueueNode&&) noexcept = default;
    // Linux XP2 RVA 0x2861b20
    BuildQueueNode& operator=(const BuildQueueNode&) = default;
    BuildQueueNode(ProductionItem target, std::int32_t formation = 0, std::int32_t location = -1)
        : item(target), formation(formation), plot(location) {}
    bool Read(std::istream&);
    bool Write(std::ostream&) const;
    bool ReadParameters(const BuildFields&, const ProductionStream&);
    bool Read(const BuildFields&, const ProductionStream&);
    bool Write(BuildFields&) const;
    [[nodiscard]] ProductionKind GetOrderType() const noexcept;
    [[nodiscard]] std::int32_t GetUnitType() const noexcept;
    [[nodiscard]] std::int32_t GetMilitaryFormationType() const noexcept;
    [[nodiscard]] std::int32_t GetLocation() const noexcept;
    bool operator==(const BuildQueueNode&) const = default;
    [[nodiscard]] std::int32_t GetDistrictType() const noexcept;
    [[nodiscard]] std::int32_t GetProjectType() const noexcept;
    [[nodiscard]] std::int32_t GetBuildingType() const noexcept;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::BuildQueueNode
public:
    // XP2 declaration 0x28608a0
    virtual ~BuildQueueNode();  // virtual slot 0
    // No separate body
    void SetOrderType(GameCore::OrderTypes);
    // XP2 declaration 0x284d210
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
};

enum class BuildInsertMode : std::int32_t {
    replace_all = 1, front = 2, back = 3, insert_at = 4, remove_front = 5,
    remove_back = 6, remove_at = 7, swap = 9, move = 10, replace_at = 11
};

// Failure vectors retain localization keys and arguments (definition
// indices for names) without invoking presentation services.
struct ProductionDiagnostic {
    std::string key;
    std::vector<std::int32_t> arguments{};
    std::optional<std::string> utf8{};
    bool operator==(const ProductionDiagnostic&) const = default;
};

struct ProductionDiagnostics {
    static constexpr std::uint32_t failure = 0x87150719;
    static constexpr std::uint32_t description = 0xa3540d8d, removed_feature = 0x947248c1;
    static constexpr std::uint32_t corps = 0x3652555a, army = 0x5b6ee26b;
    static constexpr std::uint32_t invalid_location = 0x42fe8848;
    static constexpr std::uint32_t warning = 0x65b91e04, mountains = 0x2c755c3a;
    static constexpr std::uint32_t potential_sites = 0xb66e0de5, valid_sites = 0x7341ab55;
    using Plots = std::vector<std::uint32_t>;
    using Messages = std::vector<ProductionDiagnostic>;
    std::map<std::uint32_t, std::variant<Messages, bool, Plots, std::int32_t>> values{};
    // Supply localization to materialize the same string payload as the native vector.
    std::function<std::string(const ProductionDiagnostic&)> to_utf8{};
    void AddString(std::uint32_t key, ProductionDiagnostic);
};

struct BuildParameters : BuildQueueNode {
    void SetType(ProductionKind kind, std::int32_t id) {
        if (item.kind == kind) item.index = id;
        else other_types.at(static_cast<std::size_t>(kind)) = id;
    }
    // Linux XP2 RVA 0x2822960
    void SetBuildingType(std::int32_t id) { SetType(ProductionKind::building, id); }
    // Linux XP2 RVA 0x2822970
    void SetUnitType(std::int32_t id) { SetType(ProductionKind::unit, id); }
    // Linux XP2 RVA 0x2822990
    void SetDistrictType(std::int32_t id) { SetType(ProductionKind::district, id); }
    // Linux XP2 RVA 0x28229a0
    void SetProjectType(std::int32_t id) { SetType(ProductionKind::project, id); }
    // Linux XP2 RVA 0x2822980
    void SetMilitaryFormationType(std::int32_t id) { formation = id; }
    // Linux XP2 RVA 0x2822950
    void SetModifiers(std::uint32_t value) { modifiers = value; }
    // Linux XP2 RVA 0x1fe57c0
    void SetLocation(PlotCoord location, const Map& map) {
        raw_location = location;
        const auto* p = location.IsValid() ? map.GetPlot(location) : nullptr;
        plot = p ? p->index : -1;
    }
    // Linux XP2 RVA 0x28229b0
    BuildParameters() = default;
};

struct BuildOperation {
    std::int32_t operation = -1;
    std::shared_ptr<BuildParameters> parameters{};
    std::uint32_t flags = 0;
    // Linux XP2 RVA 0x1fe6f30
    BuildOperation() = default;
    BuildOperation(const BuildOperation&) = default;
    BuildOperation(BuildOperation&&) noexcept = default;
    // Linux XP2 RVA 0x2d21920
    BuildOperation& operator=(const BuildOperation&) = default;
    BuildOperation& operator=(BuildOperation&&) noexcept = default;

#if 0 // XP2 scaffold
// GameCore::City::Operations::Operation
public:
    // XP2 declaration 0x1fe4b60
    ~BuildOperation();
    // No separate body
    BuildOperation(GameCore::CityOperationTypes);
    // XP2 declaration 0x2824260
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct BuildRequest : BuildOperation {
    BuildInsertMode mode = BuildInsertMode::back;
    std::int32_t index = -1, source = -1;
    bool from_user = false;
    // Linux XP2 RVA 0x1fe4a50
    BuildRequest() = default;
    BuildRequest(const BuildRequest&) = default;
    BuildRequest(BuildRequest&&) noexcept = default;
    // Linux XP2 RVA 0x2d21850
    BuildRequest& operator=(const BuildRequest&) = default;
    BuildRequest& operator=(BuildRequest&&) noexcept = default;

#if 0 // XP2 scaffold
// GameCore::City::Operations::Request
public:
    // No separate body
    BuildRequest(GameCore::CityOperationTypes);
    // No separate body
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct CityBuildQueue;
struct CityOperationManager;
struct PillageEffects;
class Processor;

struct CityOperationHandler {
    std::uint32_t hash;
    bool xp2 = false;
    std::int32_t type = -1;

    void Register(std::int32_t);
    [[nodiscard]] std::int32_t GetType() const;
    [[nodiscard]] std::uint32_t GetHash() const;
    bool MakeRequest(const CityOperationManager&, const BuildFields&, BuildRequest&) const;

#if 0 // XP2 scaffold
// GameCore::City::Operations::BaseHandler
public:
    // XP2 declaration 0x2822940
    CityOperationHandler();
    // XP2 declaration 0x2821690
    // XP2 declaration 0x28216a0
    virtual ~CityOperationHandler();  // virtual slot 0
    // No separate body
    virtual bool CanStart(const GameCore::City::Instance *, const GameCore::City::Operations::Operation &, bool, GameCore::City::Operations::ResultsType *) const = 0;  // virtual slot 4
    // XP2 declaration 0x28215f0
    virtual void Start(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request & kRequest) = 0;  // virtual slot 5
    // No separate body
    virtual bool Write(Serialization::OStream &, const GameCore::City::Operations::Operation &) const = 0;  // virtual slot 7
    // No separate body
    virtual bool Read(Serialization::IStream &, GameCore::City::Operations::Operation &) = 0;  // virtual slot 8
    // XP2 declaration 0x28216d0
    virtual GameCore::SharedParameters::Instance * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 9
    // XP2 declaration 0x28216e0
    virtual const GameCore::SharedParameters::Instance * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 10
    // No separate body
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const = 0;  // virtual slot 11
#endif // XP2 scaffold
};

// A standalone binding represents the standard initialized XP2 registry.
struct CityBuildOperation {
    static constexpr std::uint32_t hash = 0x2c0f4a46;
    const CityOperationManager* manager = nullptr;
    [[nodiscard]] std::int32_t GetOperationType() const;
    static void RegisterBase(CityOperationManager&);
    [[nodiscard]] static std::shared_ptr<BuildParameters> MakeParameters();
    [[nodiscard]] static const BuildParameters* GetParameters(const BuildOperation&);
    [[nodiscard]] static BuildParameters* EditParameters(BuildRequest&);
    static void RegisterXP2(CityOperationManager&);
    bool MakeBuilding(std::int32_t index, BuildRequest&) const;
    bool MakeBuilding(std::int32_t index, std::int32_t plot, BuildRequest&) const;
    bool MakeUnit(std::int32_t index, BuildRequest&) const;
    bool MakeUnit(std::int32_t index, std::int32_t formation, BuildRequest&) const;
    bool MakeDistrict(std::int32_t index, std::int32_t plot, BuildRequest&) const;
    bool MakeProject(std::int32_t index, BuildRequest&) const;
    bool MakeRequest(const CityBuildQueue&, const Map&, const BuildFields&, BuildRequest&) const;
    [[nodiscard]] bool CanStart(const CityBuildQueue&, const BuildRequest&, bool preview = false,
        ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool CanStartBase(const CityBuildQueue&, const BuildRequest&, bool preview = false,
        ProductionDiagnostics* = nullptr) const;
    bool Start(CityBuildQueue&, const BuildRequest&) const;
    bool StartBase(CityBuildQueue&, const BuildRequest&) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Operations::Build
public:
    // XP2 declaration 0x2822a90
    virtual ~CityBuildOperation();  // virtual slot 0
    // XP2 declaration 0x28219d0
    static GameCore::City::Operations::Build * Create();
    // XP2 declaration 0x2821a10
    CityBuildOperation();
    // XP2 declaration 0x2822ab0
    virtual c6::CityBuildOperation::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 9
    // XP2 declaration 0x2822ac0
    virtual const c6::CityBuildOperation::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 10
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::XP2::Build
public:
    // XP2 declaration 0x2824720
    virtual ~CityBuildOperation();  // virtual slot 0
    // XP2 declaration 0x2824330
    static GameCore::City::Operations::XP2::Build * Create();
    // XP2 declaration 0x28243a0
    CityBuildOperation();
#endif // XP2 scaffold
};

// Bound to one city's owner. The return from Add and Start exposes the
// downstream queue result for tests, including failed front checks.
struct CityOperationManager {
    const Processor& turns;
    std::int32_t owner;
    bool paused = false;
    const CityBuildOperation build{this};

    CityOperationManager(const Processor&, std::int32_t owner, bool paused = false);
    CityOperationManager(const CityOperationManager&) = delete;
    void Initialize();
    void Uninitialize();
    void Register(CityOperationHandler);
    void RegisterParameters();
    [[nodiscard]] std::optional<std::uint32_t> FindVariant(const BuildFields&, std::uint32_t key) const;
    [[nodiscard]] CityOperationHandler* GetHandler(std::int32_t);
    [[nodiscard]] const CityOperationHandler* GetHandler(std::int32_t) const;
    [[nodiscard]] CityOperationHandler* GetHandlerFromHash(std::uint32_t);
    [[nodiscard]] const CityOperationHandler* GetHandlerFromHash(std::uint32_t) const;
    [[nodiscard]] std::int32_t GetHandlerIDFromHash(std::uint32_t) const;
    [[nodiscard]] std::uint32_t GetHash(std::int32_t) const;
    bool MakeRequest(std::uint32_t hash, const CityBuildQueue&, const Map&, const BuildFields&, BuildRequest&) const;
    bool MakeParameters(BuildRequest&) const;
    bool MakeParameters(std::int32_t, BuildRequest*) const;
    [[nodiscard]] bool CanStart(const CityBuildQueue&, const BuildRequest&, bool preview = false,
        ProductionDiagnostics* = nullptr) const;
    bool Add(CityBuildQueue&, const BuildRequest&, BuildInsertMode mode);

private:
    std::vector<CityOperationHandler> handlers_;
    std::map<std::uint32_t, std::int32_t> types_;
    std::map<std::uint32_t, std::vector<std::uint32_t>> aliases_;

#if 0 // XP2 scaffold
// GameCore::City::Operations::Manager
public:
    // XP2 declaration 0x2823400  stock constructor
    CityOperationManager();
    // XP2 declaration 0x2822b30  stock game-access
    static const GameCore::City::Operations::Manager & Get();
    // XP2 declaration 0x2822b50  stock game-access
    static GameCore::City::Operations::Manager & Edit();
    // XP2 declaration 0x2822b70
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2822bf0
    static GameCore::City::Operations::Manager * CreateComponent();
    // XP2 declaration 0x2822c80
    // XP2 declaration 0x2822cb0
    virtual ~CityOperationManager();  // virtual slot 0
    // XP2 declaration 0x2822d80
    virtual void Reset();  // virtual slot 4
    // XP2 declaration 0x2822d90
    virtual void RegisterOperations();  // virtual slot 21
    // XP2 declaration 0x2822da0  stock other-body
    virtual void UnregisterOperations();  // virtual slot 22
#endif // XP2 scaffold
};

// Resolved for one item at the time of the query or update. Use identity
// multipliers for inapplicable plot conditions and ordinary buildings.
struct ProductionRules {
    std::int32_t cost = 0;
    std::uint32_t type_hash = 0;
    std::int32_t multiplier_q8 = 256;
    std::int32_t government_percent = 0;
    std::int32_t unit_percent = 0;
    std::int32_t district_percent = 0;
    std::int32_t wonder_percent = 0;
    std::int32_t prerequisite_district = -1;
    bool wonder = false;
    std::int32_t wonder_q8 = 256;
    std::int32_t non_wonder_q8 = 256;
    std::int32_t river_q8 = 256;
    std::int32_t natural_wonder_q8 = 256;
    std::int32_t adjacent_city_river_q8 = 256;
};

// Whole-cost queries bound to the city and its owner. Only the front
// order's query is called. Building and district queries take a feature index.
struct ProductionCostQueries {
    std::function<std::int32_t(std::int32_t index, std::int32_t formation)> unit;
    std::function<std::int32_t(std::int32_t index, std::int32_t feature)> building;
    std::function<std::int32_t(std::int32_t index, std::int32_t feature)> district;
    std::function<std::int32_t(std::int32_t index)> project;
};

struct DistrictBuildingModifier {
    std::int32_t district;
    std::int32_t percent;
    bool operator==(const DistrictBuildingModifier&) const = default;
};

enum class ProductionOwnerTurn { invalid, inactive, active };

struct CityBuilding {
    std::int16_t location = -1;
    std::int16_t era_created = -1;
    bool pillaged = false;
    std::int16_t units_supported = -1;
};

struct BuildingProduction;
struct BuildingDefinition;
struct CityYields;
namespace relics { struct Buildings; struct Culture; }
namespace city_transfer { struct BuildingEntry; }

struct UnitBuildingPrerequisite {
    std::int32_t building = -1; // Missing reference.
    std::int32_t supported = -1;
};

// Building overrides survive capture and replacement. Only the base key
// is queried by gameplay. The argument tags preserve the XP2 save fields.
struct SavedText {
    struct Argument;
    std::string key{};
    std::vector<Argument> arguments{};
};

struct SavedText::Argument {
    // None, int, Linux long, raw float, raw double, nested text.
    std::variant<std::monostate, std::int32_t, std::int64_t, std::uint32_t, std::uint64_t, SavedText> value{};
    std::string name{};
};

struct BuildingName {
    std::int32_t building = -1;
    SavedText text{};
};

struct CityBuildings {
    std::vector<CityBuilding> entries;  // One per building definition.
    std::vector<BuildingName> names{};
    const found_city::Record* parent = nullptr;

    void Reset(std::size_t count, std::span<const UnitBuildingPrerequisite> = {},
        CityYields* = nullptr, relics::Buildings* = nullptr);
    void Initialize(const found_city::Record&, std::size_t count,
        std::span<const UnitBuildingPrerequisite> = {}, CityYields* = nullptr, relics::Buildings* = nullptr);
    [[nodiscard]] const found_city::Record& GetCity() const;
    void InitializePostLoad(relics::Buildings&, const relics::Culture*);
    void DoFoundCity();
    [[nodiscard]] bool HasAnyWonders(std::span<const BuildingDefinition>) const;
    [[nodiscard]] std::int32_t GetNumWonders(std::span<const BuildingDefinition>) const;
    void CopyBuildings(city_transfer::BuildingEntry&&, relics::Buildings&, CityYields*);
    void SetEraCreated(std::int32_t index, std::int32_t era);

    [[nodiscard]] std::int32_t GetNumUnitsSupported(std::int32_t index) const;
    void ChangeNumUnitsSupported(std::int32_t index, std::int32_t delta);
    std::uint32_t GetBuildingsAtLocation(std::int32_t plot, std::vector<std::int32_t>& buildings) const;
    [[nodiscard]] std::int32_t GetBuildingLocation(std::int32_t index) const noexcept;
    void SetBuildingLocation(std::int32_t index, std::int32_t plot, const BuildingProduction* = nullptr);
    void SetBuildingLocation(std::int32_t index, PlotCoord location, const Map& map,
        const BuildingProduction* = nullptr);
    void RemoveBuilding(std::int32_t index, const std::function<void(std::int32_t)>& remove = {},
        const CityBuildQueue* queue = nullptr);
    [[nodiscard]] bool HasBuilding(std::int32_t index) const noexcept;
    [[nodiscard]] bool IsPillaged(std::int32_t index) const noexcept;
    void SetPillaged(std::int32_t index, bool value, bool force, std::int32_t player,
        CityBuildQueue& queue, std::int32_t cost);
    [[nodiscard]] std::int32_t GetNumBuildingsAtLocation(std::int32_t plot) const noexcept;
    [[nodiscard]] std::int32_t GetEraCreated(std::int32_t index) const;
    void SetEraCreatedToGameEra(std::int32_t index, std::int32_t game_era);
};

struct BuildingStats {
    std::vector<std::int32_t> counts;  // Game-wide, in definition order.
    std::int32_t fallback = 0;

    void OnBuildingConstructed(std::int32_t index, std::int32_t plot, bool constructed);
    [[nodiscard]] std::int32_t GetNumBuildings(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetNumBuildingsBuilt(std::int32_t index) const;
};

struct BuildingStartCost {
    std::int32_t building;
    std::int32_t resource;
    std::int32_t amount;
};

namespace relics { struct Buildings; struct Rules; }
namespace trade { struct Player; }
namespace religion { struct CityReligion; }
struct PlayerEspionage;

// Resolved civilization and leader definitions. Leader traits are grouped
// in inheritance order, starting with the configured leader.
struct TrainingTraits {
    std::uint32_t level;
    bool can_found_cities = true;
    std::span<const std::int32_t> civilization{};
    std::vector<std::vector<std::int32_t>> leaders{};
};

struct TrainingDefinition {
    std::string type{};
    std::int32_t cost = 0; // Unadjusted definition cost for completion yields.
    std::optional<std::int32_t> formation_class{};
    std::optional<std::int32_t> population_cost{};
    std::int32_t strategic_resource = -1;
    std::optional<std::int32_t> resource_cost{}; // Unit_XP2 row
    std::span<const std::int32_t> upgrades{}; // -1 for a missing reference
    std::int32_t technology = -1;
    std::int32_t civic = -1;
    std::int32_t prerequisite_population = 0;
    bool major_only = false;
    std::int32_t domain = -1, combat = 0;
    bool stackable = false, tracks_religion = false, move_after_purchase = false;
    std::int32_t model = -1, parameter = 0;
    std::span<const std::int32_t> prerequisite_buildings{}; // -1 for a missing reference
    std::int32_t mandatory_obsolete_tech = -1, mandatory_obsolete_civic = -1;
    std::int32_t obsolete_tech = -1, obsolete_civic = -1;
    std::span<const std::int32_t> replaced_by{}, replaces{};
    std::int32_t trait = -1;
    bool can_train = true, found_city = false, allow_barbarians = false;
    std::map<std::uint32_t, bool> properties{};
    bool can_form_military_formation = true, use_max_melee_trained_strength = false;
    std::int32_t ranged = 0, bombard = 0, build_charges = 0, prerequisite_district = -1;
    bool enabled_by_religion = false, requires_inquisition = false, spy = false, trader = false;
    std::int32_t religious_strength = 0, hero_class = -1;
    std::uint32_t hash = 0;
    // Optional native string pointers distinguish a null field from an empty name.
    std::optional<std::string> domain_name{}, promotion_class{};
    std::int32_t civic_era = -1, tech_era = -1;
};

// Loaded repository views. Name and hash lookups both return a type table index.
// Each table is ordered by its first key, independently of unit collection order.
struct TagRepository {
    using Id = std::uint32_t;
    using Pair = std::pair<Id, Id>;
    std::vector<std::string> type_names{}, tag_names{};
    std::vector<Pair> hash_types{}, type_tags{};
    bool GetTypeIndex(const char* name, Id& index) const;
    bool GetTypeIndex(Id hash, Id& index) const;
    bool GetTagIndex(const char* name, Id& index) const;
    bool GetTagLookupId(const char* name, Id& index) const;
    [[nodiscard]] std::span<const Pair> GetTypeTagRange(Id index) const;
    [[nodiscard]] bool HasTag(Id hash, Id tag) const;
    [[nodiscard]] bool HasTag(Id hash, const char* tag) const;
    [[nodiscard]] bool HasTag(Id hash, const std::string& tag) const;
    [[nodiscard]] bool HasTag(const char* type, Id tag) const;
    [[nodiscard]] bool HasTag(const char* type, const char* tag) const;
    [[nodiscard]] bool HasTag(const char* type, const std::string& tag) const;

#if 0 // XP2 scaffold
// GameCore::Tag::Repository
public:
    // XP2 declaration 0x2d52630
    TagRepository(Database::IDatabaseConnection1 * pDatabase);
    // No separate body
    TagRepository(const GameCore::Tag::Repository &);
    // No separate body
    GameCore::Tag::Repository & operator=(const GameCore::Tag::Repository &);
    // XP2 declaration 0x290dfa0
    ~TagRepository();
    // XP2 declaration 0x2d52e00
    std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetTaggedTypes(c6::TagRepository::TagLookupId tagId) const;
    // XP2 declaration 0x2d52f10
    std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetTaggedTypes(const char * szTagName) const;
    // XP2 declaration 0x2d52f80
    std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetTaggedTypesByKind(c6::TagRepository::TagLookupId tagId, const char * szKindName) const;
    // XP2 declaration 0x2d530b0
    std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetTaggedTypesByKind(const char * szTagName, const char * szKindName) const;
    // XP2 declaration 0x2d53110
    std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetTypeTags(c6::TagRepository::TypeHash typeHash) const;
    // XP2 declaration 0x2d53280
    std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetTypeTags(const char * szTypeName) const;
    // XP2 declaration 0x2d53350
    const char * GetTagName(c6::TagRepository::TagLookupId tagId) const;
    // XP2 declaration 0x2d53560
    std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetVocabularyTags(const char * szVocabularyName) const;
    // XP2 declaration 0x2d53670
    const char * GetTagVocabulary(c6::TagRepository::TagLookupId tagId) const;
    // XP2 declaration 0x2d536f0
    const char * GetTagVocabulary(const char * szTagName) const;
private:
    // XP2 declaration 0x2d52ec0
    std::__1::tuple<std::__1::__wrap_iter<const std::__1::tuple<unsigned int, unsigned int> *>, std::__1::__wrap_iter<const std::__1::tuple<unsigned int, unsigned int> *> > GetTagTypeRange(c6::TagRepository::ContainerIndex tag_index) const;
#endif // XP2 scaffold
};

struct CompletionYields {
    std::vector<std::int32_t> units{}, buildings{};
    std::int32_t unit_fallback = 0, building_fallback = 0;
    void ChangeYieldPerUnitComplete(std::int32_t yield, std::int32_t delta);
    void ChangeYieldPerBuildingComplete(std::int32_t yield, std::int32_t delta);
};

struct PlayerUnitProduction {
    struct Entry {
        std::int32_t multiplier_q8 = 256;
        std::int32_t extra_copies = 0;
        std::int32_t resource_cost = 0;
        std::int32_t cost = 0; // Current player cost, before city and formation modifiers.
    };
    std::vector<Entry> entries{};
    // XP2 retains these when it clears all four cost and copy arrays.
    std::vector<bool> build_disabled{};
    PurchaseYield banned = PurchaseYield::none, favored = PurchaseYield::none;
    std::int32_t favored_modifier_q8 = 0;
    std::vector<std::int32_t> free_passes{}, build_units{}; // Standalone table without a grants roster.
    std::array<std::int32_t, 4> unlock_civics{-1, -1, -1, -1}, unlock_techs{-1, -1, -1, -1};
    bool gains_all_follower_beliefs = false, launched_inquisition = false, free_cities = false;
    std::int32_t spy_capacity = 0;
    const PlayerEspionage* espionage = nullptr;
    const trade::Player* trade = nullptr;
    void ChangeProductionModifier(std::int32_t index, std::int32_t percent);
    [[nodiscard]] bool FindFreePass(std::int32_t index) const;
    void SetBuildDisabled(std::int32_t index, bool value);
    void SetFavoredProductionYield(PurchaseYield yield);
    void ChangeFavoredProductionYieldModifier(std::int32_t percent);
    [[nodiscard]] bool IsBuildDisabled(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetCorpsArmyUnlockCivic(bool land, bool corps) const;
    [[nodiscard]] std::int32_t GetCorpsArmyUnlockTech(bool land, bool corps) const;
    void SetCorpsArmyUnlockCivic(bool land, bool corps, std::int32_t civic);
    void SetCorpsArmyUnlockTech(bool land, bool corps, std::int32_t tech);
    [[nodiscard]] std::int32_t GetSpyCapacity() const;
    [[nodiscard]] PurchaseYield GetBannedProductionYield() const noexcept;
    [[nodiscard]] PurchaseYield GetFavoredProductionYield() const noexcept;
    [[nodiscard]] std::int32_t GetFavoredProductionYieldModifier() const noexcept;
    [[nodiscard]] std::int32_t GetCost(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitProductionMultiplier(std::int32_t index) const;
    void ChangeExtraUnitCopy(std::int32_t index, std::int32_t delta);
    void ChangeExtraUnitCopyTag(std::string tag, std::int32_t delta,
        std::span<const TrainingDefinition> definitions, const TagRepository& tags);
    [[nodiscard]] std::int32_t GetExtraUnitCopy(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetResourceCost(std::int32_t index, std::int32_t formation,
        bool has_definition = true) const;
    std::int32_t RecomputeResourceCost(std::int32_t index, const TrainingDefinition& definition,
        const Economic& economic);
};

struct CityUnitModifier {
    std::int32_t production_q8 = 0;
    std::int32_t formation_discount_q8 = 0;
    std::int32_t extra_copies = 0;
};

enum class UnitProductionEvent : std::uint32_t {
    front = 0x2842ce14, progress = 0x4d2a6519, finished = 0x3182bc8e
};

// Instance-only queries for forming a corps or army in the field.
// BuildQueue passes no unit and checks its own definition separately.
struct FormationUnit {
    std::int32_t type, domain, formation;
    bool combat;
    std::int32_t air_slots;
    bool can_move, levied;
};

struct CityTraining;
struct DistrictProduction;

// Borrow the owner, city and catalog for as long as the queue is bound.
// Creation is bound to the city's location. A failed creation returns no ID.
struct UnitTraining {
    std::span<const TrainingDefinition> definitions;
    PlayerUnitProduction& player;
    City* city;
    bool major = true;
    PlayerResources* resources = nullptr;
    ResourceEffects resource_effects{};
    std::function<void(std::int32_t resource, std::int32_t amount)> consume_for_unit{};
    std::function<bool(std::int32_t technology)> has_tech{};
    std::function<bool(std::int32_t civic)> has_civic{};
    std::function<std::int32_t(std::int32_t unit)> build_unit{};
    // Additional external restrictions on execution and queue revalidation.
    std::function<bool(std::int32_t unit, std::int32_t formation, bool queued)> requirements{};
    // Resolve cost and hash if a unit update exposes a different front.
    std::function<ProductionRules(const BuildQueueNode&)> rules_for{};
    Economic economic{100};
    std::span<const std::int32_t> yield_percent{};
    std::function<void(std::int32_t yield, std::int32_t amount_q8)> grant_yield{};
    std::function<std::optional<std::uint32_t>(std::int32_t unit, std::int32_t formation)> create_unit{};
    std::function<void(std::uint32_t id)> game_signal{};
    std::function<void(std::uint32_t id)> player_signal{};
    bool settler_consume_pop = true;
    std::span<const std::int32_t> population_unit_created{};
    const PopulationEffects* population_effects = nullptr;
    std::function<void(UnitProductionEvent, std::int32_t unit, std::int32_t formation)> report{};

    // A live binding replaces create_unit and also handles purchase occupancy and movement.
    CityTraining* creation = nullptr;
    const CityBuildings* buildings = nullptr;
    const relics::Buildings* great_works = nullptr;
    const religion::CityReligion* city_religion = nullptr;
    std::span<const std::int32_t> religions{};
    std::function<bool(std::int32_t religion, std::int32_t unit)> enabled_by_religion{};
    std::function<bool(std::int32_t unit, bool preview, ProductionDiagnostics*)> hero_can_train{};
    bool sea_domain_valid = false, train_when_contaminated = false;
    bool corps_command = true, army_command = true;
    const TagRepository* tags = nullptr;
    const CompletionYields* completion_yields = nullptr; // Overrides the fixed yield_percent view.
    [[nodiscard]] std::int32_t GetYieldPerUnitComplete(std::int32_t yield) const noexcept;
    void SetCanEverTrain(const TrainingTraits&) const;
    [[nodiscard]] bool CanEverTrain(std::int32_t index) const;
    [[nodiscard]] bool IsUnitObsolete(std::int32_t index) const;
    [[nodiscard]] std::int32_t HasAvailableReplacementForUnit(std::int32_t index) const;
    [[nodiscard]] bool CanFormMilitaryFormation(std::int32_t domain, std::int32_t formation,
        const FormationUnit* unit = nullptr) const;
    [[nodiscard]] std::int32_t GetNumUnitsFromCity(std::int32_t type, std::uint32_t home_city) const;
    [[nodiscard]] std::optional<std::uint32_t> CreateAtCity(std::int32_t unit, std::int32_t formation,
        const DistrictProduction* districts, bool use_replacement = false) const;

    // A bound record supplies the live settler flag and per-unit population changes.
    const found_city::Record* population_source = nullptr;
    [[nodiscard]] bool SettlerConsumesPopulation() const;
    [[nodiscard]] std::int32_t GetPopulationUnitCreated(std::int32_t index) const noexcept;
    [[nodiscard]] bool HasPrerequisites(const TrainingDefinition& definition) const;
    [[nodiscard]] std::int32_t GetNextUpgrade(const TrainingDefinition& definition) const;
    [[nodiscard]] std::int32_t GetNextUpgrade(std::int32_t index) const;
    [[nodiscard]] bool CheckForUnitUpgradeCycle(const TrainingDefinition& definition) const;
    [[nodiscard]] std::int32_t GetAvailableUpgrade(const TrainingDefinition& definition) const;
};

enum class BuildingEvent : std::uint32_t {
    feature_removed = 0x878cd252, started = 0x07c83dae, removed = 0xe074eef4, progress = 0x4d2a6519,
    plot_progress = 0xe66012a7, order_removed = 0x2842ce14, revealed = 0x037a1bee,
    finished = 0x3182bc8e, coastal_started = 0x731d8604, coastal_progress = 0x61f2c9bf,
    coastal_removed = 0x7c6d0e38
};

struct BuildingWork {
    std::string type{};
    std::span<const BuildingStartCost> costs{};
    PlayerResources* resources = nullptr;
    ResourceEffects resource_effects{};
    std::int32_t center = -1;
    // District plots in prerequisite lookup order, already filtered for this definition.
    std::span<const std::int32_t> district_plots{};
    std::span<const std::int32_t> exclusive{};
    bool religious = false;
    std::span<const std::int32_t> religious_buildings{};
    bool shutting_down = false;
    bool visibility_disabled = false;
    std::function<std::int32_t(std::int32_t plot)> revealed{};
    std::function<void(std::int32_t building, std::int32_t plot, bool is_new)> place{};
    std::function<void(std::int32_t building, std::int32_t plot)> remove{};
    std::function<void(std::int32_t building, std::int32_t plot, bool)> removing{}; // Game +0x210
    std::function<std::int32_t(std::int32_t plot)> wonder{};
    std::function<void(std::int32_t plot)> clear_wonder{};
    std::function<void(std::int32_t building, std::int32_t plot, std::int32_t percent)> update{};
    std::function<void(std::int32_t building, std::int32_t plot, bool constructed)> game_constructed{};
    std::function<void(std::int32_t building, std::uint32_t city)> player_constructed{};
    std::function<void(BuildingEvent, std::int32_t building, std::int32_t plot, std::int32_t value)> report{};
};

// Borrowed for one update. Positive completion bonuses use the definition's
// original cost and a player yield sink, independently of recurring city yields.
struct BuildingCompletion {
    CityBuildings& buildings;
    std::int32_t game_era;
    BuildingStats* stats = nullptr;
    std::int32_t definition_cost = 0;
    Economic economic{100};
    std::span<const std::int32_t> yield_percent{};
    std::function<void(std::int32_t yield, std::int32_t amount_q8)> grant_yield{};
    const BuildingWork* work = nullptr;
    std::int32_t yield_fallback = 0;
    const CompletionYields* completion_yields = nullptr; // Shared by the city's building definitions.
    [[nodiscard]] std::int32_t GetYieldPerBuildingComplete(std::int32_t yield) const noexcept;
};

// The completion binding is per definition because the prerequisite plots,
// build costs and placement hooks can change when a new front is exposed.
struct BuildingDefinition {
    ProductionRules rules{};
    const BuildingCompletion* completion = nullptr;
    std::int32_t technology = -1, civic = -1;
    bool internal = false, capital = false;
    std::span<const std::int32_t> prerequisites{};
    std::int32_t max_player = -1, max_world = -1;
    std::int32_t trait = -1;
    std::span<const std::int32_t> replaces{};
    std::optional<std::int32_t> obsolete_chronology{}, government_tier_sorting{};
    bool unlocks_from_effect = false;
    std::int32_t outer_defense_hp = 0, outer_defense_strength = 0;
    std::int32_t adjacent_district = -1, city_adjacent_terrain = -1;
    bool requires_adjacent_river = false, requires_religion = false, blocks_coastal_flooding = false;
    // Resolved Building_XP2 row, zero multipliers when absent.
    std::int32_t cost_per_tile = 0, cost_per_sea_level = 0;
    bool requires_placement = false, nuclear_reactor = false;
    std::int32_t civic_era = -1, tech_era = -1;
    // The cheapest building grant also checks raw names, including unresolved references.
    std::optional<std::string> prerequisite_civic_name{}, prerequisite_tech_name{};
};

struct CityCombat;
struct CityDefenses;
namespace wonders { struct Construction; }
namespace climate { struct Manager; }
namespace found_city { struct World; struct Record; }
namespace plot_yield { struct Rules; }
struct OuterDefenseRepair;

struct BuildingTraits {
    // A missing definition differs from an existing definition with no traits.
    std::optional<std::span<const std::int32_t>> civilization{}, leader{};
    std::optional<std::int32_t> start_chronology{};
    std::span<const std::pair<std::int32_t, std::int32_t>> overrides{};
};

struct PlayerBuildingProduction {
    std::vector<std::int32_t> build_buildings{}, banned{}, district_bans{};
    std::int32_t urban_defenses = 0;
    std::span<CityBuildQueue* const> cities{};
    [[nodiscard]] static bool ObsoleteWonders(const BuildingTraits&, const BuildingDefinition*);
    void SetCanEverConstruct(std::span<const BuildingDefinition>, const BuildingTraits&);
    [[nodiscard]] std::int32_t GetBuildBuilding(std::int32_t index) const;
    [[nodiscard]] bool CanEverConstruct(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetCityUrbanDefenses() const noexcept;
    [[nodiscard]] std::int32_t GetNumBuildings(std::int32_t index) const;
    void SetCityProductionBanned(std::int32_t index, bool ban);
    [[nodiscard]] bool IsCityProductionBanned(std::int32_t index) const;
    void SetDistrictBuildingBanned(std::int32_t district, bool ban);
    [[nodiscard]] bool IsDistrictBuildingBanned(std::int32_t district) const;
};

struct BuildingTerrain {
    const plot_yield::Rules& world;
    const climate::Manager& climate;
    [[nodiscard]] bool IsFlooded(std::int32_t plot) const;
    [[nodiscard]] bool IsSubmerged(std::int32_t plot) const;
    [[nodiscard]] std::int32_t GetCoastalLowlandType(std::int32_t plot) const;
    void EnumerateCityCoastalLowlands(WorkerCityID, const std::function<void(PlotCoord)>&) const;
};

struct CoastalBuildingSite {
    const BuildingTerrain& terrain;
    WorkerCityID city;
    bool found = false;
    void operator()(PlotCoord);
};

struct CoastalBuildingCost {
    const BuildingTerrain& terrain;
    WorkerCityID city;
    std::int32_t& count;
    CoastalBuildingCost(const BuildingTerrain& terrain, WorkerCityID city, std::int32_t& count)
        : terrain(terrain), city(city), count(count) {}
    CoastalBuildingCost(const CoastalBuildingCost&);
    CoastalBuildingCost(CoastalBuildingCost&&) noexcept;
    void operator()(PlotCoord) const;
};

namespace initialization { struct Configuration; }

struct BuildingCosts {
    const initialization::Configuration& configuration;
    // Indexed by StartEra and Feature collection positions respectively.
    std::span<const std::int32_t> production_rates;
    std::span<const std::uint32_t> feature_removal_counts{};
    [[nodiscard]] std::int32_t EraIndex(std::uint32_t type) const;
    [[nodiscard]] std::int32_t GetProductionRate() const;
};

struct BuildingProduction {
    std::span<const BuildingDefinition> definitions;
    bool major = true;
    std::function<bool(std::int32_t)> can_ever_construct{}, banned{}, district_banned{};
    std::function<bool(std::int32_t)> has_tech{}, has_civic{};
    std::function<std::int32_t(std::int32_t)> player_count{}, world_count{};
    std::span<CityBuildQueue* const> cities{};
    // Additional host restrictions, after native checks for a fresh order.
    std::function<bool(std::int32_t index, bool queued)> requirements{};
    std::function<bool(std::int32_t plot)> flooded{}, fallout{}, enemy_present{};
    std::function<void(std::int32_t index)> report_front{};
    std::function<std::int32_t(std::int32_t index)> build_building{};
    wonders::Construction* wonders = nullptr;
    const PlayerBuildingProduction* player = nullptr;
    const OuterDefenseRepair* defense = nullptr;
    // The wonder binding already includes the city, game, map and optional climate.
    found_city::Record* city = nullptr;
    found_city::World* game = nullptr;
    climate::Manager* climate = nullptr;
    std::span<const std::int32_t> government_tier_sorting{};
    // With this binding the queue derives costs from completion.definition_cost and speed.
    const BuildingCosts* costs = nullptr;
    std::function<std::int32_t()> production_yield_q8{}; // Building production for removal cost warnings.
    relics::Buildings* great_works = nullptr;
    const relics::Rules* slot_rules = nullptr;
    const CityDefenses* defenses = nullptr;
    const CityCombat* combat = nullptr; // Unbound city, otherwise use the live city turn state.
    std::uint32_t city_id = UINT32_MAX;
    std::function<std::optional<bool>(std::int32_t building)> culture_bomb_trigger{};
    std::function<void(std::int32_t plot, bool)> culture_bomb{};
    std::function<void(BuildingEvent, std::int32_t building, std::int32_t plot,
        std::int32_t lowland, std::int32_t percent)> report_coastal{};
    std::span<const std::uint32_t> civic_hashes{}, tech_hashes{}; // Definition order.
    void OnBuildingRemoved(std::int32_t index, std::int32_t plot, bool completed) const;
    void OnConstructionChanged(std::int32_t index, std::int32_t plot, std::int32_t percent, bool started) const;
    void OnConstructionComplete(CityBuildQueue&, std::int32_t index, std::int32_t plot, bool transfer) const;
    void OnPostConstructionComplete(std::int32_t index, bool transfer) const;
};

struct CoastalConstruction {
    const BuildingProduction& production;
    climate::Manager& climate;
    std::int32_t building, plot;
    void Changed(std::int32_t lowland, std::int32_t percent, bool started) const;
    void Complete(std::int32_t lowland) const;
    void Removed(std::int32_t lowland) const;
    void ClearCoastalFlooding(WorkerCityID city) const;
    void ClearFlood(WorkerCityID city, std::int32_t lowland) const;
};

struct ConstructionOptions {
    bool ignore_tech = false, ignore_civic = false, ignore_buildings = false;
    bool use_replacement = false;
};

struct ConstructionResults {
    bool blocked = false, missing_building = false, shortage = false, resumed = false;
    std::int32_t technology = -1, civic = -1, district = -1, adjacent_district = -1;
    bool already_built = false, occupied = false, pillaged = false, contaminated = false;
    std::array<std::int32_t, 3> prerequisites{-1, -1, -1};
};

namespace plot_yield { struct DistrictState; struct Rules; }
struct CityYields;
struct TurnDistrict;
struct CityEndEffects;

struct ProductionCosts {
    Economic economic{100};
    std::int32_t tech_percent = 0, civic_percent = 0, game_escalation = 0;
    std::int32_t era_chronology = -1;
    [[nodiscard]] std::int32_t ComputeCostEscalation(std::int32_t model, std::int32_t cost,
        std::int32_t parameter, std::int32_t count) const;
};

namespace district_placement { struct Construction; struct World; }
namespace found_city { struct Record; }
struct NotificationTarget;
struct DistrictCombat;
struct DistrictYields;

struct ZoningOptions {
    bool ignore_tech = false, ignore_civic = false, ignore_placement = false;
};

struct ZoningResults {
    bool resumed = false, blocked = false;
    std::int32_t civic = -1, population = 0, technology = -1;
    bool already_built = false, occupied = false, contaminated = false;
};

struct ZoningDefinition {
    std::string type{};
    std::uint32_t hash = 0;
    std::int32_t cost = 0, model = -1, parameter = 0;
    bool requires_placement = true, internal = false, one_per_city = true;
    bool canal = false, one_per_river = false;
    std::int32_t technology = -1, civic = -1;
    bool requires_population = false;
    float max_per_player = -1;
    std::span<const std::int32_t> exclusive{};
    bool allows_holy_city = false;
    std::string military_domain{};
    bool coast = false, adjacent_land = false, no_adjacent_city = false, aqueduct = false;
    std::span<const std::int32_t> required_features{}, valid_terrains{};
    bool present = true;
    std::optional<std::int32_t> hit_points{};
    std::optional<std::uint32_t> replaces_hash{};
    bool city_center = false;
    // Building collection references, in definition order for the free-building grant.
    std::span<const std::int32_t> building_references{};
};

struct DistrictCreationUnit {
    std::int32_t district;
    std::uint32_t unit; // Definition hash, or index for a pre-resolved fixture.
    [[nodiscard]] bool MatchesRemoval(std::int32_t type) const;
    [[nodiscard]] bool MatchesCreation(std::int32_t type) const;
};

struct DistrictCreateYield {
    std::int32_t district, yield, amount;
    bool per_appeal, require_improvement;
    std::int32_t improvement;
    [[nodiscard]] bool Matches(std::int32_t yield, std::int32_t district) const;
};

namespace initialization { struct Player; }
struct DistrictWork;

struct PlayerDistrictProduction {
    std::span<const ZoningDefinition> definitions;
    std::vector<std::int32_t> costs;
    ProductionCosts scaling{};
    std::int32_t city_count = 0;
    std::optional<std::int32_t> era_rate{};
    std::function<std::int32_t(std::int32_t)> district_count{};
    std::function<std::int32_t()> average_constructable_q8{};
    std::vector<DistrictCreationUnit> creation_units{};
    // Empty replacement table means identity for valid definitions.
    std::span<const std::int32_t> build_districts{};
    std::function<bool(std::int32_t)> has_tech{}, has_civic{}, modified_tech{}, modified_civic{}, banned{};
    std::vector<std::int32_t> no_adjacent_city{}, required_features{}; // Signed modifier counts.
    std::vector<std::int32_t> banned_districts{};
    std::vector<DistrictCreateYield> creation_yields{};
    std::function<void(std::int32_t yield, std::int32_t amount_q8)> grant_yield{};
    // District placement owns the objects. The player indexes occupied slots.
    using List = std::map<std::uint32_t, DistrictWork*, initialization::SlotOrder>;
    List districts{};
    std::deque<std::uint16_t> free_slots{};
    std::uint32_t slot_capacity = 0, peak_slot = 0, district_serial = 0;
    void AddBlock();
    void Reserve(std::uint32_t count);
    void Clear();
    [[nodiscard]] bool Add(DistrictWork&);
    [[nodiscard]] const DistrictWork* AddAt(std::uint32_t id, DistrictWork&);
    [[nodiscard]] const DistrictWork* CreateAt(std::uint32_t id, DistrictWork&);
    [[nodiscard]] bool Remove(std::uint32_t id);
    DistrictWork* Create(district_placement::World&, std::int32_t x, std::int32_t y,
                         std::int32_t type, found_city::Record&);
    DistrictWork* Create(district_placement::World&, PlotCoord, std::int32_t type, found_city::Record&);
    void Destroy(const DistrictWork*);
    initialization::Player* owner = nullptr;
    std::vector<std::pair<std::int32_t, std::int32_t>> unlock_techs{}, unlock_civics{};
    [[nodiscard]] const initialization::Player& GetPlayer() const;
    [[nodiscard]] initialization::Player& EditPlayer();

    struct AbilityGrant {
        std::int32_t ability, district, promotion_class;
        [[nodiscard]] bool Matches(std::int32_t type) const;
    };
    district_placement::World* sites = nullptr;
    std::int32_t free_buildings = 0, non_specialty_envoys = 0;
    std::vector<AbilityGrant> ability_grants{};
    std::vector<std::int32_t> free_building_exceptions{}, district_envoys{};
    void OnDistrictConstructed(DistrictWork*, bool constructed);
    void OnBuildingConstructed(found_city::Record*, std::int32_t type, std::int32_t plot, bool constructed);
    void AddDistrictAndBuildingsCreateUnitWithAbilityByClass(std::int32_t ability, std::int32_t type,
                                                           std::int32_t promotion_class);
    void RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(std::int32_t ability, std::int32_t type,
                                                              std::int32_t promotion_class);
    void CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(std::int32_t type, found_city::Record*);
    void AddFreeBuildingWhenSpecialtyDistrictConstructed();
    void RemoveFreeBuildingWhenSpecialtyDistrictConstructed();
    [[nodiscard]] bool GetFreeBuildingWhenSpecialtyDistrictConstructed() const;
    void ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(std::int32_t type, std::int32_t delta);
    [[nodiscard]] bool GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(std::int32_t type) const;
    void ChangeEnvoysNonSpecialty(std::int32_t delta);
    [[nodiscard]] std::int32_t GetEnvoysNonSpecialty() const;
    void ChangeSpecificDistrictGrantEnvoys(std::int32_t type, std::int32_t delta);
    [[nodiscard]] std::int32_t GetSpecificDistrictGrantEnvoys(std::int32_t type) const;

    [[nodiscard]] const List& GetList() const;
    [[nodiscard]] List::const_iterator Begin() const;
    [[nodiscard]] List::const_iterator End() const;
    [[nodiscard]] std::uint32_t GetCount() const;
    void SetDistrictUnlockTech(std::int32_t district, std::int32_t tech);
    void SetDistrictUnlockCivic(std::int32_t district, std::int32_t civic);
    [[nodiscard]] bool HasDistrictUnlockModifiedTech(std::int32_t district) const;
    [[nodiscard]] bool HasDistrictUnlockModifiedCivic(std::int32_t district) const;
    void AddDistrictCreateUnit(std::int32_t district, std::int32_t unit);
    void RemoveDistrictCreateUnit(std::int32_t district);
    [[nodiscard]] std::int32_t ResolveCreationUnit(std::uint32_t unit) const;
    void AddDistrictCreateYield(std::int32_t yield, std::int32_t district, std::int32_t amount,
        bool per_appeal, bool require_improvement, std::int32_t improvement);
    void RemoveDistrictCreateYield(std::int32_t yield, std::int32_t district);
    void AwardDistrictCreateYield(std::int32_t district, std::int32_t improvement,
        const Map::Plot&, const plot_yield::Rules&) const;
    [[nodiscard]] bool IsCityProductionBanned(std::int32_t district) const;
    void AddDistrictCannotBeBuiltAdjacentToCity(std::int32_t district);
    void RemoveDistrictCannotBeBuiltAdjacentToCity(std::int32_t district);
    [[nodiscard]] bool GetDistrictCannotBeBuiltAdjacentToCity(std::int32_t district) const;
    void AddFeatureRequiredForSpecialtyDistricts(std::int32_t feature);
    void RemoveFeatureRequiredForSpecialtyDistricts(std::int32_t feature);
    [[nodiscard]] bool HasAnyRequiredFeatures() const;
    [[nodiscard]] bool HasThisRequiredFeatureForSpecialtyDistrict(std::int32_t feature, std::int32_t district) const;
    [[nodiscard]] std::int32_t GetBuildDistrict(std::int32_t type) const;
    [[nodiscard]] bool CanEverZone(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetMilitaryDomainDistrict(std::int32_t domain) const;
    [[nodiscard]] std::int32_t GetDistrictIndex(std::int32_t type) const;
    [[nodiscard]] bool HaveTechToZone(std::int32_t index, std::int32_t* missing = nullptr) const;
    [[nodiscard]] bool HaveCivicToZone(std::int32_t index, std::int32_t* missing = nullptr) const;
    [[nodiscard]] bool HaveTechAndCivicToZone(std::int32_t index, ProductionDiagnostics* = nullptr) const;

    [[nodiscard]] std::int32_t GetCost(std::int32_t index) const;
    std::int32_t RecomputeCost(std::int32_t index);
    [[nodiscard]] std::int32_t GetDistrictCreationUnit(std::int32_t index) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Districts
public:
    // XP2 declaration 0x2ae03e0  stock constructor
    PlayerDistrictProduction(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2ae08f0
    ~PlayerDistrictProduction();
    // XP2 declaration 0x2ae1960
    int GetDistrictCreationYield(GameCore::YieldTypes & eYield, GameCore::DistrictTypes eDistrict, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2ae22b0
    GameCore::CivicTypes FindDistrictUnlockModifiedCivic(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae23c0
    GameCore::TechTypes FindDistrictUnlockModifiedTech(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae2460
    GameCore::IDType FindCityConstructing(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2c8f590
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator Begin();
    // XP2 declaration 0x2c8f5d0
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator End();
    // XP2 declaration 0x20a11b0
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator begin() const;
    // XP2 declaration 0x20a11c0
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator end() const;
    // No separate body
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator begin();
    // No separate body
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator end();
    // XP2 declaration 0x2ae21f0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

// Shares complete and pillaged flags with plot and city yield calculation.
struct DistrictWork {
    plot_yield::DistrictState& state;
    std::int32_t plot;
    std::int32_t cost = 0;
    TurnDistrict* combat = nullptr;
    std::int32_t military_domain = -1; // Pre-resolved fallback when no name is supplied.
    bool marked_for_delete = false;
    std::uint32_t id = UINT32_MAX, city_id = UINT32_MAX;
    std::optional<PlotCoord> location{}; // Legacy plot-only rows resolve through the map.
    DistrictYields* yields = nullptr;
    DistrictCombat* defenses = nullptr;
    std::int32_t tourism = 0, extra_range = 0, regional_entertainment = 0, entertainment = 0;
    std::vector<std::int32_t> regional_yields{}, tourism_modifiers{}, person_points_q8{};
    std::int32_t person_multiplier = 0, person_adjuster = 0;
    std::int32_t air_slots_modifier = 0, espionage_defense = 0;
    std::uint64_t archive_id = UINT64_MAX;

    void Initialize(std::size_t yield_count, std::size_t person_classes);
    void SetLocation(const Map&, std::int32_t x, std::int32_t y);
    void SetType(std::int32_t type);
    void SetCity(const found_city::Record&);
    void SetCityID(std::uint32_t);
    [[nodiscard]] std::uint32_t GetID() const;
    [[nodiscard]] std::uint32_t GetCityID() const;
    [[nodiscard]] std::int32_t GetX(const Map&) const;
    [[nodiscard]] std::int32_t GetY(const Map&) const;
    [[nodiscard]] std::int32_t GetOwner(const plot_yield::Rules&) const;
    [[nodiscard]] NotificationTarget GetComponentID(const plot_yield::Rules&) const;
    [[nodiscard]] const found_city::Record* GetCity(const district_placement::World&) const;
    [[nodiscard]] found_city::Record* EditCity(district_placement::World&);
    [[nodiscard]] bool IsCityCenter(const district_placement::World&) const;
    [[nodiscard]] const ZoningDefinition* GetDefinition(std::span<const ZoningDefinition>) const;
    [[nodiscard]] std::uint32_t GetTypeHash(std::span<const ZoningDefinition>) const;
    [[nodiscard]] DistrictCombat* GetCombat();
    void SetComplete(bool complete, bool notify, district_placement::World* game);
    void ChangeAirSlotsModifier(std::int32_t);
    void ChangeWithinOneHexEspionageDefenseBonus(std::int32_t);
    [[nodiscard]] std::int32_t GetWithinOneHexEspionageDefenseBonus() const;
    void ChangeExtraEntertainment(std::int32_t);
    void ChangeExtraRegionalEntertainment(std::int32_t);
    void ChangeExtraRegionalRange(std::int32_t);
    [[nodiscard]] std::int32_t GetExtraEntertainment() const;
    [[nodiscard]] std::int32_t GetExtraRegionalEntertainment() const;
    [[nodiscard]] std::int32_t GetExtraRegionalRange() const;
    void SetExtraRegionalYield(std::int32_t yield, std::int32_t amount);
    void ChangeExtraRegionalYield(std::int32_t yield, std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraRegionalYield(std::int32_t yield) const;
    void MarkForDelete() noexcept;
    [[nodiscard]] bool IsMarkedForDelete() const noexcept;
    [[nodiscard]] std::int32_t GetMilitaryDomain(const ZoningDefinition* definition) const;
    [[nodiscard]] std::int32_t GetCost() const noexcept;
    void SetCost(std::int32_t amount) noexcept;
    [[nodiscard]] std::int32_t GetType() const noexcept;
    [[nodiscard]] PlotCoord GetLocation(const Map& map) const;
    [[nodiscard]] const Map::Plot* GetPlot(const Map& map) const;
    [[nodiscard]] std::int32_t GetLastTurnDamaged() const;
    [[nodiscard]] bool IsComplete() const noexcept;
    [[nodiscard]] bool IsSpecialty(const PlayerDistrictProduction& player) const;
    [[nodiscard]] bool IsPillaged() const noexcept;
    void SetPillaged(bool value) noexcept;
};

enum class DistrictEvent : std::uint32_t {
    placed = 0xc3183902, front = 0x2842ce14, progress = 0x4d2a6519, plot_progress = 0x6d7163b0,
    repair = 0x51330671, feature_removed = 0x878cd252, finished = 0x3182bc8e, revealed = 0x28d6ebbe
};

struct DistrictPlacement {
    bool allowed = true;
    bool without_feature_removal = true;
    bool without_harvest = true;
    bool improvement_valid = true;
};

struct DistrictProduction {
    static constexpr std::int32_t default_repair_percent = 25;
    PlayerDistrictProduction& player;
    plot_yield::Rules& world;
    std::vector<DistrictWork*> districts; // Resolved city order. The map owns the records.
    std::int32_t center = -1, repair_percent = default_repair_percent;
    std::function<bool(std::int32_t direction)> river_crossing{};
    std::function<bool(std::int32_t plot, bool)> occupied_by_enemy{};
    std::function<bool(std::int32_t index, std::int32_t plot)> can_zone{};
    std::function<DistrictPlacement(std::int32_t index, std::int32_t plot)> placement{};
    std::function<bool(std::int32_t index, std::int32_t plot)> set_district_type{};
    std::function<bool(std::int32_t feature)> has_feature_removal{};
    std::function<std::int32_t()> builder_cost{};
    std::function<void(std::int32_t index)> started{};
    std::function<void()> reallocate_citizens{};
    std::function<void(DistrictWork&)> completed{}, repaired{};
    std::function<void(std::int32_t plot)> enable_canal{}, remove_fallout{}, update_appeal{};
    std::function<void(std::int32_t index, std::int32_t plot)> culture_bomb{}, starting_buildings{};
    std::int32_t move_capital_district = -1, majority_religion = -1;
    std::function<void()> move_capital{};
    std::function<std::int32_t(std::int32_t unit)> religious_strength{};
    std::function<void(std::int32_t unit)> create_unit{};
    std::function<void(std::int32_t index, std::int32_t plot)> remove_one_per_river{};
    bool visibility_disabled = false;
    std::function<std::int32_t(std::int32_t plot)> revealed{};
    std::function<void(DistrictEvent, std::int32_t index, std::int32_t plot, std::int32_t value)> report{};

    std::function<std::int32_t(std::int32_t plot)> fallout_turns{};
    std::function<bool(std::int32_t plot)> flooded{}, blocked_location{};
    std::function<bool(std::int32_t district)> district_occupied{};
    std::function<bool()> population_allows_district{}, meets_population_threshold{};
    district_placement::Construction* sites = nullptr; // Live placement replaces supplied placement queries.
    std::int32_t extra_districts = 0;
    std::function<bool(std::int32_t index)> has_build_location{}; // Optional external search result.
    std::function<std::int32_t()> production_yield_q8{}; // District production for cost warnings.
    using Match = std::function<bool(const DistrictWork*)>;
    [[nodiscard]] bool IsComplete(const DistrictWork*) const;
    [[nodiscard]] Match GetMatchPillaged() const;
    [[nodiscard]] const DistrictWork* GetNext(std::int32_t type, Match, std::uint32_t ordinal) const;
    void ChangeExtraDistricts(std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraDistricts() const;
    [[nodiscard]] std::int32_t GetNumAllowedDistricts(const City&, std::int32_t population_per) const;
    [[nodiscard]] std::int32_t GetNumDistricts(bool exclude_internal, bool complete,
        bool requires_population, bool specialty, bool intact) const;
    [[nodiscard]] std::int32_t GetNumDistrictsOfType(std::int32_t type, bool complete, bool replacements) const;
    [[nodiscard]] std::int32_t GetPrereqDistrictPlotID(std::int32_t district) const;
    [[nodiscard]] bool HasPrereqDistrict(std::int32_t district) const;
    [[nodiscard]] bool HasPrereqDistrictAt(std::int32_t district, std::int32_t plot) const;
    [[nodiscard]] bool HasPrereqDistrictAt(std::int32_t district, PlotCoord location) const;
    [[nodiscard]] bool HasDistrictOfMilitaryDomain(std::int32_t domain) const;
    [[nodiscard]] const DistrictWork* GetDistrictAt(PlotCoord location) const;
    [[nodiscard]] const DistrictWork* GetDistrictAt(std::int32_t plot) const;
    [[nodiscard]] DistrictWork* EditDistrictAt(std::int32_t plot) const;
    [[nodiscard]] bool IsComplete(std::int32_t type, PlotCoord location) const;
    [[nodiscard]] bool IsPillaged(std::int32_t type, PlotCoord location) const;
    [[nodiscard]] bool IsPillaged(const DistrictWork* district) const noexcept;
    [[nodiscard]] bool AreAllPillaged(std::int32_t index) const;
    [[nodiscard]] bool IsOccupiedByEnemy(std::int32_t index) const;
    [[nodiscard]] bool IsOccupiedByEnemy(const DistrictWork* district) const;
    [[nodiscard]] bool IsContaminated(std::int32_t index) const;
    [[nodiscard]] bool IsContaminated(const DistrictWork* district) const;
    [[nodiscard]] DistrictWork* GetDistrict(std::int32_t type, bool replacements = false) const;
    [[nodiscard]] DistrictWork* EditDistrictAt(PlotCoord location) const;
    void SetPillaged(std::int32_t type, PlotCoord location, bool value, std::int32_t actor,
        std::int32_t transfer, CityBuildQueue& queue);
    void SetPillaged(DistrictWork* district, bool value, std::int32_t actor,
        std::int32_t transfer, CityBuildQueue& queue);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Districts
public:
    // XP2 declaration 0x2884c70
    DistrictProduction();
    // XP2 declaration 0x2884cb0
    ~DistrictProduction();
    // No separate body
    DistrictProduction(GameCore::City::Districts &&);
    // XP2 declaration 0x28b0180
    GameCore::City::Districts & operator=(GameCore::City::Districts && other);
    // XP2 declaration 0x2429840
    uint size() const;
    // XP2 declaration 0x28869f0
    c6::DistrictProduction::MatchNextFunction GetMatchContaminated() const;
    // XP2 declaration 0x2886a20
    c6::DistrictProduction::MatchNextFunction GetMatchOccupiedByEnemy() const;
    // XP2 declaration 0x2886660
    const GameCore::District::Instance * GetNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex) const;
    // XP2 declaration 0x28864a0
    const GameCore::District::Instance * GetNext(c6::DistrictProduction::MatchNextFunction kFunc, uint uiWantIndex) const;
    // XP2 declaration 0x28868f0
    GameCore::District::Instance * EditNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex);
    // XP2 declaration 0x2886730  stock game-access
    GameCore::District::Instance * EditNext(c6::DistrictProduction::MatchNextFunction kFunc, uint uiWantIndex);
    // XP2 declaration 0x2886800  stock game-access
    GameCore::District::Instance * EditNext(GameCore::DistrictTypes eDistrictType, c6::DistrictProduction::MatchNextFunction kFunc, uint uiWantIndex);
    // XP2 declaration 0x2885490
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct ProjectConversion {
    std::int32_t yield, percent;
};

struct ProjectRequirement {
    std::int32_t project, minimum;
};

struct ProjectStartCost {
    std::int32_t project, resource, amount;
};

struct ProjectDefinition {
    std::string type{};
    std::uint32_t hash = 0;
    std::optional<std::string> cost_group{}; // Project property 0x49a686f6.
    std::int32_t cost = 0, model = -1, parameter = 0;
    std::int32_t visual_building = -1, create_building = -1;
    std::span<const ProjectConversion> conversions{};
    std::span<const std::int32_t> consumed_buildings{};
    bool outer_repair = false, unlocks_from_effect = false;
    bool xp1_unlocks_from_effect = false, xp2_unlocks_from_effect = false;
    bool hero = false;
    std::optional<std::int32_t> simultaneous_limit{}, player_limit{};
    std::span<const ProjectRequirement> prerequisites{};
    std::int32_t technology = -1, civic = -1, required_building = -1;
    std::int32_t prerequisite_district = -1;
    std::span<const std::int32_t> replacements{};
    // A present Project_MODE row with unresolved resource uses -1.
    std::optional<std::int32_t> product_resource{};
    // Base project row, distinct from the XP2 required_building above.
    std::int32_t prerequisite_resource = -1, prerequisite_building = -1;
    bool space_race = false, present = true;
};

struct ProjectStats {
    std::vector<std::int32_t> counts;
    std::map<std::uint32_t, std::int32_t> groups{};
    void ProjectAdvanced(std::int32_t index);
    void IncrementNumProjectsAdvanced(std::int32_t index);
    [[nodiscard]] std::int32_t GetNumProjectsAdvanced(std::int32_t index) const noexcept;
};

struct OuterDefenseRepair {
    std::span<DistrictWork* const> districts;
    CityEndEffects& effects;
    std::int32_t heal, hit_points, turn, cooldown;
    [[nodiscard]] std::int32_t GetLastTurnAnyDistrictDamaged() const;
    [[nodiscard]] std::int32_t GetHighestOuterDefenseDamage() const;
    bool ApplyOuterDefenseHealing(std::int32_t amount_q8) const;
};

enum class ProjectEvent : std::uint32_t {
    front = 0x2842ce14, progress = 0x4d2a6519, finished = 0x3182bc8e
};

struct ProjectProduction {
    std::span<const ProjectDefinition> definitions;
    ProjectStats& stats;
    [[nodiscard]] std::uint32_t GetProjectCostGroup(std::int32_t index) const;
    ProductionCosts scaling{};
    CityYields* yields = nullptr;
    std::int32_t conversion_bonus_percent = 0;
    std::span<const ProjectStartCost> costs{};
    PlayerResources* resources = nullptr;
    bool major = true;
    ResourceEffects resource_effects{};
    std::function<void(std::int32_t resource, std::int32_t amount)> consume{};
    std::span<CityBuildQueue* const> cities{};
    std::function<bool(ProductionItem)> banned{};
    std::function<bool(std::int32_t)> allowed{}, has_tech{}, has_civic{};
    std::function<bool(std::int32_t district)> can_ever_zone{};
    std::function<bool(std::int32_t resource)> can_access_resource{};
    // Bind the hero query for hero projects, and product queries for Project_MODE.
    std::function<bool(std::int32_t, bool preview, ProductionDiagnostics*)> hero_requirements{};
    std::function<bool()> products_allowed{}, product_slot{};
    std::function<bool(std::int32_t resource)> can_create_product{};
    std::function<bool(std::int32_t resource, bool final_check, ProductionDiagnostics*)> corporation{};
    // Additional host restrictions.
    std::function<bool(std::int32_t)> requirements{};
    std::int32_t move_capital_project = -1;
    bool capital = false, original_owner = true, owns_original_capital = true;
    OuterDefenseRepair* repair = nullptr;
    const BuildingCompletion* buildings = nullptr;
    ProductionRules visual_rules{};
    std::function<void(std::int32_t building)> remove_building{}, create_building{};
    std::function<void()> move_capital{};
    std::function<void(std::int32_t)> started{}, player_signal{}, game_signal{};
    std::function<void(ProjectEvent, std::int32_t index, std::int32_t visual)> report{};
};

struct ProgressUpdateParameters {
    std::int32_t amount_q8 = 0;
    std::int32_t progress_q8 = 0;
    std::int32_t multiplier_q8 = 256;
    std::string type;
    // Linux XP2 RVA 0x285f560
    ProgressUpdateParameters() = default;

#if 0 // XP2 scaffold
// GameCore::City::BuildQueue::ProgressUpdateParameters
public:
    // XP2 declaration 0x285f5d0
    ~ProgressUpdateParameters();
#endif // XP2 scaffold
};

struct BuildProgressStatus {
    // Linux XP2 RVA 0x285f5a0
    BuildProgressStatus() = default;
    std::int32_t cost = 0;
    std::int32_t progress_q8 = 0;
    bool finished = false;
};

// Borrow a city's production query and its pending project yields.
struct BuildYields {
    std::function<GameAttribute(std::uint32_t kind)> calculate;
    std::function<void()> clear_project;
};

enum class QueueChange : std::uint32_t { new_front = 0xd3a03c77, cleared = 0x6f471c0c };

// Bind to the owning city. A new front handler may itself reject and remove
// its front with JustPopFront, leaving another entry to check.
struct QueueEffects {
    bool uninitializing = false;
    bool delayed_death = false;
    std::function<void(const BuildQueueNode&)> release_reservation{};
    std::array<std::function<bool()>, 4> new_front{}; // ProductionKind order
    std::function<void(QueueChange)> report{};
    std::function<void(std::int32_t index)> report_removed{}; // 0x2b00ae42
    std::function<void()> choose_production{};
    // Bound handlers replace the generic front and reservation callbacks for their categories.
    const UnitTraining* units = nullptr;
    DistrictProduction* districts = nullptr;
    ProjectProduction* projects = nullptr;
    const BuildingProduction* buildings = nullptr;
    std::function<void(std::int32_t index)> report_inserted{}; // 0xd3a03c77 with index
    std::function<ProductionRules(const BuildQueueNode&)> rules_for{};
    const PillageEffects* pillage = nullptr;
};

struct ProductionCatalogSizes {
    std::size_t buildings, units, districts, projects, features;
};

struct CityBuildQueue {
    std::vector<BuildQueueNode> entries;
    [[nodiscard]] const std::vector<BuildQueueNode>& GetQueue() const noexcept;
    [[nodiscard]] std::vector<BuildQueueNode>& GetQueue() noexcept;
    [[nodiscard]] bool IsEmpty() const noexcept;
    [[nodiscard]] bool IsEmpty() noexcept;
    [[nodiscard]] const BuildQueueNode* Front() const noexcept;
    [[nodiscard]] BuildQueueNode* Front() noexcept;
    std::vector<std::int32_t> units_q8;
    std::vector<std::int32_t> buildings_q8;
    std::vector<std::int16_t> construction_plots;  // Building index, -1 if absent.
    std::vector<std::int32_t> districts_q8;
    std::vector<std::int32_t> projects_q8;
    std::vector<DistrictBuildingModifier> district_building_modifiers;
    std::int32_t overflow_q8 = 0;
    std::int32_t salvage_q8 = 0;
    std::uint32_t previous_type_hash = 0;
    bool pending_front = false;
    bool ignore_strategic_resources = false;
    QueueEffects effects{};
    std::vector<CityUnitModifier> unit_modifiers{};
    std::vector<std::int16_t> zoning_plots{};
    // One Q8 factor per definition, initialized to 256 when loading the catalog.
    std::vector<std::int32_t> building_multipliers_q8{}, district_multipliers_q8{}, project_multipliers_q8{};
    std::vector<std::int32_t> district_feature_multipliers_q8{};
    std::int32_t wonder_q8 = 256, river_wonder_q8 = 256, river_district_q8 = 256;
    std::int32_t building_q8 = 256, non_wonder_q8 = 256, city_unit_q8 = 256, district_q8 = 256;
    std::int32_t adjacent_city_river_building_q8 = 256, adjacent_city_river_district_q8 = 256;
    std::int32_t strategic_resource_modifier_q8 = 0;

    found_city::Record* parent = nullptr;
    PurchaseYield production_yield = PurchaseYield::production;

    // Linux XP2 RVA 0x284d2a0
    CityBuildQueue() = default;
    bool Write(std::ostream&, const BuildQueueNode&, const ProductionStream&) const;
    bool Read(std::istream&, BuildQueueNode&, const ProductionStream&);
    void Reset(ProductionCatalogSizes);
    void Initialize(found_city::Record&, PurchaseYield, ProductionCatalogSizes);
    [[nodiscard]] const found_city::Record& GetCity() const;
    [[nodiscard]] found_city::Record& EditCity();
    void DoFoundCity();
    void RemoveAllIncompleteBuildings();
    void CopyFromOperationNode(BuildQueueNode&, const BuildOperation&);
    void ApplyZoningFeatureMultiplier(const Map::Plot&, std::int32_t& result_q8) const;
    [[nodiscard]] static bool MatchesDistrictRepair(std::int32_t type, const DistrictWork* excluded,
        const DistrictWork& candidate);
    [[nodiscard]] std::int32_t GetZoningPlot(std::int32_t index) const noexcept;
    void SetZoningPlot(std::int32_t index, std::int32_t plot) noexcept;
    [[nodiscard]] bool HasDistrictBeenPlaced(std::int32_t index) const noexcept;
    [[nodiscard]] std::int32_t GetDistrictConstructionPlot(std::int32_t index) const;
    [[nodiscard]] bool IsZoningPlotRiver(std::int32_t index) const;
    [[nodiscard]] std::int32_t IsZoningPlotValidAdjacentNaturalWonder(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetAdjacentCityRiverDistrictProductionMultiplier() const;
    [[nodiscard]] std::int32_t GetAdjacentCityRiverDistrictProductionMultiplierCalculated(
        std::int32_t index, std::int32_t fallback_plot = -1) const;
    [[nodiscard]] std::int32_t GetDistrictProductionCost(std::int32_t index, std::int32_t feature = -1) const;
    [[nodiscard]] std::int32_t GetDistrictProductionMultiplier(std::int32_t index) const;
    void SetDistrictPercentComplete(std::int32_t index, std::int32_t percent);
    void RemoveDistrictProgress(const DistrictWork* district);
    void RemoveDistrictBuildings(const DistrictWork*);
    void RemoveDistrictDependentBuildings(std::int32_t district);
    [[nodiscard]] std::int32_t GetRequiredDistrict(std::int32_t building) const;
    [[nodiscard]] std::int32_t PillageRepairPercent() const;
    std::int32_t OnDistrictPillagedStateChanged(const DistrictWork* district);
    [[nodiscard]] bool CanZone(std::int32_t index, std::int32_t plot, bool preview = false,
        ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool CanZoneFront(std::int32_t index, std::int32_t plot,
        ZoningResults* results = nullptr, ZoningOptions options = {}) const;
    bool SetDistrictPlacement(const DistrictWork&, PlotCoord) const;
    bool SetDistrictPlacement(const DistrictWork&, std::int32_t x, std::int32_t y) const;
    bool OnNewFrontDistrict();
    void RepairDistrict(DistrictWork& district);
    bool PreCreateCanalConnection(std::int32_t index, std::int32_t plot, std::int32_t connection);
    bool PreCreateDistrict(std::int32_t index, std::int32_t plot);
    bool CreateDistrict(std::int32_t index, std::int32_t plot, std::int32_t percent);
    bool PostCreateDistrict(std::int32_t index, std::int32_t plot, bool report);
    void UpdateDistrictProgress(const BuildQueueNode& node, const ProductionRules& rules,
        ProgressUpdateParameters& update);
    bool CheckIfDistrictFinished(const ProductionRules& rules, BuildProgressStatus& status);

    [[nodiscard]] std::int32_t GetProjectProductionCost(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetProjectProductionMultiplier(std::int32_t index) const;
    [[nodiscard]] bool CanAdvance(std::int32_t index, bool queued = true, bool preview = false,
        ProductionDiagnostics* = nullptr) const;
    bool OnNewFrontProject();
    bool PostCreateProject(std::int32_t index);
    void UpdateProjectProgress(const BuildQueueNode& node, const ProductionRules& rules,
        ProgressUpdateParameters& update);
    bool CheckIfProjectFinished(const ProductionRules& rules, BuildProgressStatus& status);

    void ChangeBuildingProductionModifier(std::int32_t index, std::int32_t percent);
    void ChangeDistrictProductionModifier(std::int32_t index, std::int32_t percent);
    void ChangeProjectProductionModifier(std::int32_t index, std::int32_t percent);
    void ChangeDistrictProductionModifier(std::int32_t percent) noexcept;
    void ChangeRiverDistrictProductionModifier(std::int32_t percent) noexcept;
    void ChangeRiverWonderProductionModifier(std::int32_t percent) noexcept;
    void ChangeWonderProductionModifier(std::int32_t percent) noexcept;
    void ChangeBuildingProductionModifier(std::int32_t percent) noexcept;
    void ChangeBuildingNonWonderProductionModifier(std::int32_t percent) noexcept;
    void ChangeCityUnitProductionModifier(std::int32_t percent) noexcept;
    void ChangeAdjacentCityRiverBuildingProductionModifier(std::int32_t percent) noexcept;
    void ChangeAdjacentCityRiverDistrictProductionModifier(std::int32_t percent) noexcept;
    void ChangeDistrictAdjacentNaturalWonderProductionModifier(std::int32_t percent, std::int32_t feature);
    [[nodiscard]] std::int32_t GetBuildingProductionMultiplier(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetBuildingNonWonderProductionModifier() const noexcept;
    [[nodiscard]] std::int32_t GetAdjacentCityRiverBuildingProductionMultiplier() const noexcept;
    [[nodiscard]] std::int32_t GetCityUnitProductionModifier() const noexcept;
    [[nodiscard]] std::int32_t GetDistrictProductionModifier() const noexcept;
    [[nodiscard]] std::int32_t GetBuildingProductionModifier() const noexcept;
    [[nodiscard]] std::int32_t GetAdjacentCityRiverBuildingProductionMultiplierCalculated(std::int32_t index) const;

    void ChangeProductionModifier(std::int32_t index, std::int32_t percent);
    void ChangeCorpsArmiesProductionDiscount(std::int32_t index, std::int32_t percent);
    void ChangeStrategicResourceRequirementModifier(std::int32_t percent) noexcept;
    void ChangeExtraUnitCopy(std::int32_t index, std::int32_t delta) noexcept;
    void ChangeExtraUnitCopyTag(std::string tag, std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraUnitCopy(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitProductionMultiplier(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitResourceCost(std::int32_t index, std::int32_t formation) const;
    [[nodiscard]] std::int32_t GetUnitCorpsProductionCost(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitArmyProductionCost(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitProductionCost(std::int32_t index, std::int32_t formation) const;
    [[nodiscard]] std::int32_t GetCorpsArmiesProductionDiscount(std::int32_t index) const;
    [[nodiscard]] bool IsValidDomainForUnit(std::int32_t index) const;
    [[nodiscard]] bool CanTrain(std::int32_t index, std::int32_t formation, bool queued,
        bool skip_stock_check = false, bool preview = false, bool ignore_prerequisites = false,
        ProductionDiagnostics* = nullptr) const;
    bool OnNewFrontUnit();
    void RemoveReservedResources(const BuildQueueNode* node);
    [[nodiscard]] bool CanProduce(const CityOperationManager&, std::uint32_t hash, bool preview, std::int32_t plot,
        ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool CanProduce(const CityOperationManager&, const BuildRequest&, bool preview,
        ProductionDiagnostics* = nullptr) const;
    bool AddOrder(const BuildRequest&);
    // Local convenience wrapper for insertion mode 2.
    bool AddFrontOrder(BuildQueueNode node) { return AddOrder(node, BuildInsertMode::front); }
    bool AddOrder(BuildQueueNode node, BuildInsertMode mode, std::int32_t index = -1, std::int32_t source = -1);
    void Remove(BuildInsertMode mode, std::int32_t index = -1);
    void RemoveAll();
    void UpdateUnitProgress(const BuildQueueNode& node, const ProductionRules& rules,
        ProgressUpdateParameters& update);
    bool CheckIfUnitFinished(const ProductionRules& rules, BuildProgressStatus& status);
    bool CheckIfBuildFinished(const ProductionRules& rules, BuildProgressStatus& status,
        const BuildingCompletion* completion = nullptr);

    [[nodiscard]] std::int32_t GetBuildingProductionCost(std::int32_t index, std::int32_t feature = -1,
        std::int32_t resource = -1) const;
    [[nodiscard]] std::int32_t GetCurrentProductionBuilding() const noexcept;
    [[nodiscard]] bool CanIgnoreStrategicResourceRequirements() const noexcept;
    void SetIgnoreStrategicResourceRequirements(bool value) noexcept;
    [[nodiscard]] bool HasBuildingBeenPlaced(std::int32_t index) const noexcept;
    [[nodiscard]] bool CanConstruct(std::int32_t index, ConstructionResults&, bool queued = false,
        ConstructionOptions options = {}) const;
    [[nodiscard]] bool CanConstruct(std::int32_t index, std::int32_t plot, bool preview = false,
        ConstructionOptions options = {}, bool queued = false, ProductionDiagnostics* = nullptr) const;
    bool OnNewFrontBuilding();
    bool CreateBuilding(std::int32_t index, std::int32_t plot, std::int32_t percent,
        bool replace, bool salvage);
    bool RemoveBuilding(std::int32_t index);
    bool JustRemoveBuilding(std::int32_t index, const BuildingWork& work);
    bool PreCreateBuilding(std::int32_t index, std::int32_t requested_plot,
        const ProductionRules& rules, const BuildingCompletion& completion);
    void UpdateBuildingProgress(const BuildQueueNode& node, const ProductionRules& rules,
        ProgressUpdateParameters& update, const BuildingCompletion* completion);
    [[nodiscard]] std::uint32_t GetSize() const noexcept;
    [[nodiscard]] const BuildQueueNode* GetAt(std::uint32_t index) const noexcept;
    void OnRemoveFrontEntry();
    void JustPopFront();
    void PopFront();
    bool OnNewFrontEntry();
    bool DoNewFrontCheck();
    void Clear();
    void CheckActiveProduction();
    void CheckProduction();

    [[nodiscard]] bool ProductionHashToOrderType(std::uint32_t key, ProductionKind* kind, std::int32_t* index) const;
    [[nodiscard]] std::uint32_t NumEntries(std::uint32_t key) const;
    [[nodiscard]] std::int32_t GetProgress(std::uint32_t key) const;
    [[nodiscard]] bool HasProductionProgress(std::uint32_t key) const;
    [[nodiscard]] std::int32_t GetPercentComplete(std::uint32_t key) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(std::uint32_t key, std::uint32_t formation, const CityYields&) const;
    [[nodiscard]] std::uint32_t NumEntries(ProductionItem item) const noexcept;
    [[nodiscard]] bool IsBuildingQueued(std::int32_t index) const noexcept;
    [[nodiscard]] std::int32_t GetCurrentProduction(ProductionKind kind) const noexcept;
    [[nodiscard]] std::int32_t GetCurrentProductionTypeModifier() const noexcept;
    [[nodiscard]] std::uint32_t GetCurrentProductionKind() const noexcept;
    [[nodiscard]] std::uint32_t GetPreviousProductionTypeHash() const noexcept;
    [[nodiscard]] std::int32_t GetCurrentBuildProgress() const;  // raw Q8
    [[nodiscard]] std::int32_t GetCurrentBuildProgressRequired(const ProductionCostQueries& costs) const;
    [[nodiscard]] std::int32_t GetProgress(ProductionItem item) const;  // whole
    [[nodiscard]] bool HasProductionProgress(ProductionItem item) const;
    [[nodiscard]] std::int32_t GetPercentComplete(ProductionItem item, std::int32_t cost) const;
    void SetBuildingPercentComplete(std::int32_t index, std::int32_t cost, std::int32_t percent);
    void SetDistrictPercentComplete(std::int32_t index, std::int32_t cost, std::int32_t percent);

    void AddDistrictBuildingModifier(std::int32_t district, std::int32_t percent);
    void RemoveDistrictBuildingModifier(std::int32_t district, std::int32_t percent);
    [[nodiscard]] std::int32_t GetTotalDistrictBuildingModifier(std::int32_t district) const noexcept;

    [[nodiscard]] std::int32_t GetTurnsLeft(ProductionItem item, const ProductionRules& rules,
        std::int32_t yield_q8, std::int32_t adjustment_q8 = 0, std::int32_t feature = -1) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(const ProductionRules& rules, std::int32_t yield_q8) const;

    using FeatureOverride = std::pair<std::int32_t, std::int32_t>; // District, feature
    std::vector<FeatureOverride> valid_district_features{};
    void SetModifierValidFeatureDistricts(std::int32_t district, std::int32_t feature);
    void RemoveModifierValidFeatureDistricts(std::int32_t district, std::int32_t feature);
    [[nodiscard]] std::vector<FeatureOverride> GetModifierValidFeatureDistricts() const;
    [[nodiscard]] bool GetValidFeatureForDistrict(std::int32_t district, std::int32_t feature) const;
    std::vector<bool> valid_wonder_features{};
    std::vector<std::int32_t> wonder_feature_multipliers_q8{};
    void SetModifierValidFeatureWonders(std::int32_t feature, bool valid);
    [[nodiscard]] bool GetValidFeatureForWonder(std::int32_t feature) const noexcept;
    void ChangeWonderAdjacentNaturalWonderProductionModifier(std::int32_t percent, std::int32_t feature);
    [[nodiscard]] bool IsConstructionPlotRiver(std::int32_t index) const;
    [[nodiscard]] std::int32_t IsConstructionPlotValidAdjacentNaturalWonder(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetConstructionPlot(std::int32_t index) const noexcept;
    void SetConstructionPlot(std::int32_t index, std::int32_t plot) noexcept;
    bool PostCreateBuilding(std::int32_t index, std::int32_t plot, const BuildingCompletion& completion);
    bool CheckIfBuildingFinished(const BuildQueueNode* node, const ProductionRules& rules,
        BuildProgressStatus& status, const BuildingCompletion* completion = nullptr);
    bool CheckIfBuildingFinished(const ProductionRules& rules, BuildProgressStatus& status,
        const BuildingCompletion* completion = nullptr);

    // True means an order completed. Bound districts and projects supply costs
    // and hashes. Unbound categories retain the resolved arithmetic path.
    bool AddProgress(const ProductionRules& rules, std::int32_t amount_q8,
        std::int32_t base_q8, bool allow_overflow, const BuildingCompletion* completion = nullptr);
    bool AddProgress(const ProductionRules& rules, std::int32_t amount_q8,
        const BuildingCompletion* completion = nullptr);
    bool FinishProgress(const ProductionRules& rules, const BuildingCompletion* completion = nullptr);
    bool AddSalvageProgress(const ProductionRules& rules, std::int32_t amount_q8,
        ProductionOwnerTurn owner_turn, const BuildingCompletion* completion = nullptr);
    bool DoBuilds(const ProductionRules& rules, const BuildYields& yields,
        const BuildingCompletion* completion = nullptr);
    bool DoTurnActivate(const ProductionRules& rules, const BuildYields& yields,
        const BuildingCompletion* completion = nullptr);
    bool DoTurnActivate(const ProductionRules& rules, std::int32_t yield_q8, std::int32_t base_q8,
        const BuildingCompletion* completion = nullptr);
    void ClearOverflow() noexcept;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::BuildQueue
public:
    // No separate body
    GameCore::FixedPoint GetDistrictAdjacentNaturalWonderProductionModifier(GameCore::FeatureTypes) const;
    // No separate body
    GameCore::FixedPoint GetCityUnitProductionMultiplier(GameCore::UnitTypes) const;
    // No separate body
    GameCore::FixedPoint GetRiverDistrictProductionMultiplier() const;
    // No separate body
    GameCore::FixedPoint GetWonderProductionMultiplier() const;
    // No separate body
    GameCore::FixedPoint GetRiverWonderProductionMultiplier() const;
    // No separate body
    GameCore::FixedPoint GetWonderAdjacentNaturalWonderProductionModifier(GameCore::FeatureTypes) const;
    // No separate body
    const GameCore::FixedPoint GetStrategicResourceRequirementModifier();
    // XP2 declaration 0x285ce10
    void RestoreVisualState();
    // XP2 declaration 0x285ce20
    void RestoreVisibility();
    // XP2 declaration 0x285ce30
    AutoVariableString toString() const;
protected:
    // No separate body
    CityBuildQueue(const GameCore::City::BuildQueue &);
    // No separate body
    GameCore::City::BuildQueue & operator=(const GameCore::City::BuildQueue &);
    // XP2 declaration 0x285d290
    uint GetConstructionLocationListSize() const;
    // XP2 declaration 0x285d2a0
    uint GetConstructionLocationList(short * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d300
    uint GetUnitListSize() const;
    // XP2 declaration 0x285d310
    void GetUnitsProgress(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d370
    void GetUnitsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d3d0
    void GetUnitsCorpsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d430
    void GetUnitsArmyCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d490
    void GetUnitsResourceCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d510
    void GetUnitsCorpsResourceCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d5a0
    void GetUnitsArmyResourceCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d630
    uint GetBuildingListSize() const;
    // XP2 declaration 0x285d640
    void GetBuildingsProgress(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d6a0
    void GetBuildingsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d700
    uint GetDistrictListSize() const;
    // XP2 declaration 0x285d710
    void GetDistrictsProgress(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d770
    void GetDistrictsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d7d0
    uint GetProjectListSize() const;
    // XP2 declaration 0x285d7e0
    void GetProjectsProgress(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d840
    void GetProjectsCost(int * pkBuffer, uint uiBufferSize) const;
#endif // XP2 scaffold
};

}  // namespace c6

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Buildings
namespace GameCore::City {
class Buildings {
private:
    using BuildingTypeArray = Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1, 0> >;
    using PlotBuildingTypeFixedArray = Types::InlineVector<GameCore::BuildingTypes, 3>;
public:
    // XP2 declaration 0x2863580  stock constructor
    Buildings();
    // XP2 declaration 0x2863730
    ~Buildings();
    // XP2 declaration 0x2863c30
    GameCore::City::Buildings & operator=(const GameCore::City::Buildings & source);
    // XP2 declaration 0x2869290  stock game-access
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x2864660
    uint GetNumBuildings() const;
    // XP2 declaration 0x2864f30
    void RestoreVisualState();
    // XP2 declaration 0x2865260
    void RestoreVisibility();
    // XP2 declaration 0x2865ee0
    bool CanTradeGreatWorks(GameCore::GreatWorkListIndex iExistingWork, GameCore::GreatWorkListIndex iTradedWork) const;
    // No separate body
    const GameCore::City::ExtraGreatWorkSlotsArray & GetExtraGreatWorkSlots() const;
    // No separate body
    void SetNumUnitsSupported(GameCore::BuildingTypes, short);
    // XP2 declaration 0x28682c0
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x28683a0
    bool HasGreatWorkInTile(GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::PlotCoord kCoord) const;
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;  // offset 0x0
    Types::Vector<short, Types::LinearAlloc::Default<1, 0> > m_aiBuildingLoc;  // offset 0x8
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_abPillaged;  // offset 0x20
    Types::Vector<short, Types::LinearAlloc::Default<1, 0> > m_aeEraCreated;  // offset 0x38
    Types::Vector<short, Types::LinearAlloc::Default<1, 0> > m_aiNumUnitsSupported;  // offset 0x50
    GameCore::City::BuildingYieldModifierArray m_aYieldModifiers;  // offset 0x68
    GameCore::City::BuildingYieldModifierArray m_aYieldChanges;  // offset 0x80
    GameCore::City::BuildingYieldModifierArray m_aYieldChangesCityStates;  // offset 0x98
    GameCore::City::WonderYieldModifierArray m_aWonderYieldChanges;  // offset 0xb0
    GameCore::City::GreatWorkBuildingArray m_aGreatWorkBuildings;  // offset 0xc8
    GameCore::City::ExtraGreatWorkSlotsArray m_aExtraGreatWorks;  // offset 0xe0
    GameCore::City::YieldChangeFromFeaturesArray m_aYieldChangeFromFeatures;  // offset 0xf8
    GameCore::City::BuildingNameArray m_aBuildingNameOverrides;  // offset 0x110
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Operations::Build::ClassParameters
namespace GameCore::City::Operations {
struct Build::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2822a70
    virtual ~ClassParameters();  // virtual slot 0
    // XP2 declaration 0x270c060
    ClassParameters(GameCore::City::Operations::Build::ClassParameters &&);
    // XP2 declaration 0x270c0e0
    ClassParameters(const GameCore::City::Operations::Build::ClassParameters &);
    // XP2 declaration 0x2861a80
    GameCore::City::Operations::Build::ClassParameters & operator=(GameCore::City::Operations::Build::ClassParameters &&);
    // XP2 declaration 0x2861b50
    GameCore::City::Operations::Build::ClassParameters & operator=(const GameCore::City::Operations::Build::ClassParameters &);
    GameCore::UnitTypes eUnitType;  // offset 0xc
    GameCore::BuildingTypes eBuildingType;  // offset 0x10
    GameCore::DistrictTypes eDistrictType;  // offset 0x14
    GameCore::ProjectTypes eProjectType;  // offset 0x18
    GameCore::MilitaryFormationTypes eMilitaryFormationType;  // offset 0x1c
    uint uiModifiers;  // offset 0x20
    GameCore::PlotCoord kLocation;  // offset 0x24
    // No separate body
    uint GetModifiers() const;
    // XP2 declaration 0x28218c0
    virtual bool Write(Data::TypedVariantMap & kParameters) const;  // virtual slot 5
    // XP2 declaration 0x28218d0
    virtual AutoVariableString toString() const;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Rules::Units::Instance
namespace GameCore::Rules::Units {
class Instance : public GameCore::Rules::Units::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bf56c0
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2bf3fe0
    Instance();
    // XP2 declaration 0x2bf3fb0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bf3fd0
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bf56e0
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2bf4040
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2bf4050
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bf4010
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bf4020
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
protected:
    uint m_uiLastReadVersion;  // offset 0x8
};
}
#endif // XP2 scaffold
