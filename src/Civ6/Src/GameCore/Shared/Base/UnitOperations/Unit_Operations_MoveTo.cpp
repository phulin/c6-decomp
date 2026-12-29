#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Deploy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyZombify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WMDStrike.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Repair.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_CauseDisaster.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_SacrificeUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Tutorial_Instance.h"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include <algorithm>
#include <climits>

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da42e0
MoveTo::MoveTo()
{
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da4310
void MoveTo::Start(Unit::Instance * pkUnit, const Node & kNode, StartData &) {
    const auto * pkPlot = GetTargetPlot(pkUnit, kNode);
    if (pkPlot) {
        const auto eOwner = pkUnit->GetOwner();
        const auto & kVisibility = Context::Globals::GetPlayerVisibility(eOwner);
        if (!kVisibility.IsVisible(pkPlot->GetIndex())) {
            auto * pkParameters = kNode.pkParameters.get();
            if (pkParameters) {
                pkParameters->SetModifiers(pkParameters->GetModifiers() & ~0x10u);
            }
        }
    }
}

// Linux XP2 RVA 0x2da4380
bool MoveTo::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    if (kNode.iPushTurn == Context::Globals::GetGame()->GetCurrentGameTurn()) {
        Unit::InstanceArray aUnits;
        pkUnit->GetFormation()->GetUnits(&aUnits);
        for (auto *& pkOtherUnit : aUnits) {
            if (pkOtherUnit != pkUnit) {
                Manager::Edit().Clear(pkOtherUnit);
                Manager::Edit().SetActivityType(pkOtherUnit, UnitActivityTypes::ACTIVITY_AWAKE);
            }
        }
    }

    const uint uiModifiers = kNode.pkParameters->GetModifiers();
    const bool bIsAutomoves = Player::Processor::GetPlayerProcessingAutomation() == pkUnit->GetOwner();
    if (kNode.iPushTurn == Context::Globals::GetGame()->GetCurrentGameTurn() || (uiModifiers & 0x10u)) {
        if (kNode.eOperation == GetOperationType()) {
            const auto * pkTarget = GetTargetPlot(pkUnit, kNode);
            if (!pkTarget || ((pkUnit->IsAutomated() || bIsAutomoves) &&
                Context::Globals::GetPlayerVisibility(pkUnit->GetOwner()).IsVisible(pkTarget->GetIndex()) &&
                Combat::Manager::TestAttackInto(pkUnit, pkTarget))) {
                if (bIsAutomoves && kNode.iPushTurn == Context::Globals::GetGame()->GetCurrentGameTurn() && pkTarget) {
                    kCallerData.bSegmentDone = true;
                } else {
                    kCallerData.bDone = true;
                }
            } else {
                const auto eTutorialResult = Context::Globals::GetContext()->GetTutorial()->OnUnitMoveTo(pkUnit, pkTarget->GetLocation());
                if (eTutorialResult == Tutorial::TUTORIAL_CANCEL_MOVEMENT) {
                    return true;
                }

                auto * pkParameters = GetParameters(kNode.pkParameters.get());
                const PlotCoord kTargetLocation = pkParameters->AsLocation();
                const int iTestTurns = Formation::Movement::TestMoveTo(pkUnit->EditFormation(), kTargetLocation, uiModifiers);
                if (iTestTurns <= 0) {
                    kCallerData.bDone = true;
                } else {
                    const auto * pkPath = pkUnit->GetFormation()->GetPathFirstNode();
                    if (pkPath && pkPath->GetTurn() <= 1) {
                        if ((uiModifiers & 0x10u) && !pkPath->GetFlag(1) &&
                            Combat::Manager::TestAttackInto(pkUnit, pkPath->GetLocation())) {
                            bool bTeleported = false;
                            Combat::Manager::AttackInto(pkUnit, pkPath->GetLocation(), &bTeleported);
                            kCallerData.bTeleported = bTeleported;
                            kCallerData.bDone = true;
                        } else if (Combat::Manager::IsEnemyAt(pkUnit, pkPath->GetLocation())) {
                            kCallerData.bDone = true;
                        }
                    }
                }
            }
        }
    }

    if (!kCallerData.bDone) {
        const auto eDomain = pkUnit->GetDomain();
        auto * pkFormation = pkUnit->EditFormation();
        if (eDomain == DomainTypes::DOMAIN_AIR) {
            auto * pkParameters = GetParameters(kNode.pkParameters.get());
            Formation::Movement::MoveTo(pkFormation, pkParameters->AsLocation(), uiModifiers);
            kCallerData.bDone = true;
        } else if (pkFormation->HasMovedIntoZOC()) {
            kCallerData.bSegmentDone = true;
        } else {
            auto * pkParameters = GetParameters(kNode.pkParameters.get());
            const int iTurns = Formation::Movement::MoveTo(pkFormation, pkParameters->AsLocation(), uiModifiers);
            if (iTurns > 0) {
                kCallerData.bAction = true;
            } else if (iTurns == 0) {
                kCallerData.bDone = true;
            } else {
                kCallerData.bSegmentDone = true;
            }
            if (!kCallerData.iSteps) {
                kCallerData.iETA = iTurns;
            }
        }
    }

    const PlotCoord kLocation = pkUnit->GetLocation();
    if (kLocation.IsValid()) {
        const bool bStacked = Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit, Map::GetInstance().GetUnits().GetUnits(pkUnit->GetLayeredLocation()), false) >
            Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
        if ((!bStacked && Unit::Placement::IsValidLocation(pkUnit, kLocation, 0, nullptr, INT_MAX, {})) ||
            kCallerData.bTeleported) {
            kCallerData.kLastValidLocation = kLocation;
        } else if (kCallerData.bDone && kCallerData.kLastValidLocation.IsValid()) {
            Unit::Placement::Set(pkUnit, kCallerData.kLastValidLocation, 1, 0);
        }
    } else {
        kCallerData.bDone = true;
    }
    return false;
}

