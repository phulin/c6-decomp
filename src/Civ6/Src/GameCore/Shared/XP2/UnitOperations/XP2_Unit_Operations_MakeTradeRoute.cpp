#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP2/MakeTradeRoute.cpp.h"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc6900
void MakeTradeRoute::Register() {
    Manager::Edit().Register(Create());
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
