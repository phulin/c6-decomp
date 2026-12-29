#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitTourismBombMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/Game/History/UnitTourismBombMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7f90
bool UnitTourismBombMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitTourismBomb,
               Message::Slot(this, &UnitTourismBombMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e8000
void UnitTourismBombMomentDispatcher::OnSignal(const GameCore::Unit::Instance* pkUnit,
                                               const GameCore::PlotCoord& kLocation,
                                               int,
                                               GameCore::RockBandResultTypes) {
    if (!pkUnit || !kLocation.IsValid()) return;

    auto type = GameCore::MomentTypes::MOMENT_UNIT_TOURISM_BOMB_FIRST_IN_WORLD;
    if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
        if (HasMoment(type, pkUnit->GetOwner())) return;
        type = GameCore::MomentTypes::MOMENT_UNIT_TOURISM_BOMB;
        if (HasMoment(type, pkUnit->GetOwner())) return;
    }

    const auto player = pkUnit->GetOwner();
    Moment moment(type, player, kLocation);
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_UNIT,
                        static_cast<int>(pkUnit->GetType()));

    if (const auto* map = GameCore::Context::Globals::GetMap()) {
        if (const auto* plot = map->GetPlot(kLocation)) {
            const auto& owningCity = plot->GetCityAttributes().GetOwningCity();
            if (owningCity.IsValid()) {
                if (const auto* city = GameCore::City::CManager::GetCity(owningCity)) {
                    GameCore::LocalizationString cityName(city->GetName());
                    moment.SetCityName(cityName);
                }
            }
        }
    }

    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitTourismBombMomentDispatcher> autoregUnitTourismBombMomentDispatcher;
}
