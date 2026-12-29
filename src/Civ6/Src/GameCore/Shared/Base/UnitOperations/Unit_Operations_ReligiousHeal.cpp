#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReligiousHeal.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/src/Platform/Memory.hpp"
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
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da82a0
void ReligiousHeal::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da8790
Request ReligiousHeal::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2da8370
bool ReligiousHeal::CanStart(const Unit::Instance * pkUnit, const Operation &,
    const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType *) const {
    if (pkUnit->GetReligion().GetReligiousHealCharges() <= 0) return false;
    if (!pkUnit->CanMove()) return false;
    if (bIsExclusionTest) return true;
    Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto healTargets = GetHealTargets(pkUnit);
    return healTargets.size() != 0;
}

// Linux XP2 RVA 0x2da8400
void ReligiousHeal::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0xfc565fbeu),
        Reporting::Value(0xf0548bb7u, pkUnit->GetComponentID()),
        Reporting::Value(0x6e3a8f43u,
            Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())));

    auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    auto healTargets = GetHealTargets(pkUnit);
    const int healAmount = Context::Globals::GetParameters()->COMBAT_HEAL_RELIGIOUS_CHARGE();
    if (healTargets.size() > 0) {
        for (auto kUnitID : healTargets) {
            auto * target = Unit::CManager::EditUnit(kUnitID);
            if (target) {
                target->ChangeDamage(-healAmount);
                Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0x8cda1c06u),
                    Reporting::Value(0xf0548bb7u, target->GetComponentID()),
                    Reporting::Value(0x6e3a8f43u,
                        Context::Globals::GetLocalPlayerVisibility().IsVisible(target->GetLocation())));
            }
        }

        pkUnit->EditReligion().ChangeReligiousHealCharges(-1);
        Context::Globals::GetGame()->GetSignals().OnUnitReligiousHeal.Dispatch(
            pkUnit, static_cast<int>(healTargets.size()));
        if (pkUnit->GetReligion().GetReligiousHealCharges() <= 0) {
            Reporting::Event::Send(0xc1300ee7u, pkUnit->GetComponentID(), 0);
            player.EditUnits().DelayedDestroy(pkUnit);
        } else {
            pkUnit->FinishMoves();
        }
        kCallerData.bAction = true;
    } else {
        kCallerData.bAction = false;
    }
}

// Linux XP2 RVA 0x2da87b0
eastl::vector<Player::UnitID, eastl::allocator> ReligiousHeal::GetHealTargets(
    const Unit::Instance * pHealingUnit) const {
    eastl::vector<Player::UnitID, eastl::allocator> healTargets;
    const auto * map = Context::Globals::GetMap();
    const auto religionType = pHealingUnit->GetReligion().GetReligionType();
    const auto layer = pHealingUnit->GetLocationLayer();
    Map::ComponentIDFixedVector samePlotIDs = map->GetUnits().GetUnits(pHealingUnit->GetLocation(), layer);

    for (const Player::ComponentID* unitID = samePlotIDs.begin(); unitID != samePlotIDs.end(); ++unitID) {
        const auto * target = Unit::CManager::GetUnit(*unitID);
        if (target && target->GetReligion().GetReligiousStrength() > 0 &&
            target->GetReligion().GetReligionType() == religionType &&
            target->GetDamage() > 0) {
            healTargets.push_back(target->GetComponentID());
        }
    }

    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacentPlot = map->GetAdjacentPlot(pHealingUnit->GetLocation(),
            static_cast<DirectionTypes>(direction));
        if (!adjacentPlot) continue;
        const auto & adjacentUnits = map->GetUnits().GetUnits(adjacentPlot->GetLocation(), layer);
        for (const Player::ComponentID* unitID = adjacentUnits.begin(); unitID != adjacentUnits.end(); ++unitID) {
            const auto * target = Unit::CManager::GetUnit(*unitID);
            if (target && target->GetReligion().GetReligiousStrength() > 0 &&
                target->GetReligion().GetReligionType() == religionType &&
                target->GetDamage() > 0) {
                healTargets.push_back(target->GetComponentID());
            }
        }
    }
    return healTargets;
}

// Linux XP2 RVA 0x2da82d0
ReligiousHeal * ReligiousHeal::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_ReligiousHeal.cpp"),
        33, 51, 0) ReligiousHeal();
}

// Linux XP2 RVA 0x2da8310
UnitOperationTypes ReligiousHeal::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da8340
ReligiousHeal::ReligiousHeal() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
