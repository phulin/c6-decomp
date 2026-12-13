#pragma once

#include "c6/attribute.hpp"
#include "c6/estimates.hpp"
#include "c6/growth.hpp"
#include "c6/game_components.hpp"
#include "c6/random.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace c6 { struct CityYields; }
namespace c6::civics { struct GameCulture; struct PlayerCulture; }
namespace c6::initialization { struct Player; }
namespace c6::resource_reveal { struct Resources; }

namespace c6::initialization { struct GameSignals; struct Initializer; }

namespace c6::research {

using TechId = std::int32_t;
inline constexpr TechId no_tech = -1;

struct Technology {
    std::int32_t cost;
    std::int32_t era = -1;
    bool repeatable = false;
    bool hidden_until_prereq_complete = false;
    // Definition references and matching random costs in collection order.
    std::vector<TechId> prerequisites{};
    bool random_prereqs = false;
    std::vector<std::int32_t> random_costs{};
    bool present = true;
    // Optional ordered Boosts row indices. A negative index is a null reference.
    // Without a collection, derive the references from matching rows.
    std::optional<std::vector<std::int32_t>> boost_refs{};
    std::uint32_t hash = 0;
    std::string type_name{};
    void SetTechnologyType(const char* name);
    [[nodiscard]] const char* GetTechnologyType() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::uint32_t GetTechnologyTypeHash() const;
    [[nodiscard]] std::int32_t GetCost() const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::Technology
public:
    // XP2 declaration 0x22709c0
    Technology();
    // XP2 declaration 0x2280a80
    // XP2 declaration 0x2280b60
    virtual ~Technology();  // virtual slot 0
    // No separate body
    Technology(const GameCore::Definition::Technology &);
    // No separate body
    Technology(GameCore::Definition::Technology &&);
    // No separate body
    GameCore::Definition::Technology & operator=(const GameCore::Definition::Technology &);
    // No separate body
    GameCore::Definition::Technology & operator=(GameCore::Definition::Technology &&);
    // XP2 declaration 0x210ce20
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2270b20
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fccd30  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2309e70
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231e890  stock catalog-id
    const char * GetTypeName() const;
    // No separate body
    const char * GetAdvisorType() const;
    // XP2 declaration 0x22194c0
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x2832d30  stock definition
    bool IsBarbarianFree() const;
    // XP2 declaration 0x2270b30
    void SetIsBarbarianFree(bool barbarianFree);
    // XP2 declaration 0x2270b40
    void SetCost(int32 cost);
    // XP2 declaration 0x263d620  stock definition
    bool IsCritical() const;
    // XP2 declaration 0x2270b50
    void SetIsCritical(bool critical);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x2219520
    void SetDescription(const char * description);
    // XP2 declaration 0x21d6240  stock definition
    bool IsEmbarkAll() const;
    // XP2 declaration 0x2270b60
    void SetIsEmbarkAll(bool embarkAll);
    // XP2 declaration 0x2baaa60  stock definition
    const char * GetEmbarkUnitType() const;
    // XP2 declaration 0x2219580
    void SetEmbarkUnitType(const char * embarkUnitType);
    // XP2 declaration 0x21e3a00  stock definition
    const char * GetEraType() const;
    // XP2 declaration 0x22195e0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x21e39f0
    const char * GetName() const;
    // XP2 declaration 0x2219600
    void SetName(const char * name);
    // XP2 declaration 0x2189420  stock definition
    bool IsRepeatable() const;
    // XP2 declaration 0x2270b70
    void SetIsRepeatable(bool repeatable);
    // No separate body
    GameCore::Optional<int> GetUITreeRow() const;
    // XP2 declaration 0x2270b80
    void SetUITreeRow(const GameCore::Optional<int> & uITreeRow);
    // XP2 declaration 0x1fcca50  stock definition
    const GameCore::Definition::BoostReferenceCollection & GetBoostCollectionReference() const;
    // XP2 declaration 0x2321ef0
    void SetBoostCollectionReference(GameCore::Definition::BoostReferenceCollection && boostCollectionReference);
    // XP2 declaration 0x21d62a0
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollectionReference() const;
    // XP2 declaration 0x2321f20
    void SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
    // XP2 declaration 0x21d62b0
    const GameCore::Definition::DistrictReferenceCollection & GetDistrictCollectionReference() const;
    // XP2 declaration 0x2321f50
    void SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
    // XP2 declaration 0x21d6230
    const GameCore::Definition::Unit * GetEmbarkUnitReference() const;
    // XP2 declaration 0x2321f80
    void SetEmbarkUnitReference(const GameCore::Definition::Unit * embarkUnitReference);
    // XP2 declaration 0x20de450  stock definition
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2321fb0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x21d62d0
    const GameCore::Definition::ImprovementReferenceCollection & GetImprovementCollection() const;
    // XP2 declaration 0x2322240
    void SetImprovementCollection(GameCore::Definition::ImprovementReferenceCollection && improvementCollection);
    // XP2 declaration 0x21d6280
    const GameCore::Definition::Improvement_TourismReferenceCollection & GetImprovementTourismCollection() const;
    // XP2 declaration 0x2322300
    void SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
    // No separate body
    const GameCore::Definition::UnitReferenceCollection & GetMandatoryObsoleteTechCollection() const;
    // XP2 declaration 0x2322330
    void SetMandatoryObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection);
    // No separate body
    const GameCore::Definition::UnitReferenceCollection & GetObsoleteTechCollection() const;
    // XP2 declaration 0x2322360
    void SetObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && obsoleteTechCollection);
    // XP2 declaration 0x21d6300
    const GameCore::Definition::PolicyReferenceCollection & GetPolicyCollection() const;
    // XP2 declaration 0x2322390
    void SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection);
    // XP2 declaration 0x252ad20  stock definition
    const GameCore::Definition::TechnologyPrereqReferenceCollection & GetPrereqTechCollection() const;
    // XP2 declaration 0x2322680
    void SetPrereqTechCollection(GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection);
    // XP2 declaration 0x21d62c0
    const GameCore::Definition::ProjectReferenceCollection & GetProjectCollection() const;
    // XP2 declaration 0x2322740
    void SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection);
    // XP2 declaration 0x21d6270
    const GameCore::Definition::UnitReferenceCollection & GetUnitCollection() const;
    // XP2 declaration 0x2322770
    void SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection);
    // XP2 declaration 0x231e860
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

