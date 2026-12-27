#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Game/History/CoastalFloodMitigated.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/CityID.hpp"
#include "String/BasicT.inl"
#include "au/GameCore/Game/History/CoastalFloodMitigated.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5410
bool CoastalFloodMitigated::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCoastalFloodMitigated,
               Message::Slot(this, &CoastalFloodMitigated::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5480
void CoastalFloodMitigated::OnSignal(GameCore::Player::CityID kMitigatingCity,
                                     GameCore::CoastalLowlandTypes eCoastalLowland) {
    if (!kMitigatingCity.IsValid() ||
        eCoastalLowland == GameCore::CoastalLowlandTypes::NO_COASTAL_LOWLAND) {
        return;
    }

    const auto* city = GameCore::City::CManager::GetCity(kMitigatingCity);
    if (!city) return;

    const auto owner = city->GetOwner();
    const auto type = GameCore::MomentTypes::MOMENT_MITIGATED_COASTAL_FLOOD;
    if (HasMoment(type, owner)) return;

    Moment moment(type, city->GetOwner(), city->GetLocation());
    moment.SetCityName(city->GetName());
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CoastalFloodMitigated> autoregCoastalFloodMitigated;
}
