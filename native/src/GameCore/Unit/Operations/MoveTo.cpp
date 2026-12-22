#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/Deploy.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Operations/WMDStrike.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "GameCore/Unit/Operations/XP2/Repair.hpp"
#include "GameCore/Unit/Operations/XP3/CauseDisaster.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Formation/PathNode.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/SharedParameters/Location0.hpp"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Tutorial/Instance.hpp"
#include "GameCore/Tutorial/TutorialResults.hpp"
#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"

#include <algorithm>
#include <climits>

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da42e0
MoveTo::MoveTo()
{
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da4270
GameCore::Unit::Operations::MoveTo * MoveTo::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.cpp",
        27, 51, 0) MoveTo();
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
        auto it = aUnits.begin();
        const auto end = aUnits.end();
        while (it != end) {
            if (*it != pkUnit) {
                Manager::Edit().Clear(*it);
                Manager::Edit().SetActivityType(*it, UnitActivityTypes::ACTIVITY_AWAKE);
            }
            ++it;
        }
    }

    const uint uiModifiers = kNode.pkParameters->GetModifiers();
    const auto eAutomationPlayer = Player::Processor::GetPlayerProcessingAutomation();
    const auto eOwner = pkUnit->GetOwner();
    const int iPushTurn = kNode.iPushTurn;
    const int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    if ((uiModifiers & 0x10u) || iPushTurn == iCurrentTurn) {
        if (kNode.eOperation == GetOperationType()) {
            const auto * pkTarget = GetTargetPlot(pkUnit, kNode);
            if (!pkTarget || ((pkUnit->IsAutomated() || eAutomationPlayer == eOwner) &&
                Context::Globals::GetPlayerVisibility(pkUnit->GetOwner()).IsVisible(pkTarget->GetIndex()) &&
                Combat::Manager::TestAttackInto(pkUnit, pkTarget))) {
                if (eAutomationPlayer == eOwner && iPushTurn == Context::Globals::GetGame()->GetCurrentGameTurn() && pkTarget) {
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
                if (!kCallerData.iSteps) {
                    kCallerData.iETA = iTurns;
                }
            } else if (iTurns == 0) {
                kCallerData.bDone = true;
            } else {
                kCallerData.bSegmentDone = true;
            }
        }
    }

    const PlotCoord kLocation = pkUnit->GetLocation();
    if (!kLocation.IsValid()) {
        kCallerData.bDone = true;
    } else {
        const auto & kUnits = Map::GetInstance().GetUnits().GetUnits(pkUnit->GetLayeredLocation());
        const uint uiFriendlyUnits = Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit, kUnits, false);
        if (uiFriendlyUnits > Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
            if (kCallerData.bTeleported) {
                kCallerData.kLastValidLocation = kLocation;
            } else if (kCallerData.bDone && kCallerData.kLastValidLocation.IsValid()) {
                Unit::Placement::Set(pkUnit, kCallerData.kLastValidLocation, 1, 0);
            }
        } else {
            if (Unit::Placement::IsValidLocation(pkUnit, kLocation, 0, nullptr, INT_MAX, {})) {
                kCallerData.kLastValidLocation = kLocation;
            } else if (kCallerData.bTeleported) {
                kCallerData.kLastValidLocation = kLocation;
            } else if (kCallerData.bDone && kCallerData.kLastValidLocation.IsValid()) {
                Unit::Placement::Set(pkUnit, kCallerData.kLastValidLocation, 1, 0);
            }
        }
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
    const auto * pkPlot = GetTargetPlot(pkUnit, kNode);
    if (pkPlot && pkUnit->GetLocation() == pkPlot->GetLocation()) {
        return iBaseTime + iSteps;
    }
    return std::min(iBaseTime, 2);
}

// Linux XP2 RVA 0x2da4a50
bool MoveTo::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType *) const {
    if (!pkPlot) {
        return false;
    }
    if (pkUnit->IsImmobile() && pkUnit->GetDomain() != DomainTypes::DOMAIN_AIR) {
        return false;
    }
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
    if (!pkHandler) {
        return false;
    }
    pkRequest->eOperation = GetOperationType();
    pkRequest->pkParameters = pkHandler->MakeParameters();
    pkHandler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kWhere);
    return true;
}

// Linux XP2 RVA 0x2d9cb60
MoveTo::ClassParameters * MoveTo::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d9cb70
const MoveTo::ClassParameters * MoveTo::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2da4240
void MoveTo::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da42b0
UnitOperationTypes MoveTo::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.cpp",
        374, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Operations