struct TechNode {
    TechId type;
    bool active = true;
    std::int32_t cost_q8 = -256;
    std::vector<TechId> prerequisites{};
    TechNode();
    TechNode(TechId type, bool active = true, std::int32_t cost_q8 = -256);
    TechNode(TechId type, bool active, std::int32_t cost_q8, std::vector<TechId> prerequisites);
    [[nodiscard]] TechId GetType() const;
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] std::int32_t GetCost() const;
    [[nodiscard]] std::span<const TechId> GetPrereqs() const;
    void AddPrereq(TechId id);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::TechNode
public:
    // XP2 declaration 0x2a2e620
    ~TechNode();
    // XP2 declaration 0x2a2ed40
    TechNode(GameCore::Game::TechNode &&);
    // XP2 declaration 0x2a2eec0
    GameCore::Game::TechNode & operator=(GameCore::Game::TechNode &&);
    // XP2 declaration 0x2a30b40
    TechNode(const GameCore::Game::TechNode &);
    // XP2 declaration 0x2a30ca0
    GameCore::Game::TechNode & operator=(const GameCore::Game::TechNode &);
    // XP2 declaration 0x2a2c630
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Era {
    std::int32_t chronology;
    std::vector<TechId> technologies{};
};

struct BoostRequirement {
    TechId tech = no_tech;
    std::int32_t civic = -1;
};

