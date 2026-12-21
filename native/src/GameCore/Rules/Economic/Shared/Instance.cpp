#include "GameCore/Rules/Economic/Shared/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace GameCore::Rules::Economic::Shared {

// Linux XP2 RVA 0x26ad940
uint Instance::GetUnitCostGroup(UnitTypes type) {
    const auto* row = Definitions::GetUnitDefinitions().At(static_cast<uint>(type));
    const auto* property = row->FindProperty(0x49a686f6); // COST_PROGRESSION_GROUP
    if (!property) return 0;
    const std::string name(static_cast<const char*>(*property));
    return Utilities::MakeHash(name.c_str());
}

// Linux XP2 RVA 0x26ad9e0
uint Instance::GetBuildingCostGroup(BuildingTypes type) {
    const auto* row = Definitions::GetBuildingDefinitions().At(static_cast<uint>(type));
    const auto* property = row->FindProperty(0x49a686f6); // COST_PROGRESSION_GROUP
    if (!property) return 0;
    const std::string name(static_cast<const char*>(*property));
    return Utilities::MakeHash(name.c_str());
}

// Linux XP2 RVA 0x26ada80
uint Instance::GetDistrictCostGroup(DistrictTypes type) {
    const auto* row = Definitions::GetDistrictDefinitions().At(static_cast<uint>(type));
    const auto* property = row->FindProperty(0x49a686f6); // COST_PROGRESSION_GROUP
    if (!property) return 0;
    const std::string name(static_cast<const char*>(*property));
    return Utilities::MakeHash(name.c_str());
}

// Linux XP2 RVA 0x26adb20
uint Instance::GetProjectCostGroup(ProjectTypes type) {
    const auto* row = Definitions::GetProjectDefinitions().At(static_cast<uint>(type));
    const auto* property = row->FindProperty(0x49a686f6); // COST_PROGRESSION_GROUP
    if (!property) return 0;
    const std::string name(static_cast<const char*>(*property));
    return Utilities::MakeHash(name.c_str());
}

} // namespace GameCore::Rules::Economic::Shared
