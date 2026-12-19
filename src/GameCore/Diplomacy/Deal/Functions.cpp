#include "GameCore/Diplomacy/Deal/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c75a60
void Test(Manager& deals, const Simulation::DealMessages::Requests& requests, std::int32_t local_player) {
    if (auto* deal = deals.GetWorkingDeal(Simulation::Deals::Direction::outgoing, local_player, 1)) {
        deal->ClearItems();
        if (auto* item = deal->AddItem(0x5eb0df7u)) {
            item->SetAmount(100);
        }
        requests.SendWorkingDeal(Simulation::DealMessages::Action::proposed, local_player, 1);
    }
}

} // namespace GameCore::Diplomacy::Deal
