#pragma once

#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "TrackedAttributes.hpp"
#include "GameCore/Utilities/Estimates.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/Random.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace Simulation { struct CityYields; }
namespace GameCore::Game { struct Culture; }

namespace GameCore::Player {

struct Culture;

struct Instance;

} // namespace GameCore::Player

namespace Simulation::ResourceReveal { struct Resources; }
namespace GameCore::Game { struct Signals; }
namespace Simulation::Initialization { struct Initializer; }

namespace Simulation::Research {

using TechId = std::int32_t;
inline constexpr TechId no_tech = -1;

}

namespace GameCore::Definition {

struct Technology {
    std::int32_t cost;
    std::int32_t era = -1;
    bool repeatable = false;
    bool hidden_until_prereq_complete = false;
    // Definition references and matching random costs in collection order.
    GameCore::Definition::TechnologyPrereqReferenceCollection prerequisites{};
    bool random_prereqs = false;
    std::vector<std::int32_t> random_costs{};
    bool present = true;
    // Optional ordered Boosts row indices. A negative index is a null reference.
    // Without a collection, derive the references from matching rows.
    std::optional<std::vector<std::int32_t>> boost_refs{};
    std::uint32_t hash = 0;
    std::string type_name{};
    std::int32_t database_row_id = -1;
    std::uint32_t collection_index = 0;
    bool barbarian_free = false, critical = false, embark_all = false;
    std::optional<std::string> embark_unit_type{};
    std::string era_type{}, name{};
    std::optional<std::string> advisor_type{}, description{};
    std::optional<std::int32_t> ui_tree_row{};
    std::vector<std::int32_t> buildings{}, districts{}, improvement_tourism{}, units{},
        mandatory_obsolete_units{}, obsolete_units{}, policies{}, improvements{}, projects{};

    static Technology Create();
    void SetIsBarbarianFree(bool value);
    void SetIsCritical(bool value);
    void SetIsEmbarkAll(bool value);
    void SetEmbarkUnitType(const char* value);
    void SetAdvisorType(const char* value);
    void SetDescription(const char* value);
    void SetName(const char* value);
    void SetUITreeRow(const std::optional<std::int32_t>& value);

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t value);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t value);
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] bool IsBarbarianFree() const;
    [[nodiscard]] std::int32_t GetCost() const;
    void SetCost(std::int32_t value);
    [[nodiscard]] bool IsCritical() const;
    [[nodiscard]] bool IsEmbarkAll() const;
    [[nodiscard]] const char* GetEmbarkUnitType() const;
    [[nodiscard]] const char* GetEraType() const;
    void SetEraType(const char* value);
    [[nodiscard]] bool IsRepeatable() const;
    void SetIsRepeatable(bool value);
    [[nodiscard]] const std::optional<std::vector<std::int32_t>>& GetBoostCollectionReference() const;
    [[nodiscard]] std::int32_t GetEraReference() const;
    void SetEraReference(std::int32_t value);
    [[nodiscard]] const GameCore::Definition::TechnologyPrereqReferenceCollection& GetPrereqTechCollection() const;
    void SetTechnologyType(const char* name);
    [[nodiscard]] const char* GetTechnologyType() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::uint32_t GetTechnologyTypeHash() const;

public:
    // XP2 declaration 0x21d6230
    const GameCore::Definition::Unit * GetEmbarkUnitReference() const;
    // XP2 declaration 0x21d6270
    const GameCore::Definition::UnitReferenceCollection & GetUnitCollection() const;
    // XP2 declaration 0x21d6280
    const GameCore::Definition::Improvement_TourismReferenceCollection & GetImprovementTourismCollection() const;
    // XP2 declaration 0x21d62a0
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollectionReference() const;
    // XP2 declaration 0x21d62b0
    const GameCore::Definition::DistrictReferenceCollection & GetDistrictCollectionReference() const;
    // XP2 declaration 0x21d62c0
    const GameCore::Definition::ProjectReferenceCollection & GetProjectCollection() const;
    // XP2 declaration 0x21d62d0
    const GameCore::Definition::ImprovementReferenceCollection & GetImprovementCollection() const;
    // XP2 declaration 0x21d6300
    const GameCore::Definition::PolicyReferenceCollection & GetPolicyCollection() const;
    [[nodiscard]] const char* GetName() const;
    // XP2 declaration 0x2280a80
    // XP2 declaration 0x2280b60
    void Destruct();
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    void SetBoostCollectionReference(GameCore::Definition::BoostReferenceCollection && boostCollectionReference);
    void SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
    void SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
    const GameCore::Definition::Unit* embark_unit_reference{};
    void SetEmbarkUnitReference(const GameCore::Definition::Unit * embarkUnitReference);
    void SetImprovementCollection(GameCore::Definition::ImprovementReferenceCollection && improvementCollection);
    void SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
    void SetMandatoryObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection);
    void SetObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && obsoleteTechCollection);
    void SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection);
    void SetPrereqTechCollection(GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection);
    void SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection);
    void SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection);
};

} // namespace GameCore::Definition

