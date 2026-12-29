#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityBuiltMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/Game/History/CityBuiltMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3ef0
bool CityBuiltMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityBuilt,
               Message::Slot(this, &CityBuiltMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e3f60
void CityBuiltMomentDispatcher::OnSignal(const GameCore::City::Instance* city,
                                         bool transfer) {
    auto* game = Context::Globals::EditGame();
    if (!city || !game || transfer) return;

    const auto owner = city->GetOwner();
    auto* ownerPlayer = &Context::Globals::GetPlayer(owner);
    const int cityCount = ownerPlayer->GetCities().GetCount();
    int largestCityCount = 0;
    auto largestPlayer = GameCore::PlayerTypes::NO_PLAYER;
    const auto& aliveMajors = Context::Globals::GetPlayerManager().GetAliveMajors();
    for (const auto* player : aliveMajors) {
        if (!player || player->GetID() == ownerPlayer->GetID())
            continue;
        const int otherCityCount = player->GetCities().GetCount();
        if (otherCityCount > largestCityCount) {
            largestPlayer = player->GetID();
            largestCityCount = otherCityCount;
        }
    }

    if (largestPlayer != GameCore::PlayerTypes::NO_PLAYER &&
        cityCount - 3 >= largestCityCount &&
        !HasMoment(GameCore::MomentTypes::MOMENT_CITY_BUILT_BECAME_LARGEST_CIV_BY_MARGIN,
                   ownerPlayer->GetID())) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_BECAME_LARGEST_CIV_BY_MARGIN,
                      ownerPlayer->GetID(), city->GetLocation());
        moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                            static_cast<int>(largestPlayer));
        HandleMoment(moment);
    }

    const auto* center = city->GetPlot();
    const auto* map = Context::Globals::GetMap();
    if (!center || !map) return;

    int wonder = -1;
    // Linux XP2 RVA 0x29e8d70
    map->IterateNeighbors(center, 2, [&wonder](const GameCore::Map::Plot::Instance* plot) {
        if (plot && plot->IsNaturalWonder())
            wonder = static_cast<int>(plot->GetFeatureType());
    });
    if (wonder != -1 &&
        !HasMomentWithData(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_NATURAL_WONDER,
                           static_cast<GameCore::MomentDataTypes>(0x536178f1), wonder,
                           ownerPlayer->GetID())) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_NATURAL_WONDER,
                      ownerPlayer->GetID(), city->GetLocation());
        moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x536178f1), wonder);
        HandleMoment(moment);
    }

    GameCore::Player::CityID nearby;
    // Linux XP2 RVA 0x29e8e70
    map->IterateNeighbors(center, 5, [&nearby, owner](const GameCore::Map::Plot::Instance* plot) {
        if (!plot || !plot->IsCity()) return;
        const auto plotOwnerType = plot->GetOwner();
        if (plotOwnerType == owner) return;
        if (!Context::Globals::GetPlayer(owner)
                 .GetVisibility().IsRevealed(plot->GetLocation()))
            return;
        const auto& plotOwner = Context::Globals::GetPlayer(plot->GetOwner());
        if (!plotOwner.IsMajor() || !plotOwner.GetDiplomacy().HasMet(owner)) return;
        if (nearby.IsInvalid()) nearby = plot->GetCityAttributes().GetOwningCity();
    });
    if (nearby.IsValid()) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_OTHER_CIV_CITY,
                      ownerPlayer->GetID(), city->GetLocation());
        moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                            static_cast<int>(nearby.GetOwner()));
        moment.SetCityName(city->GetName());
        const auto* const other = GameCore::City::CManager::GetCity(nearby);
        if (other)
            moment.SetOtherCityName(other->GetName());
        HandleMoment(moment);
    }

    int river = -1;
    auto& rivers = GameCore::Map::River::Manager::Get();
    // Linux XP2 RVA 0x29e9020
    map->IterateNeighbors(center, 2, [&river, &rivers](const GameCore::Map::Plot::Instance* plot) {
        if (plot && rivers.CanBeFlooded(plot->GetIndex()))
            river = static_cast<int>(rivers.GetRiverForFloodplain(plot->GetIndex()));
    });
    if (river != -1 &&
        !HasMoment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_FLOODABLE_RIVER,
                   ownerPlayer->GetID())) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_FLOODABLE_RIVER,
                      ownerPlayer->GetID(), city->GetLocation());
        moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x26009007), river);
        moment.SetCityName(city->GetName());
        HandleMoment(moment);
    }

    int volcano = -1;
    auto& features = GameCore::Map::Feature::Manager::Get();
    // Linux XP2 RVA 0x29e9140
    map->IterateNeighbors(center, 2, [&volcano, &features](const GameCore::Map::Plot::Instance* plot) {
        if (plot && features.IsVolcano(plot->GetIndex()))
            volcano = static_cast<int>(features.GetVolcanoType(plot->GetIndex()));
    });
    if (volcano != -1 &&
        !HasMoment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_VOLCANO,
                   ownerPlayer->GetID())) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_VOLCANO,
                      ownerPlayer->GetID(), city->GetLocation());
        moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x49a17d1), volcano);
        moment.SetCityName(city->GetName());
        HandleMoment(moment);
    }

    const auto continent = center->GetContinentType();
    if (continent != GameCore::ContinentTypes::NO_CONTINENT &&
        ownerPlayer->GetCities().GetCount() >= 2) {
        const auto& cities = ownerPlayer->GetCities().GetList();
        bool bNewContinent = true;
        for (const auto& other : cities) {
            if (other.GetComponentID() != city->GetComponentID()) {
                const auto* otherPlot = other.GetPlot();
                if (otherPlot && otherPlot->GetContinentType() == continent) {
                    bNewContinent = false;
                    break;
                }
            }
        }
        if (bNewContinent) {
            Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEW_CONTINENT,
                          ownerPlayer->GetID(), center->GetLocation());
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xc345363f),
                                static_cast<int>(continent));
            HandleMoment(moment);
        }
    }

    if (center->GetTerrainType() == static_cast<GameCore::TerrainTypes>(6) ||
        center->GetTerrainType() == static_cast<GameCore::TerrainTypes>(7)) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_ON_DESERT,
                      ownerPlayer->GetID(), center->GetLocation());
        HandleMoment(moment);
    }
    if (center->GetTerrainType() == static_cast<GameCore::TerrainTypes>(12) ||
        center->GetTerrainType() == static_cast<GameCore::TerrainTypes>(13)) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_ON_SNOW,
                      ownerPlayer->GetID(), center->GetLocation());
        HandleMoment(moment);
    }
    if (center->GetTerrainType() == static_cast<GameCore::TerrainTypes>(9) ||
        center->GetTerrainType() == static_cast<GameCore::TerrainTypes>(10)) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_ON_TUNDRA,
                      ownerPlayer->GetID(), center->GetLocation());
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityBuiltMomentDispatcher> autoregCityBuiltMomentDispatcher;
}
