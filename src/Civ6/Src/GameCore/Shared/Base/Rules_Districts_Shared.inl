#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Rules_Districts_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
namespace GameCore::Rules::Districts::Shared {
inline DistrictTypes Instance::GetGenericEquivalent(const District::Instance* district) {
    return district ? GetGenericEquivalent(district->GetType()) : DistrictTypes::NO_DISTRICT;
}
}
namespace GameCore::Rules::Districts::Shared {
inline DistrictTypes Instance::GetGenericEquivalent(DistrictTypes type) {
    const auto* row = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(type));
    for (const auto* link : row->GetReplacesCollection())
        return static_cast<DistrictTypes>(link->GetBaseDistrictReference()->GetCollectionIndex());
    return type;
}
}
namespace GameCore::Rules::Districts::Shared {
inline bool Instance::DistrictsMatch(const District::Instance* a, const District::Instance* b, bool exact) {
    if (a == b) return true;
    const auto first = a ? a->GetType() : DistrictTypes::NO_DISTRICT;
    const auto second = b ? b->GetType() : DistrictTypes::NO_DISTRICT;
    return DistrictsMatch(first, second, exact);
}
}