struct Boost {
    TechId technology;
    std::int32_t percent;
    // A second, resolved civic reference takes precedence over technology cost.
    std::int32_t civic = -1;
    std::vector<BoostRequirement> requirements{};
    TechId boosting_tech = no_tech;
    std::int32_t boost_kind = -1, num_items = 0;
    // A supplied name preserves the original string comparison on a resolved row.
    std::optional<std::string> technology_name{};
    [[nodiscard]] const char* GetTechnologyType() const;

#if 0 // XP2 scaffold
// GameCore::Definition::Boost
public:
    // XP2 declaration 0x2223520
    Boost();
    // XP2 declaration 0x2278cd0
    // XP2 declaration 0x2278da0
    virtual ~Boost();  // virtual slot 0
    // No separate body
    Boost(const GameCore::Definition::Boost &);
    // No separate body
    Boost(GameCore::Definition::Boost &&);
    // No separate body
    GameCore::Definition::Boost & operator=(const GameCore::Definition::Boost &);
    // No separate body
    GameCore::Definition::Boost & operator=(GameCore::Definition::Boost &&);
    // XP2 declaration 0x2284260
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2223760
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22afba0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2849bd0  stock definition
    int32 GetBoost() const;
    // XP2 declaration 0x2223770
    void SetBoost(int32 boost);
    // No separate body
    const char * GetBoostClass() const;
    // XP2 declaration 0x21eb5a0
    void SetBoostClass(const char * boostClass);
    // No separate body
    int32 GetBoostID() const;
    // XP2 declaration 0x2223780
    void SetBoostID(int32 boostID);
    // No separate body
    const char * GetBoostingCivicType() const;
    // XP2 declaration 0x21eb5c0
    void SetBoostingCivicType(const char * boostingCivicType);
    // No separate body
    const char * GetBoostingTechType() const;
    // XP2 declaration 0x21eb620
    void SetBoostingTechType(const char * boostingTechType);
    // No separate body
    const char * GetBuildingType() const;
    // XP2 declaration 0x21eb680
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2a81140  stock definition
    const char * GetCivicType() const;
    // XP2 declaration 0x21eb6e0
    void SetCivicType(const char * civicType);
    // No separate body
    const char * GetDistrictType() const;
    // XP2 declaration 0x21eb740
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2849c60
    const char * GetGovernmentSlotType() const;
    // XP2 declaration 0x21eb7a0
    void SetGovernmentSlotType(const char * governmentSlotType);
    // No separate body
    const char * GetGovernmentTierType() const;
    // XP2 declaration 0x21eb810
    void SetGovernmentTierType(const char * governmentTierType);
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x21eb880
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x1fcd100  stock definition
    int32 GetNumItems() const;
    // XP2 declaration 0x2223790
    void SetNumItems(int32 numItems);
    // XP2 declaration 0x28499a0  stock definition
    const char * GetRequirementSetId() const;
    // XP2 declaration 0x21eb8f0
    void SetRequirementSetId(const char * requirementSetId);
    // XP2 declaration 0x1fcd180  stock definition
    bool IsRequiresResource() const;
    // XP2 declaration 0x22237a0
    void SetIsRequiresResource(bool requiresResource);
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x21eb960
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x21eb9d0
    void SetTechnologyType(const char * technologyType);
    // No separate body
    const char * GetTriggerDescription() const;
    // XP2 declaration 0x21eba40
    void SetTriggerDescription(const char * triggerDescription);
    // No separate body
    int32 GetTriggerId() const;
    // XP2 declaration 0x22237c0
    void SetTriggerId(int32 triggerId);
    // No separate body
    const char * GetTriggerLongDescription() const;
    // XP2 declaration 0x21eba60
    void SetTriggerLongDescription(const char * triggerLongDescription);
    // No separate body
    const char * GetUnit1Type() const;
    // XP2 declaration 0x21eba80
    void SetUnit1Type(const char * unit1Type);
    // No separate body
    const char * GetUnit2Type() const;
    // XP2 declaration 0x21ebaf0
    void SetUnit2Type(const char * unit2Type);
    // XP2 declaration 0x2849c50  stock definition
    const GameCore::Definition::Civic * GetBoostingCivicReference() const;
    // XP2 declaration 0x2284280
    void SetBoostingCivicReference(const GameCore::Definition::Civic * boostingCivicReference);
    // XP2 declaration 0x1fccd20  stock definition
    const GameCore::Definition::Technology * GetBoostingTechReference() const;
    // XP2 declaration 0x22842b0
    void SetBoostingTechReference(const GameCore::Definition::Technology * boostingTechReference);
    // XP2 declaration 0x1fccb90  stock definition
    const GameCore::Definition::BoostName * GetBoostReference() const;
    // XP2 declaration 0x2284340
    void SetBoostReference(const GameCore::Definition::BoostName * boostReference);
    // XP2 declaration 0x1fccc50  stock definition
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2284370
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x1fccdc0  stock definition
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x22843a0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x1fccce0  stock definition
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x22843d0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2849ca0  stock definition
    const GameCore::Definition::GovernmentTier * GetGovernmentTierReference() const;
    // XP2 declaration 0x2284460
    void SetGovernmentTierReference(const GameCore::Definition::GovernmentTier * governmentTierReference);
    // XP2 declaration 0x1fccd00  stock definition
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2284490
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x1fcd1b0  stock definition
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x22844c0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x1fccd40  stock definition
    const GameCore::Definition::Technology * GetTechnologyReference() const;
    // XP2 declaration 0x22844f0
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    // XP2 declaration 0x1fccca0  stock definition
    const GameCore::Definition::Unit * GetUnit1Reference() const;
    // XP2 declaration 0x2284520
    void SetUnit1Reference(const GameCore::Definition::Unit * unit1Reference);
    // XP2 declaration 0x1fcccc0
    const GameCore::Definition::Unit * GetUnit2Reference() const;
    // XP2 declaration 0x2284550
    void SetUnit2Reference(const GameCore::Definition::Unit * unit2Reference);
    // XP2 declaration 0x231af20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
#endif // XP2 scaffold
};

