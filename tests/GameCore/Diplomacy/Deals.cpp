#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include <cassert>

int main() {
    using namespace GameCore;
    const PlayerTypes first{2}, second{7};
    Diplomacy::Deal::Instance deal;
    deal.SetIsDemand(true);
    int calls = 0;
    decltype(Game::Signals::OnDealEnacted) enacted(
        [&](PlayerTypes from, PlayerTypes to, const Diplomacy::Deal::Instance& observed) {
            assert(from == first && to == second);
            assert(&observed == &deal && observed.IsDemand());
            assert(observed.GetItemCount() == 0 && observed.IsExpired());
            ++calls;
        });
    enacted.Dispatch(first, second, deal);
    assert(calls == 1);
    deal.ClearItems();
    assert(!deal.IsDemand());

    const Player::CityID city(first, 25);
    assert(city == Player::CityID(first, 25));
    assert(!(city == Player::CityID(second, 25)));
    assert(!(city == Player::CityID(first, 26)));

    const FixedPointT<8> balance(3.75f);
    const int payment = balance.AsInt();
    assert(payment == 3);
    assert(balance + FixedPointT<8>(-payment) == FixedPointT<8>(0.75f));
}
