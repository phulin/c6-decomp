#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_DesignatePark.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/DesignatePark.cpp.h"
#include <EASTL/algorithm.h>

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9c480
void DesignatePark::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9c920
SharedParameters::InstanceRef DesignatePark::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_DesignatePark.cpp"),
        138, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d9c550
bool DesignatePark::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance *,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit->GetLocation().IsValid()) return false;

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<unsigned>(pkUnit->GetType()));
    if (pkUnitDefinition && pkUnit->GetParkCharges() <= 0) return false;
    if (bIsExclusionTest) return true;
    if (!pkUnit->CanMove()) return false;

    auto possibleParkTiles = GameCore::Game::NationalParks::Get().GetPossibleParkTiles(
        pkUnit->GetOwner());
    if (eastl::find(possibleParkTiles.begin(), possibleParkTiles.end(), pkUnit->GetPlot()->GetIndex()) ==
        possibleParkTiles.end()) {
        if (pkResults) {
            auto text = Localization::Lookup("LOC_UNITOPERATION_CANNOT_DESIGNATE_PARK");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d9c6c0
void DesignatePark::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node & kNode,
    GameCore::Unit::Operations::StartData &) {
    const auto * pkPlot = pkUnit->GetPlot();
    if (!CanStart(pkUnit, kNode, pkPlot, false, nullptr)) return;

    const auto owner = pkUnit->GetOwner();
    const auto * pkBaseTile = GameCore::Game::NationalParks::Get().GetAssociatedBaseTile(
        pkPlot, owner);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    GameCore::Game::NationalParks::Edit().DesignatePark(owner, pkBaseTile->GetLocation());

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<unsigned>(pkUnit->GetType()));
    const auto formationClass = GameCore::Definition::Utility::NameToFormationClassType(
        static_cast<int>(pkUnitDefinition->GetFormationClassHash()));
    pkUnit->ChangeParkCharges(-1);
    if (pkUnitDefinition && pkUnit->GetParkCharges() < 1 &&
        formationClass == GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
        GameCore::Reporting::Event::Send(
            0xc1300ee7u, pkUnit->GetComponentID(), 0);
        GameCore::Context::Globals::EditPlayer(owner).EditUnits().DelayedDestroy(pkUnit);
    } else {
        pkUnit->FinishMoves();
    }
}

// Linux XP2 RVA 0x2d9c830
GameCore::Unit::Operations::Request DesignatePark::MakeRequest(int iX, int iY) {
    const auto * pkHandler = Manager::Get().GetHandlerFromHash(Types::TypeHash::DESIGNATE_PARK);
    if (pkHandler) {
        GameCore::Unit::Operations::Request request(pkHandler->GetType());
        request.pkParameters = pkHandler->MakeParameters();
        static_cast<const DesignatePark *>(pkHandler)->EditParameters(
            request.pkParameters.get())->SetAsLocation(iX, iY);
        return request;
    }
    return GameCore::Unit::Operations::Request();
}

} // namespace GameCore::Unit::Operations
