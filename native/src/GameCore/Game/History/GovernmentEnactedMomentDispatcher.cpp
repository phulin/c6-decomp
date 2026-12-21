#include "GameCore/Game/History/GovernmentEnactedMomentDispatcher.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.inl"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/GovernmentTierCollection.hpp"
#include "GameCore/Definitions/GetGovernmentDefinitions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Definitions {
const GameCore::Definition::GovernmentTierCollection& GetGovernmentTierDefinitions();
}

namespace GameCore::Utilities {
unsigned int MakeHash(const char* name);
}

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

                   GameCore::MomentTypes type;
                   if (tier == tier1) {
                       type = GameCore::MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_1_FIRST_IN_WORLD;
                       if (self->HasMoment(type, static_cast<GameCore::PlayerTypes>(-1))) {
                           if (self->HasMoment(type, owner)) return;
                           type = GameCore::MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_1_FIRST;
                           if (self->HasMoment(GameCore::MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_1_FIRST, owner)) return;
                       }
                   } else if (tier == tier2) {
                       type = GameCore::MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_2_FIRST_IN_WORLD;
                       if (self->HasMoment(type, static_cast<GameCore::PlayerTypes>(-1))) {
                           if (self->HasMoment(type, owner)) return;
                           type = GameCore::MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_2_FIRST;
                           if (self->HasMoment(GameCore::MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_2_FIRST, owner)) return;
                       }
                   } else if (tier == tier3) {
                       type = GameCore::MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_3_FIRST_IN_WORLD;
                       if (self->HasMoment(type, static_cast<GameCore::PlayerTypes>(-1))) {
                           if (self->HasMoment(type, owner)) return;
                           type = GameCore::MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_3_FIRST;
                           if (self->HasMoment(GameCore::MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_3_FIRST, owner)) return;
                       }
                   } else if (tier == tier4) {
                       type = GameCore::MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_4_FIRST_IN_WORLD;
                       if (self->HasMoment(type, static_cast<GameCore::PlayerTypes>(-1))) {
                           if (self->HasMoment(type, owner)) return;
                           type = GameCore::MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_4_FIRST;
                           if (self->HasMoment(GameCore::MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_4_FIRST, owner)) return;
                       }
                   } else {
                       return;
                   }
                   GameCore::Game::History::Moment moment(type, owner, GameCore::PlotCoord());
                   moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_GOVERNMENT,
                                       static_cast<int>(government));
                   self->HandleMoment(moment);
               });
    }
    return true;
}

} // namespace GameCore::Game::History