// The initialized graph can differ from the definition table and iteration order.
// Technology and era references are resolved collection indexes.
struct GameTechs final : components::Component {
    explicit GameTechs(std::int32_t speed_percent = 100);

    std::uint64_t archive_id;
    std::vector<Technology> definitions;
    // One nullable PrereqTech name per object, in collection order.
    std::vector<std::optional<std::string>> unit_techs, building_techs, improvement_techs, district_techs;
    std::vector<TechNode> nodes;
    std::vector<TechId> iteration;
    std::vector<Boost> boosts;
    const civics::GameCulture* culture = nullptr; // For mixed boost rows.
    std::vector<Era> eras;
    std::int32_t current_era = -1;
    std::int32_t after_era_percent_change = 20;
    std::int32_t before_era_percent_change = -20;

    static void RegisterComponent(components::Game&, const char* name, components::Factory);
    static std::unique_ptr<GameTechs> CreateComponent(Random* gameplay, std::int32_t speed_percent = 100);
    static const GameTechs* Get(const components::Game&);
    static GameTechs* Edit(components::Game&);
    void Initialize(Random* gameplay);
    void Initialize() override;
    void Uninitialize() override;
    void InitializeNewGame() override;
    void InitializePostLoad() override;
    void ValidateTechs();
    [[nodiscard]] const Technology* FindTechnology(std::uint32_t key) const;
    [[nodiscard]] auto begin() const -> std::vector<TechId>::const_iterator;
    [[nodiscard]] auto end() const -> std::vector<TechId>::const_iterator;
    [[nodiscard]] std::int32_t TechCostPercentChangeAfterGameEra() const;
    [[nodiscard]] std::int32_t TechCostPercentChangeBeforeGameEra() const;
    void ClearTechs();
    void Reset();
    void InitializeNewGame(Random& gameplay, bool game_present = true);
    void BuildTechs(Random& gameplay, bool game_present = true);
    [[nodiscard]] std::int32_t GetNumTechs() const;
    [[nodiscard]] TechNode* EditTechNode(TechId id);
    [[nodiscard]] const TechNode* GetTechNode(TechId id) const;
    [[nodiscard]] std::span<const TechId> GetTechPrerequisites(TechId id) const;
    [[nodiscard]] bool HasTech(TechId id) const;
    [[nodiscard]] std::int32_t GetTechCost(TechId id, bool base_cost = false) const;
    [[nodiscard]] bool HasBoost(TechId id) const;
    [[nodiscard]] const Boost* FindBoost(TechId id) const;
    [[nodiscard]] std::int32_t GetBoostValue(const Boost& boost) const;

private:
    Economic economic_;
    Random* gameplay_ = nullptr; // Borrowed from the game for component lifecycle calls.

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>
public:
    // XP2 declaration 0x2247580
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> &&);
    // XP2 declaration 0x2247d10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a5610
    void clear();
    // XP2 declaration 0x2309e40
    void reserve(uint32_t count);
    // XP2 declaration 0x2309e80
    void push_back(GameCore::Definition::Technology * value);
    // XP2 declaration 0x231e840
    c6::research::GameTechs::iterator begin();
    // XP2 declaration 0x20de430
    c6::research::GameTechs::const_iterator begin() const;
    // No separate body
    c6::research::GameTechs::const_iterator cbegin() const;
    // XP2 declaration 0x231e850
    c6::research::GameTechs::iterator end();
    // XP2 declaration 0x20de440
    c6::research::GameTechs::const_iterator end() const;
    // No separate body
    c6::research::GameTechs::const_iterator cend() const;
    // XP2 declaration 0x1fcca30  stock catalog-lookup
    const GameCore::Definition::Technology * At(uint32_t index) const;
    // XP2 declaration 0x210cdd0
    const GameCore::Definition::Technology * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::Technology * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2016740  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2016730  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::Techs
