#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/References.hpp"

#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class IProperties; }

namespace Simulation {

struct ProjectConversion {
    std::int32_t yield, percent;
};

struct ProjectRequirement {
    std::int32_t project, minimum;
};

}

namespace GameCore::Definition {

// Growth and production share the same base project definition.
struct Project {
    std::string type{};
    std::uint32_t hash = 0;
    std::int32_t cost = 0, parameter = 0;
    std::int32_t visual_building = -1, create_building = -1;
    std::span<const Simulation::ProjectConversion> conversions{};
    std::span<const std::int32_t> consumed_buildings{};
    bool outer_repair = false, unlocks_from_effect = false;
    bool xp1_unlocks_from_effect = false, xp2_unlocks_from_effect = false;
    bool hero = false;
    std::optional<std::int32_t> simultaneous_limit{}, player_limit{};
    std::span<const Simulation::ProjectRequirement> prerequisites{};
    std::int32_t technology = -1, civic = -1, required_building = -1;
    std::int32_t prerequisite_district = -1;
    std::span<const std::int32_t> replacements{};
    // A present Project_MODE row with unresolved resource uses -1.
    std::optional<std::int32_t> product_resource{};
    // Base project row, distinct from the XP2 required_building above.
    std::int32_t prerequisite_resource = -1, prerequisite_building = -1;
    bool space_race = false, present = true;

    std::optional<std::int32_t> while_active{};
    std::uint32_t collection_index = 0, cost_progression_model_hash = 0;
    std::string short_name{};
    const GameCore::Definition::Civic* prereq_civic = nullptr;
    const GameCore::Definition::District* prereq_district = nullptr;
    const GameCore::Definition::Resource* prereq_resource = nullptr;
    const GameCore::Definition::Technology* prereq_tech = nullptr;
    const GameCore::Definition::Building* required_building_reference = nullptr;
    using Points = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>;
    using Prereqs = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>;
    using Conversions = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>;
    Points great_person_points{};
    Prereqs prereq_projects{};
    Conversions yield_conversions{};

    [[nodiscard]] std::optional<std::int32_t> GetAmenitiesWhileActive() const noexcept;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const noexcept;
    [[nodiscard]] std::uint32_t GetTypeHash() const noexcept;
    [[nodiscard]] const char* GetTypeName() const noexcept;
    [[nodiscard]] std::int32_t GetCost() const noexcept;
    [[nodiscard]] std::uint32_t GetCostProgressionModelHash() const noexcept;
    [[nodiscard]] std::int32_t GetCostProgressionParam1() const noexcept;
    [[nodiscard]] std::optional<std::int32_t> GetMaxPlayerInstances() const noexcept;
    [[nodiscard]] bool IsOuterDefenseRepair() const noexcept;
    [[nodiscard]] const char* GetProjectType() const noexcept;
    [[nodiscard]] std::uint32_t GetProjectTypeHash() const noexcept;
    [[nodiscard]] const char* GetShortName() const noexcept;
    [[nodiscard]] bool IsSpaceRace() const noexcept;
    [[nodiscard]] bool IsUnlocksFromEffect() const noexcept;
    [[nodiscard]] const Points& GetGreatPersonPointsReference() const noexcept;
    [[nodiscard]] const GameCore::Definition::Civic* GetPrereqCivicReference() const noexcept;
    [[nodiscard]] const GameCore::Definition::District* GetPrereqDistrictReference() const noexcept;
    [[nodiscard]] const Prereqs& GetPrereqProjectCollectionReference() const noexcept;
    [[nodiscard]] const GameCore::Definition::Resource* GetPrereqResourceReference() const noexcept;
    [[nodiscard]] const GameCore::Definition::Technology* GetPrereqTechReference() const noexcept;
    [[nodiscard]] const GameCore::Definition::Building* GetRequiredBuildingReference() const noexcept;
    [[nodiscard]] const Conversions& GetYieldConversionsCollectionReference() const noexcept;

public:
    bool IsWMD() const;
    std::int32_t GetDatabaseRowId() const;
    const GameCore::Definition::ProjectPrereqReferenceCollection & GetAntecedantProjectCollectionReference() const;
    void SetAdvisorType(const char* value);
    void SetCostProgressionModel(const char* value);
    void SetDescription(const char* value);
    void SetName(const char* value);
    void SetPopupText(const char* value);
    void SetPrereqCivic(const char* value);
    void SetPrereqDistrict(const char* value);
    void SetPrereqResource(const char* value);
    void SetPrereqTech(const char* value);
    void SetProjectType(const char* value);
    void SetRequiredBuilding(const char* value);
    void SetShortName(const char* value);
    void SetVisualBuildingType(const char* value);
    // XP2 declaration 0x2241fc0
    static std::unique_ptr<Project> Create();
    void SetDatabaseRowId(std::int32_t value);
    void SetAmenitiesWhileActive(const std::optional<int>& value);
    void SetCost(std::int32_t value);
    void SetCostProgressionParam1(std::int32_t value);
    void SetMaxPlayerInstances(const std::optional<int>& value);
    void SetIsOuterDefenseRepair(bool value);
    void SetIsSpaceRace(bool value);
    void SetIsUnlocksFromEffect(bool value);
    void SetIsWMD(bool value);
    // XP2 declaration 0x227eac0
    // XP2 declaration 0x227eba0
    ~Project();
    GameCore::Definition::ProjectPrereqReferenceCollection antecedant_project_collection_reference{};
    void SetAntecedantProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference);
    void SetGreatPersonPointsReference(GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference);
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    void SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference);
    void SetPrereqProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference);
    void SetPrereqResourceReference(const GameCore::Definition::Resource * prereqResourceReference);
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    void SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference);
    void SetVisualBuildingReference(const GameCore::Definition::Building * visualBuildingReference);
    void SetYieldConversionsCollectionReference(GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference);
    void SetCollectionIndex(std::uint32_t value);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char* GetName() const;
    // XP2 declaration 0x285f7a0
    const GameCore::Definition::Building * GetVisualBuildingReference() const;

    std::int32_t database_row_id{};
    std::optional<std::string> advisor_type{};
    std::string cost_progression_model{};
    std::optional<std::string> description{};
    std::string name{};
    std::optional<std::string> popup_text{};
    std::optional<std::string> prereq_civic_name{};
    std::optional<std::string> prereq_district_name{};
    std::optional<std::string> prereq_resource_name{};
    std::optional<std::string> prereq_tech_name{};
    std::optional<std::string> required_building_name{};
    std::optional<std::string> visual_building_type{};
    bool wmd{};
    const Building* m_VisualBuildingReference{};
};

} // namespace GameCore::Definition

namespace Simulation {

using ProjectDefinition = GameCore::Definition::Project;

// The collection borrows immutable project rows in collection order.
// Direct index queries can use the span without building the hash index.
class ProjectDefinitions {
public:
    using Rows = std::span<const ProjectDefinition>;
    explicit ProjectDefinitions(Rows);
    [[nodiscard]] std::uint32_t size() const;
    [[nodiscard]] std::uint32_t GetCount() const;
    [[nodiscard]] static const ProjectDefinition* At(Rows, std::uint32_t index);
    [[nodiscard]] const ProjectDefinition* Find(std::uint32_t key) const;
    [[nodiscard]] std::int32_t FindIndex(std::uint32_t key) const;
    [[nodiscard]] std::int32_t FindIndex(const char* type) const;
private:
    Rows rows;
    std::vector<std::pair<std::uint32_t, std::uint32_t>> by_hash;

};

} // namespace Simulation
