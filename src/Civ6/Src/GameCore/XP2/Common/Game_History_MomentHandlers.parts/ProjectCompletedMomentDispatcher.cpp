#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ProjectCompletedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/IHistoricMomentDispatcher.inl"
#include "au/GameCore/Game/History/ProjectCompletedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e69a0
bool ProjectCompletedMomentDispatcher::Initialize() {
    const auto& definitions = Definitions::GetProjectDefinitions();
    const auto manhattan = static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_MANHATTAN_PROJECT"));
    const auto ivy = static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_OPERATION_IVY"));
    const auto satellite = static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_LAUNCH_EARTH_SATELLITE"));
    const auto moon = static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_LAUNCH_MOON_LANDING"));
    const auto mars = static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_LAUNCH_MARS_BASE"));
    const auto exoplanet = static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_LAUNCH_EXOPLANET_EXPEDITION"));

    // Linux XP2 RVA 0x29ead00
    auto handler = [manhattan, ivy, satellite, moon, mars, exoplanet, this](
        City::Instance* city, ProjectTypes project) {
        if (manhattan != project && ivy != project &&
            satellite != project && moon != project &&
            mars != project && exoplanet != project)
            return;

        const PlayerTypes owner = city->GetOwner();
        bool firstInWorld = true;
        bool firstForOwner = false;
        Player::Manager& playerManager = Player::Manager::GetInstance();
        const auto& players = playerManager.GetWasEverAlive();
        for (const auto& player : players) {
            const int count = player->GetStats().GetNumProjectsAdvanced(project);
            if (player->GetID() == owner)
                firstForOwner = count == 1;
            else if (count > 0)
                firstInWorld = false;
        }

        const bool worldFirst = firstForOwner && firstInWorld;
        if (worldFirst) {
            MomentTypes worldType = MomentTypes::NO_MOMENT;
            if (project == satellite)
                worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_SATELLITE_LAUNCH_FIRST_IN_WORLD;
            else if (project == moon)
                worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_MOON_LANDING_FIRST_IN_WORLD;
            else if (project == mars)
                worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_MARS_FIRST_IN_WORLD;
            else if (project == exoplanet)
                worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_EXOPLANET_FIRST_IN_WORLD;

            if (worldType != MomentTypes::NO_MOMENT) {
                Moment moment(worldType, owner, PlotCoord());
                moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PROJECT, static_cast<int>(project));
                HandleMoment(moment);
            }
        }

        if (!firstForOwner) return;
        MomentTypes personalType = MomentTypes::NO_MOMENT;
        if (project == manhattan)
            personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_MANHATTEN;
        else if (project == ivy)
            personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_OPERATION_IVY;
        else if (project == satellite && !worldFirst)
            personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_SATELLITE_LAUNCH;
        else if (project == moon && !worldFirst)
            personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_MOON_LANDING;
        else if (project == mars && !worldFirst)
            personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_MARS;
        else if (project == exoplanet && !worldFirst)
            personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_EXOPLANET;

        if (personalType != MomentTypes::NO_MOMENT) {
            Moment moment(personalType, owner, PlotCoord());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PROJECT,
                                static_cast<int>(project));
            HandleMoment(moment);
        }
    };
    if (manhattan != ProjectTypes::NO_PROJECT || ivy != ProjectTypes::NO_PROJECT ||
        satellite != ProjectTypes::NO_PROJECT || moon != ProjectTypes::NO_PROJECT ||
        mars != ProjectTypes::NO_PROJECT || exoplanet != ProjectTypes::NO_PROJECT) {
        if (auto* game = Context::Globals::EditGame()) {
            Listen(game->GetSignals().OnProjectAdvancedInCity, handler);
        }
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ProjectCompletedMomentDispatcher> autoregProjectCompletedMomentDispatcher;
}
