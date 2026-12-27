#include "GameCore/Game/History/GovernorPromotedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorCannotAssign.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Game/History/GovernorPromotedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6100
bool GovernorPromotedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGovernorPromoted,
               Message::Slot(this, &GovernorPromotedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e6170
void GovernorPromotedMomentDispatcher::OnSignal(const Governor::Instance* governor,
                                                GovernorPromotionTypes promotion) {
    if (!governor) return;
    const auto& currentGovernor = *governor;

    const auto governorType = currentGovernor.GetType();
    const auto* governorDefinition = Definitions::GetGovernorDefinitions().Find(static_cast<uint>(governorType));
    if (!governorDefinition) return;

    const auto& restrictions = Definitions::GetGovernorCannotAssignDefinitions();
    for (const auto* restriction : restrictions) {
        if (restriction &&
            restriction->GetGovernorTypeHash() == governorDefinition->GetGovernorTypeHash() &&
            restriction->IsCannotAssign()) {
            return;
        }
    }

    const auto& promotions = Definitions::GetGovernorPromotionDefinitions();
    auto promotionIterator = promotions.begin();
    const auto promotionEnd = promotions.end();
    if (promotionIterator != promotionEnd) {
        do {
            const auto& eligibleGovernors = (*promotionIterator)->GetGovernorCollection();
            auto eligibleGovernor = eligibleGovernors.begin();
            const auto eligibleGovernorEnd = eligibleGovernors.end();
            if (eligibleGovernor != eligibleGovernorEnd) {
                do {
                    if (static_cast<uint>(governorType) == (*eligibleGovernor)->GetCollectionIndex() &&
                        !currentGovernor.HasPromotion(static_cast<GovernorPromotionTypes>(
                            (*promotionIterator)->GetCollectionIndex()))) {
                        return;
                    }
                } while (++eligibleGovernor != eligibleGovernorEnd);
            }
        } while (++promotionIterator != promotionEnd);
    }

    const auto player = currentGovernor.GetOwner();
    constexpr MomentTypes momentType = MomentTypes::MOMENT_GOVERNOR_FULLY_PROMOTED_FIRST;
    if (HasMoment(momentType, player)) return;

    Moment moment(momentType, player, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_GOVERNOR, static_cast<int>(governorType));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::GovernorPromotedMomentDispatcher> autoregGovernorPromotedMomentDispatcher;
}