public:
    // XP2 declaration 0x2a2c840
    // XP2 declaration 0x2a2c890
    virtual ~GameTechs();  // virtual slot 0
    // No separate body
    GameTechs(const GameCore::Game::Techs &);
    // No separate body
    GameCore::Game::Techs & operator=(const GameCore::Game::Techs &);
    // XP2 declaration 0x276a2e0
    const GameCore::Game::TechList & GetActiveTechs() const;
#endif // XP2 scaffold
};

namespace detail {
bool MatchesPrereq(TechId existing, TechId id);
bool MatchesTech(const TechNode&, TechId);
bool MatchesEditableTech(const TechNode&, TechId);
bool InvalidTechNode(const GameTechs&, const TechNode&);
bool InvalidIterationTech(const GameTechs&, TechId);
bool InvalidPrereq(const GameTechs&, TechId);
bool UnitTechMatches(const Technology&, std::uint32_t hash);
bool BuildingTechMatches(const Technology&, std::uint32_t hash);
bool ImprovementTechMatches(const Technology&, std::uint32_t hash);
bool DistrictTechMatches(const Technology&, std::uint32_t hash);

void RemoveByValue(std::vector<TechId>& queue, TechId id);
void Remove(std::vector<TechId>& queue, std::span<const TechId> other);

struct WeightedElement {
    TechId id;
    std::int32_t weight;
    bool operator==(const WeightedElement&) const = default;
};
using Pool = std::vector<WeightedElement>;
Pool::iterator Erase(Pool& pool, std::size_t index);
TechId RemoveAtRandom(Pool& pool, Random& gameplay);
}  // namespace detail

enum class InsertMode { Replace, Front, Back };
enum class PlayerKind { Major, Barbarian, Other };

using Utilities::ComputeTurnsLeft;

struct ScienceInputs {
    bool in_anarchy = false;
    std::span<const std::int32_t> cities_q8{};
    std::int32_t beliefs_q8 = 0;
    std::int32_t tokens_q8 = 0;
    std::int32_t tributaries_q8 = 0;
    std::int32_t delegations = 0; // Whole yield across delegations.
    std::int32_t embassies = 0;   // Whole yield across embassies.
    std::int32_t tributaries_percent_q8 = 0;
    std::int32_t great_people_percent_q8 = 0;
    std::int32_t alliances_percent_q8 = 0;
    // Live cities in owner order take precedence over the resolved Q8 array.
    std::span<const CityYields* const> cities{};
};

