#include "GameCore/Unit/Operations/XP2/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP2/MakeTradeRoute.cpp.h"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc6900
void MakeTradeRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc6930
MakeTradeRoute * MakeTradeRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_MakeTradeRoute.cpp",
        37, 51, 0) MakeTradeRoute();
}

// Linux XP2 RVA 0x2dc69a0
UnitOperationTypes MakeTradeRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc69d0
MakeTradeRoute::MakeTradeRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc6a00
void MakeTradeRoute::Start(GameCore::Unit::Instance * pkUnit,
                           const GameCore::Unit::Operations::Node & kNode,
                           GameCore::Unit::Operations::StartData & kCallerData) {
    auto * pOriginCity = GameCore::City::CManager::EditCityAt(pkUnit->GetLocation());
    auto * pDestinationCity = GameCore::City::CManager::EditCityAt(
        GetParameters(kNode.pkParameters.get())->AsLocation());
    if (!pOriginCity || !pDestinationCity) return;

    auto & originPlayer = GameCore::Context::Globals::GetPlayer(pOriginCity->GetOwner());
    auto & destinationPlayer = GameCore::Context::Globals::GetPlayer(pDestinationCity->GetOwner());
    const GameCore::ResourceTypes resource = GetParameters(kNode.pkParameters.get())->GetResource();
    GameCore::Trade::Manager::Edit().StartRoute(*pkUnit,
        pOriginCity->GetComponentID(), pDestinationCity->GetComponentID(), resource);

    int favor = destinationPlayer.GetTrade().GetAnyoneTradeToFavor();
    if (destinationPlayer.IsMinor()) {
        const GameCore::MinorCivBonusTypes bonus = destinationPlayer.GetMinorCivBonus();
        if (bonus != GameCore::MinorCivBonusTypes::NO_MINOR_CIV_BONUS) {
            favor += GameCore::Player::Congress::Get(originPlayer.GetID())
                .GetSendTradeRouteFavorByBonusType(destinationPlayer.GetMinorCivBonus());
        }
    }
    if (favor > 0) {
        GameCore::Player::Congress::Edit(pkUnit->GetOwner())
            .ChangeDiplomaticFavor(favor, GameCore::FavorChangeReason::UNKNOWN);
    }

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()),
        pkUnit->GetComponentID(), 0);
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x981a9186u, 0x68e80f6cu), pkUnit->GetComponentID());
    }
    kCallerData.bAction = true;
}

} // namespace GameCore::Unit::Operations::XP2
