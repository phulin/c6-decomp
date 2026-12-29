#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyDisruptRocketry.h"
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
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP1/SpyDisruptRocketry.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbaa50
void SpyDisruptRocketry::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbab50
bool SpyDisruptRocketry::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool, GameCore::Unit::Operations::ResultsType * pkResults) const {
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
    if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() ==
        GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return false;

    const auto * pkCity = GameCore::City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
    const auto & kOperations = GameCore::Definitions::GetUnitOperationDefinitions();
    const auto pDistrict = kOperations.Find(GetHash())->GetTargetDistrictReference();
    if (pDistrict) {
        auto eDistrict = static_cast<GameCore::DistrictTypes>(pDistrict->GetCollectionIndex());
        if (!pkCity->GetDistricts().HasDistrict(eDistrict, true, true) ||
            GameCore::Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity, eDistrict)) {
            return false;
        } else if (pkCity->GetDistricts().AreAllPillaged(eDistrict)) {
            return false;
        } else {
            if (pkResults) {
                using DestinationFixedArray = ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
                DestinationFixedArray kDestinations;
                const auto * pkDistrict = pkCity->GetDistricts().GetDistrict(eDistrict, true);
                if (GameCore::Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        pkUnit->GetOwner(), GetOperationType(), pkDistrict->GetLocation()))
                    return false;
                kDestinations.push_back(pkDistrict->GetPlot()->GetIndex());
                pkResults->SetVariant(0x7341ab55u, kDestinations.begin(), kDestinations.size());
            }
            return true;
        }
    }
    return false;
}

} // namespace GameCore::Unit::Operations::XP1