namespace GameCore::Game {

struct TechNode {
    Simulation::Research::TechId type;
    bool active = true;
    std::int32_t cost_q8 = -256;
    std::vector<Simulation::Research::TechId> prerequisites{};
    TechNode();
    TechNode(Simulation::Research::TechId type, bool active = true, std::int32_t cost_q8 = -256);
    TechNode(Simulation::Research::TechId type, bool active, std::int32_t cost_q8, std::vector<Simulation::Research::TechId> prerequisites);
    [[nodiscard]] Simulation::Research::TechId GetType() const;
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] std::int32_t GetCost() const;
    [[nodiscard]] std::span<const Simulation::Research::TechId> GetPrereqs() const;
    void AddPrereq(Simulation::Research::TechId id);

public:
    // XP2 declaration 0x2a2c630
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2a2e620
    void Destruct();
    // XP2 declaration 0x2a2ed40
    static void Construct(GameCore::Game::TechNode &&);
    // XP2 declaration 0x2a2eec0
    GameCore::Game::TechNode & Assign(GameCore::Game::TechNode &&);
    // XP2 declaration 0x2a30b40
    static void Construct(const GameCore::Game::TechNode &);
    // XP2 declaration 0x2a30ca0
    GameCore::Game::TechNode & Assign(const GameCore::Game::TechNode &);
};

} // namespace GameCore::Game

namespace Simulation::Research {

struct Era {
    std::int32_t chronology;
    std::vector<TechId> technologies{};
};

struct TechnologyCollection {
    std::span<const GameCore::Definition::Technology> rows;
    [[nodiscard]] const GameCore::Definition::Technology* At(std::uint32_t index) const;
    [[nodiscard]] std::uint32_t size() const;
    [[nodiscard]] std::uint32_t GetCount() const;
};

struct BoostRequirement {
    TechId tech = no_tech;
    std::int32_t civic = -1;
};

}

namespace GameCore::Definition {

struct Boost {
    Simulation::Research::TechId technology;
    std::int32_t percent;
    // A second, resolved civic reference takes precedence over technology cost.
    std::int32_t civic = -1;
    std::vector<Simulation::Research::BoostRequirement> requirements{};
    Simulation::Research::TechId boosting_tech = Simulation::Research::no_tech;
    std::int32_t boost_kind = -1, num_items = 0;
    // A supplied name preserves the original string comparison on a resolved row.
    std::optional<std::string> technology_name{};
    std::optional<std::string> civic_name{}, requirement_set_id{};
    bool requires_resource = false;
    // Definition references use collection indices with -1 for null.
    // The BoostName row is distinct from its resolved BoostValue (boost_kind).
    std::int32_t boosting_civic = -1, boost_name = -1, building = -1, district = -1;
    std::int32_t government_tier = -1, improvement = -1, resource = -1, unit1 = -1, unit2 = -1;

