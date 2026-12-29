#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyGreatWorkHeist.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Operations/XP1/SpyGreatWorkHeist.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbe190
void SpyGreatWorkHeist::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbe290
bool SpyGreatWorkHeist::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit) return false;

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitDefinition && !pkUnitDefinition->IsSpy()) return false;
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!pkPlot->GetLocation().IsValid()) return false;
    if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
    if (!pkPlot->IsCity()) return false;
    if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
            pkUnit->GetOwner())) return false;
    if (pkUnit->GetEspionage().GetOperation() != GameCore::UnitOperationTypes::NO_OPERATION) return false;

    using DestinationFixedArray = ::Types::Vector<unsigned int,
        ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
    DestinationFixedArray kDestinations;

    const auto & kOperations = GameCore::Definitions::GetUnitOperationDefinitions();
    const auto pDistrict = kOperations.Find(GetHash())->GetTargetDistrictReference();
    const auto * pkCity = GameCore::City::CManager::GetCity(
        pkPlot->GetCityAttributes().GetOwningCity());
    const auto * pkDistrict = pkCity->GetDistricts().GetDistrict(
        static_cast<GameCore::DistrictTypes>(pDistrict->GetCollectionIndex()), true);
    if (!pkDistrict) return false;
    if (GameCore::Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity,
            static_cast<GameCore::DistrictTypes>(pDistrict->GetCollectionIndex())))
        return false;
    if (GameCore::Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
            pkUnit->GetOwner(), GetOperationType(), pkDistrict->GetLocation()))
        return false;
    if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() ==
        GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return false;
    if (bIsExclusionTest) return true;

    if (pkResults) {
        kDestinations.push_back(pkDistrict->GetPlot()->GetIndex());
        pkResults->SetVariant(0x7341ab55u, kDestinations.begin(), kDestinations.size());
    }

    if (HasGreatWorkToSteal(pkUnit, pkCity) == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
        if (pkResults) {
            auto szString = Localization::Lookup("LOC_ESPIONAGE_NO_GREAT_WORK_TO_STEAL");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
        }
        return false;
    }
    return true;
}
} // namespace GameCore::Unit::Operations::XP1
