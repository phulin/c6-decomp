#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/BuildingVisStateArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/City/BuildingVisualState.cpp.h"
#include <new>

namespace GameCore::City {

static BuildingVisStateArray ms_VisualStateArray;
static Reporting::Event::ParameterMap ms_VisualStateRestore;

// Linux XP2 RVA 0x2864f30
void Buildings::RestoreVisualState() {
    const auto& kBuildQueue = GetCity().GetBuildQueue();
    constexpr uint DEFAULT_BUILDING_BUFFER_COUNT = 15;
    if (ms_VisualStateArray.capacity() < DEFAULT_BUILDING_BUFFER_COUNT)
        ms_VisualStateArray.reserve(DEFAULT_BUILDING_BUFFER_COUNT);

    const auto& kDistricts = GetCity().GetDistricts();
    for (auto itrDistrict = kDistricts.Begin(); itrDistrict != kDistricts.End(); ++itrDistrict) {
        const auto* pkDistrict = kDistricts.GetDistrictByID(*itrDistrict);
        int iDistrictPlotIndex = Context::Globals::GetMap()->GetPlotIndex(pkDistrict->GetLocation());
        ms_VisualStateArray.clear();

        int iBuilding = 0;
        for (auto itr = m_aiBuildingLoc.begin(); itr != m_aiBuildingLoc.end(); ++itr, ++iBuilding) {
            int iBuiltPlotIndex = *itr;
            int iConstructPlotIndex = kBuildQueue.GetConstructionPlot(static_cast<BuildingTypes>(iBuilding));
            if (iDistrictPlotIndex != iBuiltPlotIndex && iConstructPlotIndex != iDistrictPlotIndex)
                continue;

            bool bMutualExclusiveBuildingAlreadyExists = false;
            const auto* pBuildingInfo = Definitions::GetBuildingDefinitions().At(iBuilding);
            for (const auto& sharedIt : pBuildingInfo->GetMutuallyExclusiveBuildingReference()) {
                if (sharedIt) {
                    const auto eOtherBuilding = static_cast<BuildingTypes>(
                        sharedIt->GetMutuallyExclusiveBuildingReference()->GetCollectionIndex());
                    for (auto& rBldg : ms_VisualStateArray) {
                        if (rBldg.eBuilding == eOtherBuilding) {
                            bMutualExclusiveBuildingAlreadyExists = true;
                            break;
                        }
                    }
                    break;
                }
            }
            if (bMutualExclusiveBuildingAlreadyExists) continue;

            ::new (ms_VisualStateArray.push_back_uninitialized()) Events::BuildingEvent::BuildingVisState1;
            auto& kVisState = ms_VisualStateArray.back();
            kVisState.eBuilding = static_cast<BuildingTypes>(iBuilding);
            kVisState.iPercentComplete = iConstructPlotIndex != -1
                ? kBuildQueue.GetPercentComplete(kVisState.eBuilding) : 100;
            kVisState.eVisState = Context::Globals::GetLocalPlayerVisibility().GetRevealedState(iDistrictPlotIndex);
            kVisState.bPillaged = IsPillaged(kVisState.eBuilding);
        }
        if (ms_VisualStateArray.size()) {
            ms_VisualStateRestore.SetVariant(0xf343dc5a, pkDistrict->GetComponentID(),
                                             Data::VariantValueType::dvt_UserType, 0x1000000);
            ms_VisualStateRestore.SetVariant(0x23739f42, GetCity().GetComponentID(),
                                             Data::VariantValueType::dvt_UserType, 0x1000000);
            ms_VisualStateRestore.SetVariant(0xc1641d80, ms_VisualStateArray.data(),
                                             ms_VisualStateArray.size(), Data::VariantValueType::dvt_None, 0);
            Reporting::Event::Send(0xd4d926b0, ms_VisualStateRestore);
        }
    }
}

// Linux XP2 RVA 0x2865260
void Buildings::RestoreVisibility() {
    const auto& kBuildQueue = GetCity().GetBuildQueue();
    int iBuilding = 0;
    for (auto itr = m_aiBuildingLoc.begin(); itr != m_aiBuildingLoc.end(); ++itr, ++iBuilding) {
        int iPlotIndex = kBuildQueue.GetConstructionPlot(static_cast<BuildingTypes>(iBuilding));
        if (iPlotIndex == -1) iPlotIndex = *itr;
        if (iPlotIndex == -1) continue;
        const PlotCoord kLocation = Context::Globals::GetMap()->GetPlotXY(iPlotIndex);
        if (!kLocation.IsValid()) continue;
        const int iState = static_cast<int>(Context::Globals::GetLocalPlayerVisibility().GetRevealedState(kLocation));
        if (iState)
            Reporting::Event::Send(Reporting::Event::Type(0x037a1bee, static_cast<uint>(iBuilding)), kLocation, iState);
    }
}

} // namespace GameCore::City
