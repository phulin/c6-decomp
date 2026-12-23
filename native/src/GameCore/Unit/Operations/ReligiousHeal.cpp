#include "GameCore/Unit/Operations/ReligiousHeal.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Message/Signal.inl"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da82a0
void ReligiousHeal::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da82d0
ReligiousHeal * ReligiousHeal::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReligiousHeal.cpp",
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

// Linux XP2 RVA 0x2da8790
Request ReligiousHeal::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2da8370
bool ReligiousHeal::CanStart(const Unit::Instance * pkUnit, const Operation &,
    const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType *) const {
    if (pkUnit->GetReligion().GetReligiousHealCharges() <= 0 || !pkUnit->CanMove()) {
        return false;
    }
    if (bIsExclusionTest) return true;
    Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto healTargets = GetHealTargets(pkUnit);
    return healTargets.size() != 0;
}

// Linux XP2 RVA 0x2da8400
void ReligiousHeal::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
    }

    Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0xfc565fbeu),
        Reporting::Value(0xf0548bb7u, pkUnit->GetComponentID()),
        Reporting::Value(0x6e3a8f43u,
            Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())));

    auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    auto healTargets = GetHealTargets(pkUnit);
    const int healAmount = Context::Globals::GetParameters()->COMBAT_HEAL_RELIGIOUS_CHARGE();
    bool didHeal = false;
    if (healTargets.size() != 0) {
        const int damageDelta = -healAmount;
        for (const auto & targetID : healTargets) {
            const Player::UnitID copiedTargetID(targetID);
            auto * target = Unit::CManager::EditUnit(copiedTargetID);
            if (!target) continue;
            target->ChangeDamage(damageDelta);
            Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0x8cda1c06u),
                Reporting::Value(0xf0548bb7u, target->GetComponentID()),
                Reporting::Value(0x6e3a8f43u,
                    Context::Globals::GetLocalPlayerVisibility().IsVisible(target->GetLocation())));
        }

        pkUnit->EditReligion().ChangeReligiousHealCharges(-1);
        Context::Globals::GetGame()->GetSignals().OnUnitReligiousHeal.Dispatch(
            pkUnit, static_cast<int>(healTargets.size()));
        if (pkUnit->GetReligion().GetReligiousHealCharges() > 0) {
            pkUnit->FinishMoves();
        } else {
            Reporting::Event::Send(Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
            player.EditUnits().DelayedDestroy(pkUnit);
        }
        didHeal = true;
    }
    kCallerData.bAction = didHeal;
}

// Linux XP2 RVA 0x2da87b0
eastl::vector<Player::UnitID, eastl::allocator> ReligiousHeal::GetHealTargets(
    const Unit::Instance * pHealingUnit) const {
    eastl::vector<Player::UnitID, eastl::allocator> healTargets;
    const auto * map = Context::Globals::GetMap();
    const auto religionType = pHealingUnit->GetReligion().GetReligionType();
    const auto layer = pHealingUnit->GetLocationLayer();
    const auto & samePlotUnits = map->GetUnits().GetUnits(pHealingUnit->GetLocation(), layer);
    Map::ComponentIDFixedVector samePlotIDs(samePlotUnits);

    auto unitID = samePlotIDs.begin();
    if (unitID != samePlotIDs.end()) {
        do {
            const auto * target = Unit::CManager::GetUnit(*unitID);
            if (target && target->GetReligion().GetReligiousStrength() > 0 &&
                target->GetReligion().GetReligionType() == religionType &&
                target->GetDamage() > 0) {
                healTargets.push_back(target->GetComponentID());
            }
            ++unitID;
        } while (unitID != samePlotIDs.end());
    }

    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacentPlot = map->GetAdjacentPlot(pHealingUnit->GetLocation(),
            static_cast<DirectionTypes>(direction));
        if (!adjacentPlot) continue;
        const auto & adjacentUnits = map->GetUnits().GetUnits(adjacentPlot->GetLocation(), layer);
        auto unitID = adjacentUnits.begin();
        if (unitID != adjacentUnits.end()) {
            do {
                const auto * target = Unit::CManager::GetUnit(*unitID);
                if (target && target->GetReligion().GetReligiousStrength() > 0 &&
                    target->GetReligion().GetReligionType() == religionType &&
                    target->GetDamage() > 0) {
                    healTargets.push_back(target->GetComponentID());
                }
                ++unitID;
            } while (unitID != adjacentUnits.end());
        }
    }
    return healTargets;
}

} // namespace GameCore::Unit::Operations