enum class Report : std::uint32_t {
    science_changed = 0xdca96e74,
    queue_changed = 0x4378a305,
    progress_changed = 0x48062f97,
    completed = 0xf621c5ac,
    completed_notification = 0x715a6581,
    choose_tech = 0x592df4c8
};

// Bound to this player. Subscribers run immediately and may change the queue.
using Observer = std::function<void(Report, TechId)>;

struct PlayerTechs;
struct ResearchEffects;
struct BoostManager;

// The player manager supplies alive majors in its own iteration order.
struct Major {
    PlayerTechs& techs;
    const ResearchEffects& effects;
};

enum class ResearchStep {
    player_acquired, ai_gain_tech, unit_costs, unit_tech_updates,
    district_costs, early_research_agreement, game_acquired, game_boosted
};

enum class BoostReport : std::uint32_t { triggered = 0xbf48fda8, notification = 0x223fbe46 };

struct ResearchEffects {
    Observer report{};
    std::int32_t player = -1;
    std::int32_t team = -1;
    std::span<const Major> alive_majors{};
    std::function<void(ResearchStep, TechId)> dispatch{};
    // Arguments after the type are technology, pre-trigger whole progress and source.
    std::function<void(BoostReport, TechId, std::int32_t, std::int32_t)> boost{};
    bool game_present = true;
    BoostManager* boost_manager = nullptr;
    resource_reveal::Resources* resources = nullptr;
    // When attached, the player's event listener delivers the resource callback.
    initialization::GameSignals* game_signals = nullptr;
};

struct PlayerTechs {
    explicit PlayerTechs(const GameTechs& game);
    explicit PlayerTechs(initialization::Player* parent);
    void Initialize(const GameTechs& game, initialization::Player& player);
    void Uninitialize();
    [[nodiscard]] const initialization::Player& GetPlayer() const;
    [[nodiscard]] initialization::Player& EditPlayer();
    [[nodiscard]] std::int32_t NumTechs(const GameTechs& game) const;
    std::uint64_t archive_id = UINT32_MAX;
    void Reset(const GameTechs& game);

    std::vector<TechId> queue;
    std::int32_t overflow_q8 = 0;
    std::int32_t science_rate_change_q8 = 0;
    std::int32_t modified_boost = 0;
    std::vector<bool> acquired;
    std::vector<bool> boost_triggered;
    std::vector<std::int32_t> progress_q8;
    std::int32_t free_boosts_on_new_era = 0;
    std::int32_t repeated = 0;
    std::int32_t free_boost_wonder_era = 0;

    bool operator==(const PlayerTechs&) const = default;

    [[nodiscard]] std::int32_t GetScienceRateChange() const noexcept;
    void SetScienceRateChange(std::int32_t value_q8, const Observer& = {});
    void ChangeScienceRateChange(std::int32_t delta_q8, const Observer& = {});
    [[nodiscard]] GameAttribute CalculateScienceYield(const ScienceInputs&) const;
    [[nodiscard]] std::int32_t GetScienceYield(const ScienceInputs&) const;
    void NotifyIfTechChange(const Observer&) const;

