#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Districts_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "au/GameCore/Rules/Districts/Shared/Instance.cpp.h"

namespace GameCore::Rules::Districts::Shared {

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

} // namespace GameCore::Rules::Districts::Shared
