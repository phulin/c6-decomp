#include "GameCore/Game/History/ProjectCompletedMomentDispatcher.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Game/History/IHistoricMomentDispatcher.inl"
#include "au/GameCore/Game/History/ProjectCompletedMomentDispatcher.cpp.h"
#include <array>

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e69a0
bool ProjectCompletedMomentDispatcher::Initialize() {
    const auto& definitions = Definitions::GetProjectDefinitions();
    const std::array<ProjectTypes, 6> projects = {{
        static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_MANHATTAN_PROJECT")),
        static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_OPERATION_IVY")),
        static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_LAUNCH_EARTH_SATELLITE")),
        static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_LAUNCH_MOON_LANDING")),
        static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_LAUNCH_MARS_BASE")),
        static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_LAUNCH_EXOPLANET_EXPEDITION")),
    }};

    if (projects[0] != ProjectTypes::NO_PROJECT || projects[1] != ProjectTypes::NO_PROJECT ||
        projects[2] != ProjectTypes::NO_PROJECT || projects[3] != ProjectTypes::NO_PROJECT ||
        projects[4] != ProjectTypes::NO_PROJECT || projects[5] != ProjectTypes::NO_PROJECT) {
        if (auto* game = Context::Globals::EditGame()) {
            Listen(game->GetSignals().OnProjectAdvancedInCity,
                   // Linux XP2 RVA 0x29ead00
                   [projects, this](City::Instance* city, ProjectTypes project) {
                       if (projects[0] != project && projects[1] != project &&
                           projects[2] != project && projects[3] != project &&
                           projects[4] != project && projects[5] != project)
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
                           if (project == projects[2])
                               worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_SATELLITE_LAUNCH_FIRST_IN_WORLD;
                           else if (project == projects[3])
                               worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_MOON_LANDING_FIRST_IN_WORLD;
                           else if (project == projects[4])
                               worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_MARS_FIRST_IN_WORLD;
                           else if (project == projects[5])
                               worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_EXOPLANET_FIRST_IN_WORLD;

                           if (worldType != MomentTypes::NO_MOMENT) {
                               Moment moment(worldType, owner, PlotCoord());
                               moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PROJECT, static_cast<int>(project));
                               HandleMoment(moment);
                           }
                       }

                       if (!firstForOwner) return;
                       MomentTypes personalType = MomentTypes::NO_MOMENT;
                       if (project == projects[0])
                           personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_MANHATTEN;
                       else if (project == projects[1])
                           personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_OPERATION_IVY;
                       else if (project == projects[2] && !worldFirst)
                           personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_SATELLITE_LAUNCH;
                       else if (project == projects[3] && !worldFirst)
                           personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_MOON_LANDING;
                       else if (project == projects[4] && !worldFirst)
                           personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_MARS;
                       else if (project == projects[5] && !worldFirst)
                           personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_EXOPLANET;

                       if (personalType != MomentTypes::NO_MOMENT) {
                           Moment moment(personalType, owner, PlotCoord());
                           moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PROJECT,
                                               static_cast<int>(project));
                           HandleMoment(moment);
                       }
                   });
        }
    }
    return true;
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ProjectCompletedMomentDispatcher> autoregProjectCompletedMomentDispatcher;
}
