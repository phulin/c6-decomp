#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GovernmentEnactedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/IHistoricMomentDispatcher.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Game/History/GovernmentEnactedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5f90
bool GovernmentEnactedMomentDispatcher::Initialize() {
    GameCore::Definitions::GetGovernmentTierDefinitions();

    const auto tier1 = GameCore::Utilities::MakeHash("Tier1");
    const auto tier2 = GameCore::Utilities::MakeHash("Tier2");
    const auto tier3 = GameCore::Utilities::MakeHash("Tier3");
    const auto tier4 = GameCore::Utilities::MakeHash("Tier4");

    // Linux XP2 RVA 0x29ea130
    auto handler = [tier1, self = this, tier2, tier3, tier4](const GameCore::Player::Instance* player,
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
    };
    if (auto* game = GameCore::Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGovernmentEnacted, handler);
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::GovernmentEnactedMomentDispatcher> autoregGovernmentEnactedMomentDispatcher;
}