    [[nodiscard]] std::int32_t GetBoost() const;
    [[nodiscard]] const char* GetCivicType() const;
    [[nodiscard]] std::int32_t GetNumItems() const;
    [[nodiscard]] const char* GetRequirementSetId() const;
    [[nodiscard]] bool IsRequiresResource() const;
    [[nodiscard]] std::int32_t GetBoostingCivicReference() const;
    [[nodiscard]] Simulation::Research::TechId GetBoostingTechReference() const;
    [[nodiscard]] std::int32_t GetBoostReference() const;
    [[nodiscard]] std::int32_t GetBuildingReference() const;
    [[nodiscard]] std::int32_t GetCivicReference() const;
    [[nodiscard]] std::int32_t GetDistrictReference() const;
    [[nodiscard]] std::int32_t GetGovernmentTierReference() const;
    [[nodiscard]] std::int32_t GetImprovementReference() const;
    [[nodiscard]] std::int32_t GetResourceReference() const;
    [[nodiscard]] Simulation::Research::TechId GetTechnologyReference() const;
    [[nodiscard]] std::int32_t GetUnit1Reference() const;
    [[nodiscard]] std::int32_t GetUnit2Reference() const;
    [[nodiscard]] const char* GetTechnologyType() const;

public:
    void SetBoostClass(const char* value);
    void SetBoostingCivicType(const char* value);
    void SetBoostingTechType(const char* value);
    void SetBuildingType(const char* value);
    void SetCivicType(const char* value);
    void SetDistrictType(const char* value);
    void SetGovernmentSlotType(const char* value);
    void SetGovernmentTierType(const char* value);
    void SetImprovementType(const char* value);
    void SetRequirementSetId(const char* value);
    void SetResourceType(const char* value);
    void SetTechnologyType(const char* value);
    void SetTriggerDescription(const char* value);
    void SetTriggerLongDescription(const char* value);
    void SetUnit1Type(const char* value);
    void SetUnit2Type(const char* value);
    // XP2 declaration 0x2223520
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetBoost(std::int32_t value);
    void SetBoostID(std::int32_t value);
    void SetNumItems(std::int32_t value);
    void SetIsRequiresResource(bool value);
    void SetTriggerId(std::int32_t value);
    // XP2 declaration 0x2278cd0
    // XP2 declaration 0x2278da0
    void Destruct();
    std::int32_t GetDatabaseRowId() const;
    void SetBoostingCivicReference(const GameCore::Definition::Civic * boostingCivicReference);
    void SetBoostingTechReference(const GameCore::Definition::Technology * boostingTechReference);
    void SetBoostReference(const GameCore::Definition::BoostName * boostReference);
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    void SetGovernmentTierReference(const GameCore::Definition::GovernmentTier * governmentTierReference);
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    void SetUnit1Reference(const GameCore::Definition::Unit * unit1Reference);
    void SetUnit2Reference(const GameCore::Definition::Unit * unit2Reference);
    std::uint32_t collection_index{};
    void SetCollectionIndex(uint32_t index);
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    const char* GetGovernmentSlotType() const;

    std::int32_t database_row_id{};
    std::string boost_class{};
    std::int32_t boost_id{};
    std::optional<std::string> boosting_civic_type{};
    std::optional<std::string> boosting_tech_type{};
    std::optional<std::string> building_type{};
    std::optional<std::string> district_type{};
    std::optional<std::string> government_slot_type{};
    std::optional<std::string> government_tier_type{};
    std::optional<std::string> improvement_type{};
    std::optional<std::string> resource_type{};
    std::string trigger_description{};
    std::int32_t trigger_id{};
    std::string trigger_long_description{};
    std::optional<std::string> unit1_type{};
    std::optional<std::string> unit2_type{};
};

} // namespace GameCore::Definition

namespace GameCore::Game {

// The initialized graph can differ from the definition table and iteration order.
// Technology and era references are resolved collection indexes.
struct Techs final : Simulation::Components::Component {
    explicit Techs(std::int32_t speed_percent = 100);

    std::uint64_t archive_id;
    std::vector<GameCore::Definition::Technology> definitions;
    // Stable storage for link rows supplied by the SQLite catalog adapter.
    std::vector<std::unique_ptr<GameCore::Definition::TechnologyPrereq>> prerequisite_rows;
    // One nullable PrereqTech name per object, in collection order.
    std::vector<std::optional<std::string>> unit_techs, building_techs, improvement_techs, district_techs;
    std::vector<TechNode> nodes;
    std::vector<Simulation::Research::TechId> iteration;
    std::vector<GameCore::Definition::Boost> boosts;
    const Culture* culture = nullptr; // For mixed boost rows.
    std::vector<Simulation::Research::Era> eras;
    std::int32_t current_era = -1;
    std::int32_t after_era_percent_change = 20;
    std::int32_t before_era_percent_change = -20;

