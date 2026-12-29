#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Deploy.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include <cstring>

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9b930
void Deploy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9c140
SharedParameters::InstanceRef Deploy::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_Deploy.cpp"),
        147, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d9c1d0
bool Deploy::MakeRequest(PlotCoord location, Request * pkRequest) {
    const auto *handler = static_cast<const Deploy *>(Manager::Get().GetHandlerFromHash(Types::DEPLOY));
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(location);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d9ba00
void Deploy::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    if (pkUnit) {
        const PlotCoord kLocation = GetParameters(kNode.pkParameters.get())->AsLocation();
        Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()),
            pkUnit->GetComponentID(), 0);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_INTERCEPT);
        Formation::Movement::MoveTo(pkUnit->EditFormation(), kLocation,
            kNode.pkParameters->GetModifiers() | 0x800u);
        pkUnit->FinishMoves();
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2d9baf0
bool Deploy::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
    const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit->GetDomain() != DomainTypes::DOMAIN_AIR) return false;
    if (std::strcmp(pkUnit->GetDefinition()->GetPromotionClass(), "PROMOTION_CLASS_AIR_BOMBER") == 0)
        return false;
    if (bIsExclusionTest) return true;

    const Map::Instance * pkMap = Context::Globals::GetMap();
    PlotCoord kLocation = pkUnit->GetLocation();
    PlayerTypes ePlayer = pkUnit->GetOwner();
    int iRange = pkUnit->GetMaxMoves();
    const auto & kPlayerVis = Context::Globals::GetPlayerVisibility(ePlayer);
    PlotCoord kTargetLocation;
    if (kRequest.pkParameters) {
        kTargetLocation = GetParameters(kRequest.pkParameters.get())->AsLocation();
    }

    if (!kTargetLocation.IsValid()) {
        if (pkResults) {
            ::Types::Vector<unsigned int,
                ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> aDeploymentPlots;
            // Linux XP2 RVA 0x2d9c380
            auto canDeployFcn = [pkUnit, &aDeploymentPlots, pkMap, iRange, this, &kLocation, &kPlayerVis]
                (const Map::Plot::Instance * pkPlot) {
                    if (!kPlayerVis.IsVisible(pkPlot->GetLocation())) return;
                    if (pkMap->GetPlotDistance(kLocation, pkPlot->GetLocation()) > iRange) return;
                    if (!CanDeployInPlot(pkUnit, pkPlot)) return;
                    aDeploymentPlots.push_back(static_cast<unsigned int>(pkPlot->GetIndex()));
                };
            pkMap->IterateNeighbors(kLocation, iRange, canDeployFcn);

            if (aDeploymentPlots.size() > 0) {
                pkResults->SetVariant(0x7341ab55u, &aDeploymentPlots.front(), aDeploymentPlots.size());
                return true;
            } else {
                return false;
            }
        }
    } else {
        const Map::Plot::Instance * pkTargetPlot = pkMap->GetPlot(kTargetLocation);
        if (kPlayerVis.IsVisible(pkTargetPlot->GetLocation())) {
            if (pkMap->GetPlotDistance(kLocation, pkTargetPlot->GetLocation()) <= iRange) {
                if (CanDeployInPlot(pkUnit, pkTargetPlot)) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d9be00
bool Deploy::CanDeployInPlot(const Unit::Instance * pkUnit,
    const Map::Plot::Instance * pkPlot) const {
    if (!pkPlot) return false;

    const Map::Instance * pkMap = Context::Globals::GetMap();
    const PlotCoord kPlotLocation = pkPlot->GetLocation();
    const int iMaxMoves = pkUnit->GetMaxMoves();
    if (pkPlot->IsImpassable()) return false;

    const auto & kDiplomacy = Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy();
    if (pkPlot->GetOwner() != pkUnit->GetOwner() &&
        pkPlot->GetOwner() != static_cast<PlayerTypes>(-1) &&
        !kDiplomacy.HasAllied(pkPlot->GetOwner())) return false;

    const auto eFeature = pkPlot->GetFeature().GetType();
    if (eFeature != FeatureTypes::NO_FEATURE) {
        const auto * pkFeature = Definitions::GetFeatureDefinitions().At(
            static_cast<unsigned int>(eFeature));
        if (pkFeature && pkFeature->GetUnitMovements().GetCount() != 0) {
            const auto * pkMovement = pkFeature->GetUnitMovements().At(0);
            if (!pkMovement->IsAllowPassthrough() || !pkMovement->IsAllowDestination()) return false;
        }
    }

    PlotCoord kParentLocation;
    const auto & kPairing = ObjectPairing::Manager::GetInstance();
    const Player::ComponentID kParent = kPairing.GetParent(pkUnit->GetComponentID());
    const auto & kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (kParent.GetType() == 3) {
        const auto * pkDistrict = kPlayer.GetDistricts().Find(kParent.GetID());
        if (pkDistrict) kParentLocation = pkDistrict->GetLocation();
    }
    if (!kParentLocation.IsValid() && kParent.GetType() == 1) {
        const auto * pkCarrier = kPlayer.GetUnits().Find(kParent.GetID());
        if (pkCarrier) kParentLocation = pkCarrier->GetLocation();
    }
    if (!kParentLocation.IsValid() && kParent.GetType() == 0x46) {
        const auto * pkParentPlot = pkMap->GetPlot(static_cast<int>(kParent.GetID()));
        if (pkParentPlot) kParentLocation = pkParentPlot->GetLocation();
    }
    if (!kParentLocation.IsValid()) return false;
    if (pkMap->GetPlotDistance(kParentLocation, kPlotLocation) > iMaxMoves) return false;

    const auto & kUnits = pkMap->GetUnits().GetUnits(kPlotLocation, pkUnit->GetLocationLayer());
    if (kUnits.size() == 0) return true;
    for (auto it = kUnits.begin(); it != kUnits.end(); ++it) {
        const auto * pkOtherUnit = Unit::CManager::GetUnit(*it);
        if (pkOtherUnit->GetOwner() != pkUnit->GetOwner()) return false;
        const auto eOtherFormationClass = pkOtherUnit->GetFormationClass();
        const auto eUnitFormationClass = pkUnit->GetFormationClass();
        if (pkOtherUnit != pkUnit && eOtherFormationClass == eUnitFormationClass) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d9b960
Deploy * Deploy::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_Deploy.cpp"),
        37, 51, 0) Deploy();
}

// Linux XP2 RVA 0x2d9b9a0
UnitOperationTypes Deploy::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9b9d0
Deploy::Deploy() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
