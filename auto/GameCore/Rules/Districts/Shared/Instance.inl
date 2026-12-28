#pragma once
#include "GameCore/Rules/Districts/Shared/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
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
