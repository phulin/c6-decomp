#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Rules/Districts/Shared/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "au/GameCore/Rules/Districts/Shared/Instance.cpp.h"

namespace GameCore::Rules::Districts::Shared {


// Linux XP2 RVA 0x26ad670
bool Instance::DistrictsMatch(const District::Instance* a, const District::Instance* b, bool exact) {
    if (a == b) return true;
    const auto first = a ? a->GetType() : DistrictTypes::NO_DISTRICT;
    const auto second = b ? b->GetType() : DistrictTypes::NO_DISTRICT;
    return DistrictsMatch(first, second, exact);
}

// Linux XP2 RVA 0x26ad6e0
bool Instance::DistrictsMatch(DistrictTypes a, DistrictTypes b, bool exact) {
    bool result = true;
    if (a != b) {
        if (exact || GetGenericEquivalent(a) != GetGenericEquivalent(b))
            result = false;
    }
    return result;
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

    const auto* firstRow = Definitions::GetDistrictDefinitions().At(static_cast<uint>(first));
    if (firstRow) {
        for (const auto* link : firstRow->GetReplacedByCollection()) {
            if (!link) continue;
            const auto* replacement = link->GetReplacementDistrictReference();
            if (replacement && static_cast<uint>(second) == replacement->GetCollectionIndex())
                return true;
        }
    }

    const auto* secondRow = Definitions::GetDistrictDefinitions().At(static_cast<uint>(second));
    if (secondRow) {
        for (const auto* link : secondRow->GetReplacedByCollection()) {
            if (!link) continue;
            const auto* replacement = link->GetReplacementDistrictReference();
            if (replacement && static_cast<uint>(first) == replacement->GetCollectionIndex())
                return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x26ad750
DistrictTypes Instance::GetGenericEquivalent(DistrictTypes type) {
    const auto* row = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(type));
    for (const auto* link : row->GetReplacesCollection())
        return static_cast<DistrictTypes>(link->GetBaseDistrictReference()->GetCollectionIndex());
    return type;
}

// Linux XP2 RVA 0x26ad7d0
bool Instance::CanBeBuiltAdjacentToCity(DistrictTypes districtType, PlayerTypes playerType) {
    bool result = false;
    if (districtType != DistrictTypes::NO_DISTRICT && playerType != PlayerTypes::NO_PLAYER) {
        const auto& player = Context::Globals::GetPlayer(playerType);
        const auto* district = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(districtType));
        if (district) {
            result = true;
            if (district->IsNoAdjacentCity()) goto done;
            if (player.GetDistricts().GetDistrictCannotBeBuiltAdjacentToCity(districtType)) goto done;
            result = false;
        }
    }
done:
    return result;
}

} // namespace GameCore::Rules::Districts::Shared

namespace GameCore::Rules::Districts::Shared {
Instance::Instance() = default;
}