// Linux XP2 RVA 0x2da48f0
bool MoveTo::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    if (pkUnit->GetLocation() == GetParameters(kNode.pkParameters.get())->AsLocation()) {
        kCallerData.bDone = true;
    }
    return false;
}

// Linux XP2 RVA 0x2da4970
const Map::Plot::Instance * MoveTo::GetTargetPlot(Unit::Instance *, const Node & kNode) const {
    return Context::Globals::GetMap()->GetPlot(GetParameters(kNode.pkParameters.get())->AsLocation());
}

// Linux XP2 RVA 0x2da49d0
int MoveTo::CalculateTimer(Unit::Instance * pkUnit, const Node & kNode, int iBaseTime, int iSteps) {
    const auto* pkTargetPlot = GetTargetPlot(pkUnit, kNode);
    if (pkTargetPlot && pkUnit->GetLocation() == pkTargetPlot->GetLocation())
        iBaseTime += iSteps;
    else
        iBaseTime = std::min(2, iBaseTime);
    return iBaseTime;
}

// Linux XP2 RVA 0x2da4a50
bool MoveTo::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType *) const {
    if (!pkPlot || pkUnit->IsImmobile() && pkUnit->GetDomain() != DomainTypes::DOMAIN_AIR) return false;
    const auto * pkUnitDefinition = Definitions::GetUnitDefinitions().At(static_cast<uint>(pkUnit->GetType()));
    if (pkUnitDefinition && (pkUnitDefinition->IsSpy() || pkUnitDefinition->IsMakeTradeRoute())) {
        return false;
    }
    if (pkUnit->GetDomain() == DomainTypes::DOMAIN_AIR) {
        return false;
    }
    if (!bIsExclusionTest) {
        PlotCoord kRequestedLocation;
        if (kRequest.pkParameters) {
            kRequestedLocation = GetParameters(kRequest.pkParameters.get())->AsLocation();
        }
        if (pkPlot->GetLocation() == kRequestedLocation) {
            return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2da4b40
bool MoveTo::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    Placement::CompleteMovement(pkUnit);
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2da4b70
Request MoveTo::MakeRequest(int iX, int iY, int iFlags) {
    const auto * pkHandler = static_cast<const MoveTo *>(Manager::Get().GetHandlerFromHash(Types::TypeHash::MOVE_TO));
    Request kRequest = pkHandler ? Request(GetOperationType()) : Request();
    if (pkHandler) {
        kRequest.pkParameters = pkHandler->MakeParameters();
        pkHandler->EditParameters(kRequest.pkParameters.get())->SetAsLocation(iX, iY);
        kRequest.pkParameters->uiModifiers = iFlags;
        kRequest.iFlags = iFlags;
    }
    return kRequest;
}

// Linux XP2 RVA 0x2da4c70
bool MoveTo::MakeRequest(const PlotCoord & kWhere, Request * pkRequest) {
    const auto * pkHandler = static_cast<const MoveTo *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (pkHandler) {
        pkRequest->eOperation = GetOperationType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        pkHandler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kWhere);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2da4240
void MoveTo::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da4950
bool MoveTo::TimerComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return false;
}

// Linux XP2 RVA 0x2da4960
bool MoveTo::ChangeSelectionCycle(Unit::Instance * pkUnit) {
    return false;
}

// Linux XP2 RVA 0x2da4d30
SharedParameters::InstanceRef MoveTo::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_MoveTo.cpp"),
        374, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2da4270
GameCore::Unit::Operations::MoveTo * MoveTo::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_MoveTo.cpp"),
        27, 51, 0) MoveTo();
}

// Linux XP2 RVA 0x2da42b0
UnitOperationTypes MoveTo::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

} // namespace GameCore::Unit::Operations
