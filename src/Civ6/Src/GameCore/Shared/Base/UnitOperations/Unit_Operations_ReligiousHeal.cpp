#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReligiousHeal.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/ReligiousHeal.cpp.h"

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

} // namespace GameCore::Unit::Operations