    static void RegisterComponent(Simulation::Components::Game&, const char* name, Simulation::Components::Factory);
    static std::unique_ptr<Techs> CreateComponent(GameCore::Random* gameplay, std::int32_t speed_percent = 100);
    static const Techs* Get(const Simulation::Components::Game&);
    static Techs* Edit(Simulation::Components::Game&);
    void Initialize(GameCore::Random* gameplay);
    void Initialize() override;
    void Uninitialize() override;
    void InitializeNewGame() override;
    void InitializePostLoad() override;
    void ValidateTechs();
    [[nodiscard]] const GameCore::Definition::Technology* FindTechnology(std::uint32_t key) const;
    [[nodiscard]] auto begin() const -> std::vector<Simulation::Research::TechId>::const_iterator;
    [[nodiscard]] auto end() const -> std::vector<Simulation::Research::TechId>::const_iterator;
    [[nodiscard]] std::int32_t TechCostPercentChangeAfterGameEra() const;
    [[nodiscard]] std::int32_t TechCostPercentChangeBeforeGameEra() const;
    void ClearTechs();
    void Reset();
    void InitializeNewGame(GameCore::Random& gameplay, bool game_present = true);
    void BuildTechs(GameCore::Random& gameplay, bool game_present = true);
    [[nodiscard]] std::int32_t GetNumTechs() const;
    [[nodiscard]] TechNode* EditTechNode(Simulation::Research::TechId id);
    [[nodiscard]] const TechNode* GetTechNode(Simulation::Research::TechId id) const;
    [[nodiscard]] std::span<const Simulation::Research::TechId> GetTechPrerequisites(Simulation::Research::TechId id) const;
    [[nodiscard]] bool HasTech(Simulation::Research::TechId id) const;
    [[nodiscard]] std::int32_t GetTechCost(Simulation::Research::TechId id, bool base_cost = false) const;
    [[nodiscard]] bool HasBoost(Simulation::Research::TechId id) const;
    [[nodiscard]] const GameCore::Definition::Boost* FindBoost(Simulation::Research::TechId id) const;
    [[nodiscard]] std::int32_t GetBoostValue(const GameCore::Definition::Boost& boost) const;

private:
    Simulation::Economic economic_;
    GameCore::Random* gameplay_ = nullptr; // Borrowed from the game for component lifecycle calls.

public:
    // XP2 declaration 0x276a2e0
    const GameCore::Game::TechList & GetActiveTechs() const;
    // XP2 declaration 0x2a2c840
    // XP2 declaration 0x2a2c890
    void Destruct();
};

} // namespace GameCore::Game

namespace Simulation::Research {

namespace Detail {
bool MatchesPrereq(TechId existing, TechId id);
bool MatchesTech(const GameCore::Game::TechNode&, TechId);
bool MatchesEditableTech(const GameCore::Game::TechNode&, TechId);
bool InvalidTechNode(const GameCore::Game::Techs&, const GameCore::Game::TechNode&);
bool InvalidIterationTech(const GameCore::Game::Techs&, TechId);
bool InvalidPrereq(const GameCore::Game::Techs&, TechId);
bool UnitTechMatches(const GameCore::Definition::Technology&, std::uint32_t hash);
bool BuildingTechMatches(const GameCore::Definition::Technology&, std::uint32_t hash);
bool ImprovementTechMatches(const GameCore::Definition::Technology&, std::uint32_t hash);
bool DistrictTechMatches(const GameCore::Definition::Technology&, std::uint32_t hash);

void RemoveByValue(std::vector<TechId>& queue, TechId id);
void Remove(std::vector<TechId>& queue, std::span<const TechId> other);

struct WeightedElement {
    TechId id;
    std::int32_t weight;
    bool operator==(const WeightedElement&) const = default;
};
using Pool = std::vector<WeightedElement>;
Pool::iterator Erase(Pool& pool, std::size_t index);
TechId RemoveAtRandom(Pool& pool, GameCore::Random& gameplay);
}  // namespace Detail

enum class InsertMode { Replace, Front, Back };
enum class PlayerKind { Major, Barbarian, Other };

using GameCore::Utilities::ComputeTurnsLeft;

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

}

