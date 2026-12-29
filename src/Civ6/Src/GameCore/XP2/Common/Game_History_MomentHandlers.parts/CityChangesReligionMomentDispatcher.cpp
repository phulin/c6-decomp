#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityChangesReligionMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/IHistoricMomentDispatcher.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/Game/History/CityChangesReligionMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e48a0
bool CityChangesReligionMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityChangesReligion,
               Message::Slot(this, &CityChangesReligionMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e4910
void CityChangesReligionMomentDispatcher::OnSignal(
    const GameCore::City::Instance * pkCity,
    GameCore::ReligionTypes eOldReligion,
    GameCore::ReligionTypes eNewReligion) {
    auto * game = GameCore::Context::Globals::EditGame();
    if (pkCity && eNewReligion != eOldReligion &&
        eNewReligion != GameCore::ReligionTypes::NO_RELIGION && game) {
        const auto & religion = GameCore::Game::Religion::Get();
        const auto * newReligion = religion.GetReligion(eNewReligion);
        if (!newReligion) return;

        const auto founder = newReligion->m_eFounder;
        if (founder == GameCore::PlayerTypes::NO_PLAYER) return;

        auto & founderPlayer = GameCore::Context::Globals::GetPlayer(founder);

        {
            auto & ownerPlayer = GameCore::Context::Globals::GetPlayer(pkCity->GetOwner());
            if (founderPlayer.GetDiplomacy().IsAtWarWith(pkCity->GetOwner()) &&
                !ownerPlayer.IsFreeCities()) {
                const auto momentType = static_cast<GameCore::MomentTypes>(0x3590dca3);
                if (!HasMomentWithActionPlot(momentType, pkCity->GetLocation(), founder)) {
                    GameCore::Game::History::Moment moment(momentType, founder, pkCity->GetLocation());
                    moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x971e8b56),
                                        static_cast<int>(eNewReligion));
                    moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa6fe45c4),
                                        static_cast<int>(pkCity->GetOwner()));
                    HandleMoment(moment);
                }
            }
        }

        const auto otherHolyCityType = static_cast<GameCore::MomentTypes>(0x3c7d7917);
        for (const auto & otherReligion : religion.GetReligions()) {
            if (otherReligion.m_eReligion == eNewReligion) continue;
            if (!(otherReligion.m_kHolyCityCoord == pkCity->GetLocation())) continue;
            const auto oldReligion = otherReligion.m_eReligion;
            if (!HasMomentWithData(otherHolyCityType,
                                   static_cast<GameCore::MomentDataTypes>(0xc49926ac),
                                   static_cast<int>(oldReligion), founder)) {
                GameCore::Game::History::Moment moment(otherHolyCityType, founder, pkCity->GetLocation());
                moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x971e8b56),
                                    static_cast<int>(eNewReligion));
                moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xc49926ac),
                                    static_cast<int>(oldReligion));
                HandleMoment(moment);
                break;
            }
        }
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityChangesReligionMomentDispatcher> autoregCityChangesReligionMomentDispatcher;
}
