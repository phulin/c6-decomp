#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ClearContamination.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d99bc0
void ClearContamination::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d99bf0
ClearContamination * ClearContamination::Create() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(Shared\Base\UnitOperations\Unit_Operations_ClearContamination.cpp)", "Shared/Base/UnitOperations/Unit_Operations_ClearContamination.cpp"),
        33, 51, 0) ClearContamination();
}

// Linux XP2 RVA 0x2d99c30
UnitOperationTypes ClearContamination::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d99c60
ClearContamination::ClearContamination() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d99c90
bool ClearContamination::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance * pkPlot, bool, ResultsType *) const {
    if (pkUnit->GetBuildCharges() <= 0) return false;
    if (pkUnit->IsGreatPerson()) return false;
    if (!pkUnit->CanMove()) return false;
    if (!Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex())) return false;

    const Player::PropertyValue * property = Player::Manager::GetInstance().FindProperty(
        pkUnit->GetOwner(), 0x457dea47u);
    if (property == nullptr || static_cast<bool>(*property)) return true;
    return false;
}

// Linux XP2 RVA 0x2d99d20
void ClearContamination::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    Player::Instance & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const Map::Plot::Instance * plot = pkUnit->GetPlot();
    if (Game::Fallout::Manager::GetInstance().GetFalloutTurnsRemaining(plot->GetIndex()) > 0) {
        Game::Fallout::Manager::GetInstance().RemoveFallout(plot->GetIndex());
        const auto& kLocalPlayerVisibility = Context::Globals::GetLocalPlayerVisibility();
        if (kLocalPlayerVisibility.IsVisible(pkUnit->GetLocation())) {
            Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0x4250ab4fu), pkUnit->GetComponentID());
            Context::Globals::GetGame()->GetSignals().OnContaminationCleared.Dispatch(pkUnit, plot, player);
        }

        pkUnit->ChangeBuildCharges(-1);
        if (pkUnit->GetBuildCharges() <= 0) {
            if (!pkUnit->IsCombat()) {
                Reporting::Event::Send(0xc1300ee7u, pkUnit->GetComponentID(), 0);
                player.EditUnits().DelayedDestroy(pkUnit);
            }
        } else {
            pkUnit->FinishMoves();
        }
        kCallerData.bAction = true;
    }
}

// Linux XP2 RVA 0x2d99f00
Request ClearContamination::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