namespace GameCore::Player { struct Techs; }

namespace Simulation::Research {
struct ResearchEffects;
}

namespace GameCore::Boost { struct Manager; }

namespace Simulation::Research {

// The player manager supplies alive majors in its own iteration order.
struct Major {
    GameCore::Player::Techs& techs;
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
    GameCore::Boost::Manager* boost_manager = nullptr;
    ResourceReveal::Resources* resources = nullptr;
    // When attached, the player's event listener delivers the resource callback.
    GameCore::Game::Signals* game_signals = nullptr;
};

}

namespace GameCore::Player {

struct Techs {
    explicit Techs(const GameCore::Game::Techs& game);
    explicit Techs(Instance* parent);
    void Initialize(const GameCore::Game::Techs& game, Instance& player);
    void Uninitialize();
    [[nodiscard]] const Instance& GetPlayer() const;
    [[nodiscard]] Instance& EditPlayer();
    [[nodiscard]] std::int32_t NumTechs(const GameCore::Game::Techs& game) const;
    std::uint64_t archive_id = UINT32_MAX;
    void Reset(const GameCore::Game::Techs& game);

    std::vector<Simulation::Research::TechId> queue;
    std::int32_t overflow_q8 = 0;
    std::int32_t science_rate_change_q8 = 0;
    std::int32_t modified_boost = 0;
    std::vector<bool> acquired;
    std::vector<bool> boost_triggered;
    std::vector<std::int32_t> progress_q8;
    std::int32_t free_boosts_on_new_era = 0;
    std::int32_t repeated = 0;
    std::int32_t free_boost_wonder_era = 0;

    bool operator==(const Techs&) const = default;

    [[nodiscard]] std::int32_t GetScienceRateChange() const noexcept;
    void SetScienceRateChange(std::int32_t value_q8, const Simulation::Research::Observer& = {});
    void ChangeScienceRateChange(std::int32_t delta_q8, const Simulation::Research::Observer& = {});
    [[nodiscard]] Simulation::GameAttribute CalculateScienceYield(const Simulation::Research::ScienceInputs&) const;
    [[nodiscard]] std::int32_t GetScienceYield(const Simulation::Research::ScienceInputs&) const;
    void NotifyIfTechChange(const Simulation::Research::Observer&) const;

