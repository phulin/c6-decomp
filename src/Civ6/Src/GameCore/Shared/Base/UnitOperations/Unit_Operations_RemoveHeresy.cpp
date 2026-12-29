#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveHeresy.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9750
void RemoveHeresy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da9cb0
Request RemoveHeresy::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2da9850
bool RemoveHeresy::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (pkUnit->GetReligion().GetSpreadCharges() <= 0) return false;

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitDefinition && pkUnit->GetDefinition() &&
        !GameCore::Context::Globals::GetTags()->HasTag(
            pkUnit->GetDefinition()->GetTypeHash(), "CLASS_INQUISITOR")) return false;

    bool bCanStart = pkUnit->CanMove();
    if (!bCanStart || bIsExclusionTest) return bCanStart;

    if (!SpreadReligion::GetEligibleTargetCity(pkUnit, pkPlot)) {
        if (pkResults) {
            const auto & kDistrictDefinitions = GameCore::Definitions::GetDistrictDefinitions();
            const auto * pkDistrict = kDistrictDefinitions.Find(
                GameCore::Utilities::MakeHash("DISTRICT_CITY_CENTER"));
            if (pkDistrict) {
                Localization::String text = Localization::Lookup(
                    "LOC_TOOLTIP_BUILDING_REQUIRES_ADJACENT_DISTRICT");
                text << pkDistrict->GetName();
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        }
        return false;
    }
    if (pkResults) {
        int iNumFollowers = 0;
        GameCore::ReligionTypes eMajorityResult = static_cast<GameCore::ReligionTypes>(-1);
        const auto eReligion = pkUnit->GetReligion().GetReligionType();
        const auto xPressure = ComputePressure(pkUnit, pkUnit->GetOwner() != SpreadReligion::GetEligibleTargetCity(pkUnit, pkPlot)->GetOwner());
        SpreadReligion::GetEligibleTargetCity(pkUnit, pkPlot)->EditReligion().SimulateSpreadReligion(
            eReligion, pkUnit->GetReligion().GetEvictPercent(), xPressure,
            eMajorityResult, iNumFollowers);
        Localization::String majorityText;
        if (eMajorityResult == static_cast<GameCore::ReligionTypes>(-1)) {
            majorityText = Localization::Lookup(
                "LOC_OPERATION_SIMULATE_SPREAD_RELIGION_NO_MAJORITY");
        } else if (const auto * pkMajorityReligion =
                       GameCore::Game::Religion::Get().GetReligion(eMajorityResult)) {
            {
                const auto majorityLabel = Localization::Lookup(
                    "LOC_OPERATION_SIMULATE_SPREAD_RELIGION_MAJORITY");
                majorityText = majorityLabel;
            }
            majorityText << pkMajorityReligion->GetName().c_str();
        }
        Localization::String text = Localization::Lookup(
            "LOC_OPERATION_SIMULATE_SPREAD_RELIGION");
        text << iNumFollowers;
        const auto * const pkReligion = GameCore::Game::Religion::Get().GetReligion(eReligion);
        if (pkReligion) {
            text << pkReligion->GetName().c_str();
        } else {
            text << Localization::Lookup("LOC_RELIGION_CUSTOM");
        }
        text << majorityText;
        GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
    }
    return true;
}

// Linux XP2 RVA 0x2da9780
RemoveHeresy * RemoveHeresy::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_RemoveHeresy.cpp"),
        34, 51, 0) RemoveHeresy();
}

// Linux XP2 RVA 0x2da97f0
UnitOperationTypes RemoveHeresy::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da9820
RemoveHeresy::RemoveHeresy() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
