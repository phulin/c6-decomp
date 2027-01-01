#include <EASTL/vector.h>

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ConvertBarbarians.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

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

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9b280
void ConvertBarbarians::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9b2b0
ConvertBarbarians * ConvertBarbarians::Create() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(Shared\Base\UnitOperations\Unit_Operations_ConvertBarbarians.cpp)", "Shared/Base/UnitOperations/Unit_Operations_ConvertBarbarians.cpp"),
        28, 51, 0) ConvertBarbarians();
}

// Linux XP2 RVA 0x2d9b2f0
UnitOperationTypes ConvertBarbarians::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9b320
ConvertBarbarians::ConvertBarbarians() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9b350
bool ConvertBarbarians::CanStart(const Unit::Instance * pkUnit, const Operation &,
                                 const Map::Plot::Instance *, bool bIsExclusionTest,
                                 ResultsType *) const {
    const Map::Instance* pkMap = Context::Globals::GetMap();
    if (pkUnit->GetReligion().GetSpreadCharges() <= 0) return false;
    if (!pkUnit->GetReligion().IsConvertsBarbarians()) return false;
    const bool canMove = pkUnit->CanMove();
    if (!canMove) {
        return canMove;
    }
    if (bIsExclusionTest) {
        if (canMove) return true;
        return false;
    }

    const uint uiLayerID = 0;
    for (int i = 0; i < 6; ++i) {
        const auto* pkAdjPlot = pkMap->GetAdjacentPlot(pkUnit->GetLocation(), static_cast<DirectionTypes>(i));
        if (pkAdjPlot != nullptr) {
            const Map::ComponentIDFixedVector& kPlotUnits =
                Context::Globals::GetMap()->GetUnits().GetUnits(pkAdjPlot->GetLocation(), uiLayerID);
            for (auto itrUnit = kPlotUnits.begin(); itrUnit != kPlotUnits.end(); ++itrUnit) {
                const auto& kPlayer = Context::Globals::GetPlayer((*itrUnit).GetOwner());
                if (kPlayer.IsBarbarian()) return true;
            }
        }
    }

    const Map::ComponentIDFixedVector& kPlotUnits =
        Context::Globals::GetMap()->GetUnits().GetUnits(pkUnit->GetLocation(), uiLayerID);
    for (auto itrUnit = kPlotUnits.begin(); itrUnit != kPlotUnits.end(); ++itrUnit) {
        const auto& kPlayer = Context::Globals::GetPlayer((*itrUnit).GetOwner());
        if (kPlayer.IsBarbarian()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d9b500
void ConvertBarbarians::Start(Unit::Instance * pkUnit, const Node &,
                              StartData & kCallerData) {
    const auto * map = Context::Globals::GetMap();
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(0xb6b48d9cu,
            pkUnit->GetX(), pkUnit->GetY());
    }

    auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()),
        pkUnit->GetComponentID(), 0);
    const bool bVisible = Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit);
    if (bVisible) {
        Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0x70d07fdeu),
            pkUnit->GetComponentID());
    }

    eastl::vector<Player::ComponentID> converted;
    const uint uiLayerID = 0u;
    for (int direction = 0; direction < 6; ++direction) {
        const auto * plot = map->GetAdjacentPlot(pkUnit->GetLocation(),
            static_cast<DirectionTypes>(direction));
        if (!plot) continue;

        const auto & units = Context::Globals::GetMap()->GetUnits().GetUnits(
            plot->GetLocation(), uiLayerID);
        for (auto unit = units.begin(); unit != units.end(); ++unit) {
            if (!Context::Globals::GetPlayer(unit->GetOwner()).IsBarbarian()) continue;
            Player::ComponentID convertedUnit;
            convertedUnit.SetID(unit->GetID());
            convertedUnit.SetPlayer(unit->GetOwner());
            converted.push_back(convertedUnit);
        }
    }

    const auto & units = Context::Globals::GetMap()->GetUnits().GetUnits(
        pkUnit->GetLocation(), uiLayerID);
    for (auto unit = units.begin(); unit != units.end(); ++unit) {
        if (Context::Globals::GetPlayer(unit->GetOwner()).IsBarbarian()) {
            Player::ComponentID convertedUnit;
            convertedUnit.SetID(unit->GetID());
            convertedUnit.SetPlayer(unit->GetOwner());
            converted.push_back(convertedUnit);
        }
    }

    for (auto & unit : converted) {
        auto & kConvertedPlayer = Context::Globals::GetPlayer(unit.GetPlayer());
        auto * convertedUnit = kConvertedPlayer.GetUnits().Find(unit.GetID());
        Unit::Manager::Edit().ChangeOwner(convertedUnit, pkUnit->GetOwner(), false, true, nullptr);
    }

    pkUnit->EditReligion().ChangeSpreadCharges(-1);
    if (pkUnit->GetReligion().GetSpreadCharges() <= 0) {
        Reporting::Event::Send(0xc1300ee7u,
            pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    } else {
        pkUnit->FinishMoves();
    }
    kCallerData.bAction = true;
}

} // namespace GameCore::Unit::Operations
