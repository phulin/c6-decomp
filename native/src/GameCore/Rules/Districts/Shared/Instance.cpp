#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Rules/Districts/Shared/Instance.hpp"
#include "GameCore/District/Instance.hpp"

namespace GameCore::Rules::Districts::Shared {

// Linux XP2 RVA 0x26ad550
Instance::Instance() = default;

// Linux XP2 RVA 0x26ad670
bool Instance::DistrictsMatch(const District::Instance* a, const District::Instance* b, bool exact) {
    if (a == b) return true;
    const auto first = a ? a->GetType() : DistrictTypes::NO_DISTRICT;
    const auto second = b ? b->GetType() : DistrictTypes::NO_DISTRICT;
    return DistrictsMatch(first, second, exact);
}

// Linux XP2 RVA 0x26ad6e0
bool Instance::DistrictsMatch(DistrictTypes a, DistrictTypes b, bool exact) {
    if (a == b) return true;
    if (exact) return false;
    const auto first = GetGenericEquivalent(a);
    return first == GetGenericEquivalent(b);
}

// Linux XP2 RVA 0x26ad710
bool Instance::DistrictsMatch(const District::Instance* a, DistrictTypes b, bool exact) {
    return DistrictsMatch(a ? a->GetType() : DistrictTypes::NO_DISTRICT, b, exact);
}

// Linux XP2 RVA 0x26ad7b0
DistrictTypes Instance::GetGenericEquivalent(const District::Instance* district) {
    return district ? GetGenericEquivalent(district->GetType()) : DistrictTypes::NO_DISTRICT;
}

// Linux XP2 RVA 0x26ad560
bool Instance::AreSameOrReplacement(DistrictTypes first, DistrictTypes second) {
    if (first == second) return true;
    const auto replaces = [](DistrictTypes base, DistrictTypes other) {
        const auto* row = Definitions::GetDistrictDefinitions().At(static_cast<uint>(base));
        if (!row) return false;
        for (const auto* link : row->GetReplacedByCollection()) {
            if (!link) continue;
            const auto* replacement = link->GetReplacementDistrictReference();
            if (replacement && replacement->GetCollectionIndex() == static_cast<uint>(other))
                return true;
        }
        return false;
    };
    return replaces(first, second) || replaces(second, first);
}

// Linux XP2 RVA 0x26ad750
DistrictTypes Instance::GetGenericEquivalent(DistrictTypes type) {
    const auto* row = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(type));
    for (const auto* link : row->GetReplacesCollection())
        return static_cast<DistrictTypes>(link->GetBaseDistrictReference()->GetCollectionIndex());
    return type;
}

} // namespace GameCore::Rules::Districts::Shared
