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
#include "GameCore/Game/History/IHistoricMomentDispatcher.inl"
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
                       const ProjectTypes completedProject = project;
                       const auto& players = Player::Manager::GetInstance().GetWasEverAlive();
                       auto player = players.begin();
                       const auto end = players.end();
                       bool firstForOwner = false, firstInWorld = true;
                       if (player != end) {
                           do {
                               const int count = player[0]->GetStats().GetNumProjectsAdvanced(completedProject);
                               const PlayerTypes id = player[0]->GetID();
                               if (id == owner)
                                   firstForOwner = count == 1;
                               else if (count > 0)
                                   firstInWorld = false;
                               ++player;
                           } while (player != end);
                       }

                       if (firstForOwner & firstInWorld) {
                           MomentTypes worldType;
                           if (completedProject == projects[2])
                               worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_SATELLITE_LAUNCH_FIRST_IN_WORLD;
                           else if (completedProject == projects[3])
                               worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_MOON_LANDING_FIRST_IN_WORLD;
                           else if (completedProject == projects[4])
                               worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_MARS_FIRST_IN_WORLD;
                           else if (completedProject == projects[5])
                               worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_EXOPLANET_FIRST_IN_WORLD;
                           else
                               goto personal;

                           Moment moment(worldType, owner, PlotCoord());
                           moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PROJECT,
                                               static_cast<int>(completedProject));
                           HandleMoment(moment);
                       }

personal:
                       if (!firstForOwner) return;
                       MomentTypes personalType = MomentTypes::NO_MOMENT;
                       if (completedProject == projects[0])
                           personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_MANHATTEN;
                       else if (completedProject == projects[1])
                           personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_OPERATION_IVY;
                       else if (!firstInWorld) {
                           if (completedProject == projects[2])
                               personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_SATELLITE_LAUNCH;
                           else if (completedProject == projects[3])
                               personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_MOON_LANDING;
                           else if (completedProject == projects[4])
                               personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_MARS;
                           else if (completedProject == projects[5])
                               personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_EXOPLANET;
                       }

                       if (personalType != MomentTypes::NO_MOMENT) {
                           Moment moment(personalType, owner, PlotCoord());
                           moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PROJECT,
                                               static_cast<int>(completedProject));
                           HandleMoment(moment);
                       }
                   });
        }
    }
    return true;
}

} // namespace GameCore::Game::History