    [[nodiscard]] bool HasTech(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const;
    [[nodiscard]] bool HasTechForUnit(const GameCore::Game::Techs&, std::int32_t unit) const;
    [[nodiscard]] bool HasTechForBuilding(const GameCore::Game::Techs&, std::int32_t building) const;
    [[nodiscard]] bool HasTechForImprovement(const GameCore::Game::Techs&, std::int32_t improvement) const;
    [[nodiscard]] bool HasTechForDistrict(const GameCore::Game::Techs&, std::int32_t district) const;
    [[nodiscard]] bool CanTriggerBoost(const GameCore::Game::Techs&, Simulation::Research::TechId, const GameCore::Game::Culture&,
        const Culture&, std::int32_t unique_districts_available) const;
    [[nodiscard]] bool HasBoostBeenTriggered(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const;
    [[nodiscard]] std::int32_t GetResearchProgress(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const;
    [[nodiscard]] std::int32_t GetResearchCost(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameCore::Game::Techs& game, Simulation::Research::TechId id, std::int32_t yield_q8) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameCore::Game::Techs& game, Simulation::Research::TechId id, const Simulation::Research::ScienceInputs& input) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameCore::Game::Techs& game, const Simulation::Research::ScienceInputs& input) const;
    [[nodiscard]] std::int32_t GetNumTechsResearched(bool include_repeats) const;
    [[nodiscard]] std::int32_t GetPercentCompleteAllTechs(const GameCore::Game::Techs& game) const;
    [[nodiscard]] bool IsRemainingTech(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const;
    [[nodiscard]] bool MoreToResearch(const GameCore::Game::Techs& game) const;
    [[nodiscard]] bool IsTechRevealed(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const;
    [[nodiscard]] bool CanResearch(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const;
    [[nodiscard]] const std::vector<Simulation::Research::TechId>& GetResearchQueue() const noexcept;
    [[nodiscard]] Simulation::Research::TechId GetResearchingTech() const;
    [[nodiscard]] bool IsResearchingTech(Simulation::Research::TechId id) const;

    // Low-level queue setters. Policy and command validation are separate.
    void SetResearchingTech(const GameCore::Game::Techs& game, Simulation::Research::TechId id, Simulation::Research::InsertMode mode, const Simulation::Research::Observer& = {});
    void SetResearchingTech(std::vector<Simulation::Research::TechId> incoming, Simulation::Research::InsertMode mode, const Simulation::Research::Observer& = {});

    // Progress methods return true on completion.
    void SetTech(const GameCore::Game::Techs& game, Simulation::Research::TechId id, bool value, const Simulation::Research::ResearchEffects& = {});
    bool SetResearchProgress(const GameCore::Game::Techs& game, Simulation::Research::TechId id, std::int32_t value_q8,
                             const Simulation::Research::ResearchEffects& = {});
    bool ChangeResearchProgress(const GameCore::Game::Techs& game, Simulation::Research::TechId id, std::int32_t delta_q8,
                                const Simulation::Research::ResearchEffects& = {});
    bool ChangeCurrentResearchProgress(const GameCore::Game::Techs& game, std::int32_t delta_q8,
                                       const Simulation::Research::ResearchEffects& = {});
    void DoResearch(const GameCore::Game::Techs& game, const Simulation::Research::ScienceInputs&, const Simulation::Research::ResearchEffects& = {});
    // For callers with a final science amount including all modifiers.
    void DoResearch(const GameCore::Game::Techs& game, std::int32_t yield_q8, const Simulation::Research::ResearchEffects& = {});
    [[nodiscard]] std::int32_t GetModifiedBoost() const;
    void ChangeModifiedBoost(std::int32_t change);
    void TriggerBoost(const GameCore::Game::Techs& game, Simulation::Research::TechId id, std::int32_t source = 0,
                      const Simulation::Research::ResearchEffects& = {});
    void ReverseBoost(const GameCore::Game::Techs& game, Simulation::Research::TechId id);
    void GrantAllBoostsByEra(const GameCore::Game::Techs& game, std::int32_t first, std::int32_t last,
        const Simulation::Research::ResearchEffects& = {});
    void GrantRandomBoostsByEra(const GameCore::Game::Techs& game, std::int32_t count,
        std::int32_t first, std::int32_t last, GameCore::Random& gameplay, const Simulation::Research::ResearchEffects& = {});
    void GrantRandomBoostGoodyHut(const GameCore::Game::Techs& game, std::int32_t count, GameCore::Random& gameplay,
        std::int32_t source = 1, const Simulation::Research::ResearchEffects& = {});
    void GrantRandomTechs(const GameCore::Game::Techs& game, std::int32_t count, GameCore::Random& gameplay,
        const Simulation::Research::ResearchEffects& = {});
    [[nodiscard]] std::int32_t GetFreeTechBoostWonderEra() const;
    void ChangeFreeTechBoostWonderEra(std::int32_t delta);
    void SetNumFreeTechBoostOnNewEra(const GameCore::Game::Techs& game, std::int32_t change,
        bool immediate, std::int32_t player_era, GameCore::Random& gameplay, const Simulation::Research::ResearchEffects& = {});
    void OnPlayerTechResearched(const GameCore::Game::Techs& game, Simulation::Research::TechId id, Simulation::Research::PlayerKind source,
        Simulation::Research::PlayerKind recipient, std::span<const Techs> alive_majors,
        const Simulation::Initialization::Initializer* live = nullptr);

private:
    Instance* parent_ = nullptr;
    [[nodiscard]] Simulation::Research::Detail::Pool BoostCandidates(
        const GameCore::Game::Techs& game, std::int32_t first, std::int32_t last) const;
    void CheckStorage(const GameCore::Game::Techs& game) const;

public:
    // XP2 declaration 0x2b8a800
    void Destruct();
    // XP2 declaration 0x2b8b9b0
    int EstimateTurnsTo(GameCore::TechTypes eTech) const;
};

} // namespace GameCore::Player
