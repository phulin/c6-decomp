#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GovernorPromotedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::GovernorPromotedMomentDispatcher> autoregGovernorPromotedMomentDispatcher;
}
