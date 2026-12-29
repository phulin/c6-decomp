#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ImprovementConstructedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/IHistoricMomentDispatcher.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/Game/History/ImprovementConstructedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6550
bool ImprovementConstructedMomentDispatcher::Initialize() {
    const int beach_resort = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_BEACH_RESORT");
    const int mountain_tunnel = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_MOUNTAIN_TUNNEL");
    const int geothermal_plant = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_GEOTHERMAL_PLANT");
    const int solar_farm = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_SOLAR_FARM");
    const int wind_farm = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_WIND_FARM");
    const int offshore_wind_farm = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_OFFSHORE_WIND_FARM");
    const int industry = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_INDUSTRY");
    const int corporation = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_CORPORATION");

    // Linux XP2 RVA 0x29ea460
    auto handler = [this, beach_resort, mountain_tunnel, geothermal_plant, solar_farm,
                    wind_farm, offshore_wind_farm, industry, corporation](
        Map::Plot::Instance* plot, const ImprovementInitializationParameters& params) {
        if (!plot) return;
        const int type = static_cast<int>(params.m_eType);
        if (type == -1) return;

        const auto* improvement = Definitions::GetImprovementDefinitions().At(
            static_cast<unsigned int>(type));
        if (!improvement) return;

        const PlayerTypes owner = plot->GetImprovementOwner();
        if (owner == static_cast<PlayerTypes>(-1) || params.m_bFromCityTransfer) return;

        if (improvement->GetTraitReference()) {
            const auto& player = Context::Globals::GetPlayer(owner);
            const auto civilization_type = player.GetConfiguration().GetCivilizationTypeID();
            const auto* civilization = Definitions::GetCivilizationDefinitions().Find(
                static_cast<unsigned int>(civilization_type));
            const auto leader_type = player.GetConfiguration().GetLeaderTypeID();
            const auto* leader = Definitions::GetLeaderDefinitions().Find(
                static_cast<unsigned int>(leader_type));
            if (civilization && leader &&
                (civilization->GetTraitCollection().Contains(improvement->GetTraitReference()) ||
                 leader->GetTraitCollection().Contains(improvement->GetTraitReference())) &&
                !HasMomentWithData(static_cast<MomentTypes>(0x72f5bd20), static_cast<MomentDataTypes>(0x52ab403e),
                                   type, owner)) {
                Moment moment(static_cast<MomentTypes>(0x72f5bd20), owner, plot->GetLocation());
                moment.SetExtraData(static_cast<MomentDataTypes>(0x52ab403e), type);
                HandleMoment(moment);
            }
        }

        const auto& features = Map::Feature::Manager::Get();
        const auto& yields = Definitions::GetYieldDefinitions();
        auto yield = yields.begin();
        const auto yield_end = yields.end();
        while (yield != yield_end) {
            const auto* yield_definition = *yield;
            if (yield_definition) {
                const auto yield_type = yield_definition->GetCollectionIndex();
                const auto plot_index = plot->GetIndex();
                if (features.GetPlotYield(plot_index, static_cast<YieldTypes>(static_cast<int>(yield_type))) > 0) {
                    if (!HasMoment(static_cast<MomentTypes>(0xd2b63f0d), owner)) {
                        const Player::CityID owning_city = plot->GetCityAttributes().GetOwningCity();
                        if (const auto* city = City::CManager::GetCity(owning_city)) {
                            Moment moment(static_cast<MomentTypes>(0xd2b63f0d), owner, plot->GetLocation());
                            moment.SetExtraData(static_cast<MomentDataTypes>(0x52ab403e), type);
                            moment.SetCityName(city->GetName());
                            HandleMoment(moment);
                        }
                    }
                    break;
                }
            }
            ++yield;
        }

        if (type == beach_resort) {
            MomentTypes moment_type = static_cast<MomentTypes>(0xd9ebdae2);
            if (HasMoment(moment_type, static_cast<PlayerTypes>(-1))) {
                if (HasMoment(moment_type, owner) ||
                    HasMoment(static_cast<MomentTypes>(0x8e32c7f4), owner)) return;
                moment_type = static_cast<MomentTypes>(0x8e32c7f4);
            }
            Moment moment(moment_type, owner, plot->GetLocation());
            moment.SetExtraData(static_cast<MomentDataTypes>(0x52ab403e), type);
            const Player::CityID owning_city = plot->GetCityAttributes().GetOwningCity();
            const auto* city = City::CManager::GetCity(owning_city);
            if (city)
                moment.SetCityName(city->GetName());
            HandleMoment(moment);
            return;
        } else if (type == mountain_tunnel) {
            MomentTypes moment_type = static_cast<MomentTypes>(0xe43edfed);
            if (HasMoment(moment_type, static_cast<PlayerTypes>(-1))) {
                if (HasMoment(moment_type, owner) ||
                    HasMoment(static_cast<MomentTypes>(0xeb9d972e), owner)) return;
                moment_type = static_cast<MomentTypes>(0xeb9d972e);
            }
            Moment moment(moment_type, owner, plot->GetLocation());
            moment.SetExtraData(static_cast<MomentDataTypes>(0x52ab403e), type);
            HandleMoment(moment);
            return;
        } else if (type == geothermal_plant || type == solar_farm ||
                   type == wind_farm || type == offshore_wind_farm) {
            MomentTypes moment_type = static_cast<MomentTypes>(0xa23b6cb2);
            if (HasMoment(moment_type, static_cast<PlayerTypes>(-1))) {
                if (HasMoment(moment_type, owner) ||
                    HasMoment(static_cast<MomentTypes>(0x5a4512e7), owner)) return;
                moment_type = static_cast<MomentTypes>(0x5a4512e7);
            }
            Moment moment(moment_type, owner, plot->GetLocation());
            moment.SetExtraData(static_cast<MomentDataTypes>(0x52ab403e), type);
            const Player::CityID owning_city = plot->GetCityAttributes().GetOwningCity();
            const auto* city = City::CManager::GetCity(owning_city);
            if (city)
                moment.SetCityName(city->GetName());
            HandleMoment(moment);
            return;
        } else if (type == industry) {
            MomentTypes moment_type = static_cast<MomentTypes>(0xc0690881);
            if (HasMoment(moment_type, static_cast<PlayerTypes>(-1))) {
                if (HasMoment(moment_type, owner) ||
                    HasMoment(static_cast<MomentTypes>(0x9463a5fd), owner)) return;
                moment_type = static_cast<MomentTypes>(0x9463a5fd);
            }
            Moment moment(moment_type, owner, plot->GetLocation());
            const ResourceTypes resource_type = plot->GetResourceType();
            if (resource_type != static_cast<ResourceTypes>(-1))
                moment.SetExtraData(static_cast<MomentDataTypes>(0x3bda8bb9), static_cast<int>(resource_type));
            const Player::CityID owning_city = plot->GetCityAttributes().GetOwningCity();
            const auto* city = City::CManager::GetCity(owning_city);
            if (city)
                moment.SetCityName(city->GetName());
            HandleMoment(moment);
            return;
        } else if (type == corporation) {
            MomentTypes moment_type = static_cast<MomentTypes>(0x8cfaa979);
            if (HasMoment(moment_type, static_cast<PlayerTypes>(-1))) {
                if (HasMoment(moment_type, owner) ||
                    HasMoment(static_cast<MomentTypes>(0x1a433746), owner)) return;
                moment_type = static_cast<MomentTypes>(0x1a433746);
            }
            Moment moment(moment_type, owner, plot->GetLocation());
            const ResourceTypes resource_type = plot->GetResourceType();
            if (resource_type != static_cast<ResourceTypes>(-1))
                moment.SetExtraData(static_cast<MomentDataTypes>(0x3bda8bb9), static_cast<int>(resource_type));
            const Player::CityID owning_city = plot->GetCityAttributes().GetOwningCity();
            if (const auto* city = City::CManager::GetCity(owning_city))
                moment.SetCityName(city->GetName());
            HandleMoment(moment);
            return;
        } else {
            return;
        }
    };
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnImprovementConstructed, handler);
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ImprovementConstructedMomentDispatcher> autoregImprovementConstructedMomentDispatcher;
}
