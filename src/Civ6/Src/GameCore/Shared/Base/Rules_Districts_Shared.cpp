#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Districts_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"

namespace GameCore::Rules::Districts::Shared {

// Linux XP2 RVA 0x26ad6e0
bool Instance::DistrictsMatch(DistrictTypes a, DistrictTypes b, bool exact) {
    if (a == b) return true;
    if (!exact && GetGenericEquivalent(a) == GetGenericEquivalent(b)) return true;
    return false;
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
    if (districtType != DistrictTypes::NO_DISTRICT && playerType != PlayerTypes::NO_PLAYER) {
        const auto & kPlayer = Context::Globals::GetPlayer(playerType);
        const auto * pDistrictInfo = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(districtType));
        if (pDistrictInfo) {
            if (pDistrictInfo->IsNoAdjacentCity()) {
                return true;
            }
            if (kPlayer.GetDistricts().GetDistrictCannotBeBuiltAdjacentToCity(districtType)) {
                return true;
            }
        }
        return false;
    }
    return false;
}

Instance::Instance() = default;

} // namespace GameCore::Rules::Districts::Shared

namespace GameCore::Rules::Districts::Shared {

DistrictTypes Instance::GetGenericEquivalent(const District::Instance* district) {
    return district ? GetGenericEquivalent(district->GetType()) : DistrictTypes::NO_DISTRICT;
}

DistrictTypes Instance::GetGenericEquivalent(DistrictTypes type) {
    const auto* row = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(type));
    if (row) {
        const auto& replaces = row->GetReplacesCollection();
        const auto it = replaces.begin();
        if (it != replaces.end()) return static_cast<DistrictTypes>((*it)->GetBaseDistrictReference()->GetCollectionIndex());
    }
    return type;
}

bool Instance::DistrictsMatch(const District::Instance* a, const District::Instance* b, bool exact) {
    if (a == b) return true;
    const auto first = a ? a->GetType() : DistrictTypes::NO_DISTRICT;
    const auto second = b ? b->GetType() : DistrictTypes::NO_DISTRICT;
    return DistrictsMatch(first, second, exact);
}

} // namespace GameCore::Rules::Districts::Shared