    [[nodiscard]] bool HasTech(const GameTechs& game, TechId id) const;
    [[nodiscard]] bool HasTechForUnit(const GameTechs&, std::int32_t unit) const;
    [[nodiscard]] bool HasTechForBuilding(const GameTechs&, std::int32_t building) const;
    [[nodiscard]] bool HasTechForImprovement(const GameTechs&, std::int32_t improvement) const;
    [[nodiscard]] bool HasTechForDistrict(const GameTechs&, std::int32_t district) const;
    [[nodiscard]] bool CanTriggerBoost(const GameTechs&, TechId, const civics::GameCulture&,
        const civics::PlayerCulture&, std::int32_t unique_districts_available) const;
    [[nodiscard]] bool HasBoostBeenTriggered(const GameTechs& game, TechId id) const;
    [[nodiscard]] std::int32_t GetResearchProgress(const GameTechs& game, TechId id) const;
    [[nodiscard]] std::int32_t GetResearchCost(const GameTechs& game, TechId id) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameTechs& game, TechId id, std::int32_t yield_q8) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameTechs& game, TechId id, const ScienceInputs& input) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameTechs& game, const ScienceInputs& input) const;
    [[nodiscard]] std::int32_t GetNumTechsResearched(bool include_repeats) const;
    [[nodiscard]] std::int32_t GetPercentCompleteAllTechs(const GameTechs& game) const;
    [[nodiscard]] bool IsRemainingTech(const GameTechs& game, TechId id) const;
    [[nodiscard]] bool MoreToResearch(const GameTechs& game) const;
    [[nodiscard]] bool IsTechRevealed(const GameTechs& game, TechId id) const;
    [[nodiscard]] bool CanResearch(const GameTechs& game, TechId id) const;
    [[nodiscard]] const std::vector<TechId>& GetResearchQueue() const noexcept;
    [[nodiscard]] TechId GetResearchingTech() const;
    [[nodiscard]] bool IsResearchingTech(TechId id) const;

    // Low-level queue setters. Policy and command validation are separate.
    void SetResearchingTech(const GameTechs& game, TechId id, InsertMode mode, const Observer& = {});
    void SetResearchingTech(std::vector<TechId> incoming, InsertMode mode, const Observer& = {});

    // Progress methods return true on completion.
    void SetTech(const GameTechs& game, TechId id, bool value, const ResearchEffects& = {});
    bool SetResearchProgress(const GameTechs& game, TechId id, std::int32_t value_q8,
                             const ResearchEffects& = {});
    bool ChangeResearchProgress(const GameTechs& game, TechId id, std::int32_t delta_q8,
                                const ResearchEffects& = {});
    bool ChangeCurrentResearchProgress(const GameTechs& game, std::int32_t delta_q8,
                                       const ResearchEffects& = {});
    void DoResearch(const GameTechs& game, const ScienceInputs&, const ResearchEffects& = {});
    // For callers with a final science amount including all modifiers.
    void DoResearch(const GameTechs& game, std::int32_t yield_q8, const ResearchEffects& = {});
    [[nodiscard]] std::int32_t GetModifiedBoost() const;
    void ChangeModifiedBoost(std::int32_t change);
    void TriggerBoost(const GameTechs& game, TechId id, std::int32_t source = 0,
                      const ResearchEffects& = {});
    void ReverseBoost(const GameTechs& game, TechId id);
    void GrantAllBoostsByEra(const GameTechs& game, std::int32_t first, std::int32_t last,
        const ResearchEffects& = {});
    void GrantRandomBoostsByEra(const GameTechs& game, std::int32_t count,
        std::int32_t first, std::int32_t last, Random& gameplay, const ResearchEffects& = {});
    void GrantRandomBoostGoodyHut(const GameTechs& game, std::int32_t count, Random& gameplay,
        std::int32_t source = 1, const ResearchEffects& = {});
    void GrantRandomTechs(const GameTechs& game, std::int32_t count, Random& gameplay,
        const ResearchEffects& = {});
    void ChangeFreeTechBoostWonderEra(std::int32_t delta);
    void SetNumFreeTechBoostOnNewEra(const GameTechs& game, std::int32_t change,
        bool immediate, std::int32_t player_era, Random& gameplay, const ResearchEffects& = {});
    void OnPlayerTechResearched(const GameTechs& game, TechId id, PlayerKind source,
        PlayerKind recipient, std::span<const PlayerTechs> alive_majors,
        const initialization::Initializer* live = nullptr);

private:
    initialization::Player* parent_ = nullptr;
    [[nodiscard]] detail::Pool BoostCandidates(
        const GameTechs& game, std::int32_t first, std::int32_t last) const;
    void CheckStorage(const GameTechs& game) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Techs
public:
    // XP2 declaration 0x2b8a800
    ~PlayerTechs();
    // XP2 declaration 0x2b8b9b0
    int EstimateTurnsTo(GameCore::TechTypes eTech) const;
    // No separate body
    bool GetNumFreeTechBoostOnNewEra();
    // XP2 declaration 0x2b8e8e0  stock game-access
    int GetFreeTechBoostWonderEra() const;
