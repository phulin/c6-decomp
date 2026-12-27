#include "GameCore/Game/History/GovernmentEnactedMomentDispatcher.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.inl"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/GovernmentTierCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Game/History/GovernmentEnactedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5f90
bool GovernmentEnactedMomentDispatcher::Initialize() {
    GameCore::Definitions::GetGovernmentTierDefinitions();

    const auto tier1 = GameCore::Utilities::MakeHash("Tier1");
    const auto tier2 = GameCore::Utilities::MakeHash("Tier2");
    const auto tier3 = GameCore::Utilities::MakeHash("Tier3");
    const auto tier4 = GameCore::Utilities::MakeHash("Tier4");

    if (auto* game = GameCore::Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGovernmentEnacted,
               // Linux XP2 RVA 0x29ea130
               [tier1, self = this, tier2, tier3, tier4](const GameCore::Player::Instance* player,
                                                        GameCore::GovernmentTypes government) {
                   const auto* definition = GameCore::Definitions::GetGovernmentDefinitions().Find(
                       static_cast<unsigned int>(government));
                   if (!player || !definition) return;

                   const auto owner = player->GetID();
                   if (!definition->GetTier()) return;
                   const auto tier = GameCore::Utilities::MakeHash(definition->GetTier());

                   MomentTypes type;
                   if (tier == tier1) {
                       type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_1_FIRST_IN_WORLD;
                       if (self->HasMoment(type, PlayerTypes::NO_PLAYER)) {
                           if (self->HasMoment(type, owner)) return;
                           type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_1_FIRST;
                           if (self->HasMoment(type, owner)) return;
                       }
                   } else if (tier == tier2) {
                       type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_2_FIRST_IN_WORLD;
                       if (self->HasMoment(type, PlayerTypes::NO_PLAYER)) {
                           if (self->HasMoment(type, owner)) return;
                           type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_2_FIRST;
                           if (self->HasMoment(type, owner)) return;
                       }
                   } else if (tier == tier3) {
                       type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_3_FIRST_IN_WORLD;
                       if (self->HasMoment(type, PlayerTypes::NO_PLAYER)) {
                           if (self->HasMoment(type, owner)) return;
                           type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_3_FIRST;
                           if (self->HasMoment(type, owner)) return;
                       }
                   } else if (tier == tier4) {
                       type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_4_FIRST_IN_WORLD;
                       if (self->HasMoment(type, PlayerTypes::NO_PLAYER)) {
                           if (self->HasMoment(type, owner)) return;
                           type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_4_FIRST;
                           if (self->HasMoment(type, owner)) return;
                       }
                   } else {
                       return;
                   }
                   Moment moment(type, owner, GameCore::PlotCoord());
                   moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_GOVERNMENT,
                                       static_cast<int>(government));
                   self->HandleMoment(moment);
               });
    }
    return true;
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::GovernmentEnactedMomentDispatcher> autoregGovernmentEnactedMomentDispatcher;
}
