#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AutomateExplore.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Operations/AutomateExplore.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95da0
void AutomateExplore::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d95e70
bool AutomateExplore::Update(Unit::Instance * pkUnit, const Node &, ProcessingData & kCallerData) {
    ::Types::Vector<PlotCoord, ::Types::LinearAlloc::Default<1, 0> > forbiddenLocations;
    forbiddenLocations.reserve(pkUnit->GetMovesRemaining().AsInt());
    auto * pkCallerData = &kCallerData;
    const auto * pkPlayer = &Player::Manager::GetInstance().GetPlayer(pkUnit->GetOwner());
    bool first = true;
    while (!pkUnit->IsDelayedDeath() && pkUnit->CanMove() &&
           pkPlayer->GetInfluenceMap().GetInfluence(pkUnit->GetLocation()) == 0 &&
           !pkUnit->GetExperience().CanPromote()) {
        if (pkUnit->GetFormation()->GetUnitCount() != 1) {
            break;
        }
        auto * log = Context::Globals::GetLogging()->GetLogFile(0xa5819a7cu);
        const auto target = AI::Homeland::FindExplorationPoint(
            pkUnit, 0x1042, *pkPlayer, forbiddenLocations, first, log);
        if (!target.IsValid()) {
            if (!first) {
                pkUnit->FinishMoves();
            }
            break;
        }
        const auto origin = pkUnit->GetLocation();
        auto * pkFormation = pkUnit->EditFormation();
        if (pkFormation->HasMovedIntoZOC()) {
            break;
        }
        auto previous = pkUnit->GetLocation();
        while (Formation::Movement::MoveTo(pkFormation, target, 0x1042) > 0 &&
               pkUnit->GetLocation() != previous) {
            previous = pkUnit->GetLocation();
        }
        first = false;
        if (pkUnit->GetLocation() == origin) {
            pkUnit->FinishMoves();
            break;
        }
    }
    pkCallerData->bDone = first;
    return false;
}

// Linux XP2 RVA 0x2d960d0
bool AutomateExplore::CanStart(const Unit::Instance * pkUnit, const Operation &,
                               const Map::Plot::Instance *, bool bIsExclusionTest,
                               ResultsType * pkResults) const {
    if ((pkUnit->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_LAND_COMBAT ||
         pkUnit->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_NAVAL) &&
        (pkUnit->GetDomain() == DomainTypes::DOMAIN_LAND ||
         pkUnit->GetDomain() == DomainTypes::DOMAIN_SEA)) {
        const auto & owningPlayer = Player::Manager::GetInstance().GetPlayer(pkUnit->GetOwner());
        if (bIsExclusionTest) {
            return owningPlayer.IsHuman();
        } else {
            uint moveFlags = 0x42;
            ::Types::Vector<PlotCoord, ::Types::LinearAlloc::Default<1, 0> > forbiddenLocations;
            forbiddenLocations.reserve(pkUnit->GetMovesRemaining().AsInt());
            const auto & unitOwner = Player::Manager::GetInstance().GetPlayer(pkUnit->GetOwner());
            PlotCoord exploreLocation = AI::Homeland::FindExplorationPoint(
                pkUnit, moveFlags, unitOwner, forbiddenLocations, true, nullptr);

            bool canStart = true;
            if (pkResults) {
                const auto * const map = Context::Globals::GetMap();
                const auto * const plot = map->GetPlot(exploreLocation);
                if (plot && plot->IsGoodyHut()) {
                    auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_AUTOEXPLORE_NEAR_GOODY_HUT");
                    text << Definitions::GetImprovementDefinitions().Find(
                        static_cast<uint>(plot->GetImprovementType()))->GetName();
                    Reporting::AddString(*pkResults, 0x87150719u, text);
                    canStart = false;
                } else if (pkUnit->GetFormation() && pkUnit->GetFormation()->GetUnitCount() > 1) {
                    auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_AUTOEXPLORE_IN_FORMATION");
                    Reporting::AddString(*pkResults, 0x87150719u, text);
                    canStart = false;
                } else if (owningPlayer.GetInfluenceMap().GetInfluence(pkUnit->GetLocation()) > 0) {
                    auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_AUTOEXPLORE_IN_DANGER");
                    Reporting::AddString(*pkResults, 0x87150719u, text);
                    canStart = false;
                } else if (pkUnit->GetExperience().CanPromote()) {
                    auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_AUTOEXPLORE_PROMOTION_AVAILABLE");
                    Reporting::AddString(*pkResults, 0x87150719u, text);
                    canStart = false;
                }
            }
            return owningPlayer.IsHuman() && canStart && exploreLocation.IsValid();
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d963a0
bool AutomateExplore::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return false;
}

// Linux XP2 RVA 0x2d963b0
SharedParameters::InstanceRef AutomateExplore::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_AutomateExplore.cpp"),
        161, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Operations