private:
    // No separate body
    int CalculateTechTreeDepth();
    // No separate body
    static int GetTreeDepth(GameCore::TechTypes, const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > &);
#endif // XP2 scaffold
};

}  // namespace c6::research

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::Queue<GameCore::TechTypes, 4>
namespace GameCore::Utilities {
class Queue<GameCore::TechTypes, 4> {
private:
    /* template argument T = GameCore::TechTypes */
    /* template argument InlineNodeCount = 4 */
public:
    // XP2 declaration 0x21e5f80
    ~Queue();
    // XP2 declaration 0x2b8f880
    GameCore::Utilities::Queue<GameCore::TechTypes, 4> & operator=(GameCore::Utilities::Queue<GameCore::TechTypes, 4> &&);
    // XP2 declaration 0x21e5dc0
    Queue();
    // XP2 declaration 0x2b596c0
    Queue(const GameCore::TechTypes * pkArray, uint uiSize);
private:
    using NodeArray = Types::InlineVector<GameCore::TechTypes, 4, Platform::c_eMPoolGameCore, 0>;
    using NodeArrayIterator = Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4, 51, 0> >::const_iterator;
public:
    // XP2 declaration 0x2b8e300
    const GameCore::TechTypes * GetAt(uint uiIndex) const;
    // XP2 declaration 0x2b925d0
    GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator Find(const GameCore::TechTypes & cmp) const;
    // XP2 declaration 0x2b8e330
    bool Contains(const GameCore::TechTypes & cmp) const;
    // XP2 declaration 0x2189580
    const GameCore::TechTypes * Front() const;
    // XP2 declaration 0x21e5e10
    GameCore::TechTypes * Front();
    // No separate body
    const GameCore::TechTypes * Back() const;
    // XP2 declaration 0x27eccf0
    uint GetSize() const;
    // XP2 declaration 0x21e5e00
    bool IsEmpty() const;
    // XP2 declaration 0x2b8f6f0
    GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator Begin() const;
    // XP2 declaration 0x2b8f700
    GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator End() const;
    // XP2 declaration 0x2b8e2d0
    void Clear();
    // XP2 declaration 0x21e5e70
    void PopFront();
    // No separate body
    void PopBack();
    // No separate body
    void Remove(const GameCore::TechTypes *);
    // XP2 declaration 0x21e5df0
    void PushBack(const GameCore::TechTypes & kNode);
    // XP2 declaration 0x2b8e4c0
    void PushBack(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> & kArray);
    // XP2 declaration 0x2b8e3b0
    void PushFront(const GameCore::TechTypes & kNode);
    // XP2 declaration 0x2b8e5b0
    void PushFront(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> & kArray);
    // No separate body
    void InsertAt(uint, const GameCore::TechTypes &);
    // No separate body
    void RemoveAt(uint);
    // No separate body
    bool Swap(uint, uint);
    // No separate body
    bool Move(uint, uint);
    // No separate body
    bool operator==(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> &) const;
    // XP2 declaration 0x2b8e440
    bool operator!=(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> & rhs) const;
    // XP2 declaration 0x2b8f7a0
    AutoVariableString toString() const;
protected:
    GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArray m_kNodes;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::TechTypes, 1> {
private:
    /* template argument T = GameCore::TechTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2a2e650
    WeightedVector();
    // XP2 declaration 0x2a2e7f0
    ~WeightedVector();
    // XP2 declaration 0x2a2e7d0
    const GameCore::TechTypes & GetElement(unsigned int iIndex) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // XP2 declaration 0x2a2e7e0
    void SetWeight(unsigned int iIndex, int iWeight);
    // XP2 declaration 0x2a316f0  stock weighted
    int GetTotalWeight();
    // XP2 declaration 0x2a2e680
    unsigned int push_back(const GameCore::TechTypes & element, int iWeight);
    // XP2 declaration 0x2c99df0
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2a2e660
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::TechTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::TechTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::TechTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::TechTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2a31350
    WeightedElement();
    // XP2 declaration 0x2a314d0
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::TechTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold
