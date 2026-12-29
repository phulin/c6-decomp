#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.hpp"
#include "Reconstruction/inc/GameCore/Diplomacy/Session/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include <cassert>

int main() {
    using GameCore::PlayerTypes;
    using namespace GameCore::Diplomacy;
    const auto a = static_cast<PlayerTypes>(2);
    const auto b = static_cast<PlayerTypes>(6);
    const auto id = Session::MakeID(a, b);
    assert(id == 0x20006u && id == Session::MakeID(b, a));
    assert(Session::GetPlayer1FromID(id) == b);
    assert(Session::GetPlayer2FromID(id) == a);
    assert(Session::MakeID(a, a) == 0x20002u);
    assert(Session::MakeID(PlayerTypes::NO_PLAYER, a) == 0xffff0002u);
    AI::AiStateInformation state;
    assert(state.iStatementReasonHash == AI::AiReasonTypes::Type::NO_REASON);
    assert(state.iModifierHash == ~0u && state.eModifierTarget == PlayerTypes::NO_PLAYER);
    PendingAction action(0x80000001u, a, b);
    assert(action.GetType() == 0x80000001u);
    assert(action.GetFromPlayer() == a && action.GetToPlayer() == b);
    Deal::PendingDeal pending(b, a);
    assert(pending.GetFromPlayer() == b && pending.GetToPlayer() == a);
    assert(Deal::Item::Gold::TranslateValueType(17, ~0u) == ~0u);

    Deal::Instance deal;
    assert(deal.GetID() == 0 && deal.GetItemCount() == 0);
    assert(deal.GetPlayer1() == PlayerTypes::NO_PLAYER && deal.GetPlayer2() == PlayerTypes::NO_PLAYER);
    assert(deal.IsExpired() && !deal.HasUnacceptableItems());
    assert(!deal.GetItemByID(1) && !deal.EditItemByID(1));
    assert(!deal.GetItemParent(nullptr) && !deal.EditItemParent(nullptr));
    assert(!deal.IsGift() && !deal.IsDemand());
    deal.SetIsGift(true);
    deal.SetIsDemand(true);
    assert(deal.IsGift() && deal.IsDemand());
    deal.ClearItems();
    assert(!deal.IsGift() && !deal.IsDemand());

    Session::Instance session;
    session.SetFromPlayer(a);
    session.SetToPlayer(b);
    assert(session.GetFromPlayer() == a && session.GetToPlayer() == b);
    assert(!session.HasQueuedStatements() && !session.GetResponseStatement(a));
    for (auto direction : {INCOMING, OUTGOING, ANY_DIRECTION}) {
        assert(session.GetStatementCount(a, direction) == 0);
        assert(session.GetPendingStatementCount(a, direction) == 0);
        assert(session.GetQueuedStatementCount(a, direction) == 0);
        assert(!session.HasPendingStatement(a, direction));
        assert(!session.HasQueuedStatement(a, direction));
        assert(!session.RemoveNextPendingStatement(a, b, direction));
    }
}
