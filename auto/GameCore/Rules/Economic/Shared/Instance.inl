#pragma once
#include "GameCore/Rules/Economic/Shared/Instance.hpp"
#include "FixedPointT.inl"
#include "GameAttribute.hpp"
#include "GameCore/City/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
namespace GameCore::Rules::Economic::Shared {
inline uint Instance::GetUnitCostGroup(UnitTypes type) {
    const auto* row = Definitions::GetUnitDefinitions().At(static_cast<uint>(type));
    const auto* property = row->FindProperty(0x49a686f6); // COST_PROGRESSION_GROUP
    if (!property) return 0;
    const std::string name(static_cast<const char*>(*property));
    return Utilities::MakeHash(name.c_str());
}
}
namespace GameCore::Rules::Economic::Shared {
inline uint Instance::GetBuildingCostGroup(BuildingTypes type) {
    const auto* row = Definitions::GetBuildingDefinitions().At(static_cast<uint>(type));
    const auto* property = row->FindProperty(0x49a686f6); // COST_PROGRESSION_GROUP
    if (!property) return 0;
    const std::string name(static_cast<const char*>(*property));
    return Utilities::MakeHash(name.c_str());
}
}
namespace GameCore::Rules::Economic::Shared {
inline uint Instance::GetDistrictCostGroup(DistrictTypes type) {
    const auto* row = Definitions::GetDistrictDefinitions().At(static_cast<uint>(type));
    const auto* property = row->FindProperty(0x49a686f6); // COST_PROGRESSION_GROUP
    if (!property) return 0;
    const std::string name(static_cast<const char*>(*property));
    return Utilities::MakeHash(name.c_str());
}
}
namespace GameCore::Rules::Economic::Shared {
inline uint Instance::GetProjectCostGroup(ProjectTypes type) {
    const auto* row = Definitions::GetProjectDefinitions().At(static_cast<uint>(type));
    const auto* property = row->FindProperty(0x49a686f6); // COST_PROGRESSION_GROUP
    if (!property) return 0;
    const std::string name(static_cast<const char*>(*property));
    return Utilities::MakeHash(name.c_str());
}
}
