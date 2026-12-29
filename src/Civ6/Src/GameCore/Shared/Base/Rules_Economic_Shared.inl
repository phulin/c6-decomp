#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Rules_Economic_Shared.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
