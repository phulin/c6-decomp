#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpySabotageProduction.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc08d0
void SpySabotageProduction::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc09d0
bool SpySabotageProduction::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (pkUnit) {

        const auto * pkUnitInfo = GameCore::Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (pkUnitInfo && !pkUnitInfo->IsSpy()) return false;
        if (pkUnit->GetLocation().IsValid()) {
            if (pkPlot->GetLocation().IsValid()) {
                if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
                if (pkPlot->IsCity()) {
                    if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
                            pkUnit->GetOwner())) return false;
                    if (pkUnit->GetEspionage().GetOperation() != static_cast<GameCore::UnitOperationTypes>(-1)) return false;
                    if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() ==
                        GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return false;

                    const auto * pkCity = GameCore::City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
                    if (HasBuildingToPillage(pkUnit, pkCity)) {
                        using DestinationFixedArray = ::Types::Vector<uint,
                            ::Types::LinearAlloc::DefaultInline<uint, 128, 51, 0>>;
                        DestinationFixedArray kDestinations;
                        const auto & kOperations = GameCore::Definitions::GetUnitOperationDefinitions();
                        const auto * rOperationDef = kOperations.Find(GetHash());
                        if (rOperationDef) {
                            const GameCore::Definition::DistrictReference pDistrict =
                                rOperationDef->GetTargetDistrictReference();
                            const auto * pkDistrict = pkCity->GetDistricts().GetDistrict(
                                static_cast<GameCore::DistrictTypes>(pDistrict->GetCollectionIndex()), true);
                            if (pkDistrict) {
                                if (GameCore::Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity,
                                        static_cast<GameCore::DistrictTypes>(pDistrict->GetCollectionIndex())))
                                    return false;
                                if (GameCore::Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                                        pkUnit->GetOwner(), GetOperationType(), pkDistrict->GetLocation()))
                                    return false;

                                if (pkResults) {
                                    kDestinations.push_back(pkDistrict->GetPlot()->GetIndex());
                                    pkResults->SetVariant(0x7341ab55u, kDestinations.begin(),
                                        kDestinations.size());
                                }
                                return true;
                            }
                        }
                    }
                    return false;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2dc0900
SpySabotageProduction * SpySabotageProduction::Create() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(Shared\XP1\UnitOperations\XP1_Unit_Operations_SpySabotageProduction.cpp)", "Shared/XP1/UnitOperations/XP1_Unit_Operations_SpySabotageProduction.cpp"),
        35, 51, 0) SpySabotageProduction();
}

// Linux XP2 RVA 0x2dc0970
UnitOperationTypes SpySabotageProduction::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc09a0
SpySabotageProduction::SpySabotageProduction() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP1
