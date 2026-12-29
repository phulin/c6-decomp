#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Serializer.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "au/GameCore/WorldBuilder/Map/Serializer.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d66480
bool Serializer::ReadRequiredConfiguration(
    GameCore::WorldBuilder::IDatabasePtr pkDatabase,
    GameCore::Configuration::Game::Instance& kConfig) {
    return ReadMapConfiguration(pkDatabase, kConfig);
}

// Linux XP2 RVA 0x2d66400
bool Serializer::Read(IDatabasePtr pkDatabase) {
    auto* map = Context::Globals::EditMap();
    const bool result = ReadMap(pkDatabase, map);
    ReadPlots(pkDatabase, map);
    ReadStartPositions(pkDatabase, map);
    if (result) {
        GameCore::Map::River::Manager::Edit().OnPostWorldBuilderMapLoad();
        map->GetTerrainBuilder().AnalyzeChokepoints();
        map->GetCityPlots().RestoreValidDomainData();
    }
    return result;
}

// Linux XP2 RVA 0x2d66490
void Serializer::ReadCityOwnership(IDatabasePtr pkDatabase) {
    auto* map = Context::Globals::EditMap();
    Database::QueryPtr pQuery(pkDatabase->Query("SELECT ID, CityOwner, CityWorking from PlotOwners", -1));
    if (pQuery) {
        while (pQuery->Step()) {
            const int index = pQuery->GetInt(0);
            auto* plot = map->EditPlot(index);
            if (!plot) continue;
            const auto owner = map->GetCities().GetCity(pQuery->GetInt(1));
            if (owner.IsValid() && owner.GetPlayer() == plot->GetOwner())
                map->GetCityPlots().SetPurchasedByCity(plot->GetLocation(), owner.GetPlayer(), owner.GetID());
            const auto working = map->GetCities().GetCity(pQuery->GetInt(2));
            if (working.IsValid() && working.GetPlayer() == owner.GetPlayer())
                plot->EditCityAttributes().SetWorkingCity(working.GetID());
        }
    }
}

// Linux XP2 RVA 0x2d66650
void Serializer::ReadCityDependentAttributes(IDatabasePtr pkDatabase) {
    const auto* config = Context::Globals::GetConfiguration();
    auto* map = Context::Globals::EditMap();
    const auto* keys = config->GetGameValues().GetManager();
    const bool noBarbarians = config->GetGameValues().GetVariant(keys->CreateKey("GAME_NO_BARBARIANS"));
    const bool noGoodyHuts = config->GetGameValues().GetVariant(keys->CreateKey("GAME_NO_GOODY_HUTS"));
    const auto barbarianCamp = static_cast<ImprovementTypes>(Utilities::MakeHash("IMPROVEMENT_BARBARIAN_CAMP"));
    const auto goodyHut = static_cast<ImprovementTypes>(Utilities::MakeHash("IMPROVEMENT_GOODY_HUT"));
    {
        Database::QueryPtr pQuery(
            pkDatabase->Query("SELECT ID, ImprovementType, ImprovementOwner from PlotImprovements", -1));
        if (pQuery) {
            auto& improvements = map->GetImprovementBuilder();
            while (pQuery->Step()) {
                const int index = pQuery->GetInt(0);
                auto* plot = map->EditPlot(index);
                if (!plot) continue;
                const char* typeName = pQuery->GetText(1);
                const auto hash = static_cast<ImprovementTypes>(Utilities::MakeHash(typeName));
                const bool blockedCamp = noBarbarians && hash == barbarianCamp;
                if (noGoodyHuts && hash == goodyHut) continue;
                if (hash == ImprovementTypes(0) || blockedCamp) continue;
                const ImprovementTypes type = Types::GetIndex(hash);
                if (type == ImprovementTypes(-1)) continue;
                const int owner = pQuery->GetInt(2);
                PlayerTypes player;
                if (owner != -1) player = Player::Serializer::SerializedIDToPlayerID(owner);
                else player = PlayerTypes(-1);
                improvements.SetImprovementType(plot, type, player, DirectionTypes(-1), false);
            }
        }
    }
    {
        Database::QueryPtr pQuery(
            pkDatabase->Query("SELECT ID, RouteType, RouteEra, IsRoutePillaged from PlotRoutes", -1));
        if (pQuery) {
            auto& routes = map->GetRouteBuilder();
            while (pQuery->Step()) {
                const int index = pQuery->GetInt(0);
                auto* plot = map->EditPlot(index);
                if (!plot) continue;
                routes.SetRouteType(plot,
                                    Types::GetIndex(static_cast<RouteTypes>(Utilities::MakeHash(pQuery->GetText(1)))),
                                    PlayerTypes(-1));
                int i = 2;
                const EraTypes era = Types::GetIndex(static_cast<EraTypes>(Utilities::MakeHash(pQuery->GetText(i++))));
                static_cast<void>(era);
                routes.SetRoutePillaged(plot, pQuery->GetBool(3));
            }
        }
    }
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d663a0
bool Serializer::Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    auto& instance = GameCore::WorldBuilder::Manager::GetInstance();
    auto* map = GameCore::Context::Globals::GetMap();
    GameCore::WorldBuilder::Map::WriteMap(pkDatabase, map);
    GameCore::WorldBuilder::Map::WritePlots(pkDatabase, map);
    if (instance.IsAdvancedMode()) return GameCore::WorldBuilder::Map::WriteStartPositions(pkDatabase, map);
    return true;
}

} // namespace GameCore::WorldBuilder::Map
