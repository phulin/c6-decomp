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
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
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
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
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

// Linux XP2 RVA 0x2d9c4b0
DesignatePark * DesignatePark::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_DesignatePark.cpp"),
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

} // namespace GameCore::Unit::Operations
