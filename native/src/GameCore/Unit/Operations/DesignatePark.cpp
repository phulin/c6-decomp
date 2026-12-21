#include "GameCore/Unit/Operations/DesignatePark.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include <EASTL/algorithm.h>

namespace Localization { String Lookup(const char * key); }

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9c480
void DesignatePark::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9c4b0
DesignatePark * DesignatePark::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_DesignatePark.cpp",
        36, 51, 0) DesignatePark();
}

// Linux XP2 RVA 0x2d9c4f0
UnitOperationTypes DesignatePark::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9c520
DesignatePark::DesignatePark() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9c920
SharedParameters::InstanceRef DesignatePark::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_DesignatePark.cpp",
        138, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d9c9f0
DesignatePark::ClassParameters * DesignatePark::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d9ca00
const DesignatePark::ClassParameters * DesignatePark::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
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
    const auto first = possibleParkTiles.begin();
    const auto last = possibleParkTiles.end();
    if (eastl::find(first, last, pkUnit->GetPlot()->GetIndex()) ==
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
    if (pkUnitDefinition && pkUnit->GetParkCharges() <= 0 &&
        formationClass == GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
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
