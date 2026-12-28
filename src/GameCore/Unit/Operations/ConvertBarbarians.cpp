#include "GameCore/Unit/Operations/ConvertBarbarians.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/ConvertBarbarians.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9b280
void ConvertBarbarians::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9b2b0
ConvertBarbarians * ConvertBarbarians::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ConvertBarbarians.cpp",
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
    const auto * map = Context::Globals::GetMap();
    if (pkUnit->GetReligion().GetSpreadCharges() <= 0) return false;
    if (!pkUnit->GetReligion().IsConvertsBarbarians()) return false;
    const bool canMove = pkUnit->CanMove();
    if (!canMove || bIsExclusionTest) return canMove;

    for (int direction = 0; direction < 6; ++direction) {
        const auto * plot = map->GetAdjacentPlot(pkUnit->GetLocation(),
            static_cast<DirectionTypes>(direction));
        if (!plot) continue;

        const auto & units = Context::Globals::GetMap()->GetUnits().GetUnits(
            plot->GetLocation(), 0u);
        auto unit = units.begin();
        if (unit != units.end()) {
            do {
                if (Context::Globals::GetPlayer(unit->GetOwner()).IsBarbarian()) return true;
                ++unit;
            } while (unit != units.end());
        }
    }

    auto unit = Context::Globals::GetMap()->GetUnits().GetUnits(
        pkUnit->GetLocation(), 0u).begin();
    if (unit != Context::Globals::GetMap()->GetUnits().GetUnits(
        pkUnit->GetLocation(), 0u).end()) {
        do {
            if (Context::Globals::GetPlayer(unit->GetOwner()).IsBarbarian()) return true;
            ++unit;
        } while (unit != Context::Globals::GetMap()->GetUnits().GetUnits(
        pkUnit->GetLocation(), 0u).end());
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
