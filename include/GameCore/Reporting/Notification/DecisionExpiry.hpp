#pragma once

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Simulation/PlayerDecisions.hpp"

#include <functional>
#include <optional>

namespace GameCore::Reporting::Notification { struct Instance; struct PromoteUnit; }
namespace GameCore::Congress { struct Manager; }
namespace GameCore::Game { struct Eras; }
namespace GameCore::Player { struct Governors; }
namespace GameCore::Game { struct GreatPeople; }
namespace Simulation::Influence { struct Player; }
namespace GameCore::Player { struct Influence; }
namespace Simulation::Influence { struct Recipient; }
namespace GameCore::Unit { struct Archaeology; }
namespace GameCore::Player { struct Religion; }
namespace GameCore::Game { struct Religion; }
namespace Simulation::World { struct Religion; struct Congress; }
namespace GameCore::Player { struct Espionage; }

namespace Simulation {
struct SpyDecisionUnit;

struct TargetCity {
    bool delayed_death;
    PlotCoord location;
};

// Borrow the components of the owner whose notifications are being refreshed.
// The spans follow native iteration order and may be empty.
struct DecisionSources {
    std::span<const GameCore::Unit::Archaeology> archaeology{};
    const GameCore::Game::Religion* religions = nullptr;
    const GameCore::Player::Religion* religion = nullptr;
    const World::Religion* faith = nullptr;
    const GameCore::Player::Espionage* espionage = nullptr;
    std::span<const SpyDecisionUnit> own_units{}, major_units{};
    const GameCore::Game::GreatPeople* people = nullptr;
    const GameCore::Game::Eras* eras = nullptr;
    const GameCore::Congress::Manager* congress = nullptr;
    const World::Congress* sessions = nullptr;
    const GameCore::Player::Influence* influence = nullptr;
    const Influence::Player* sender = nullptr;
    std::span<const Influence::Recipient> recipients{};
    const GameCore::Player::Governors* governors = nullptr;
    std::function<std::optional<TargetCity>(GameCore::Player::ComponentID)> city{};
};

namespace Decisions {

bool AcknowledgeEmergencyExpired(const PlayerDecisions&);
bool ChooseArtifactPlayerExpired(const PlayerDecisions&);
bool ChooseBeliefExpired(const PlayerDecisions&);
bool ChooseDragnetPriorityExpired(const PlayerDecisions&);
bool ChooseEscapeRouteExpired(const PlayerDecisions&);
bool ChoosePantheonExpired(const PlayerDecisions&);
bool ChooseReligionExpired(const PlayerDecisions&);
bool ClaimGreatPersonExpired(const PlayerDecisions&);
bool CongressInSessionExpired(const PlayerDecisions&);
bool CongressResultsExpired();
bool ConsiderCongressExpired(const PlayerDecisions&);
bool ConsiderDisloyalCityExpired(const PlayerDecisions&);
bool ForeignCityBecameFreeCityExpired(const GameCore::Reporting::Notification::Instance&, const PlayerDecisions&);
bool GiveInfluenceTokenExpired(const PlayerDecisions&);
bool GovernorIdleExpired(const PlayerDecisions&);
bool GovernorOpportunityExpired(const PlayerDecisions&);
bool GovernorPromotionExpired(const PlayerDecisions&);
bool PlayerDefeatedExpired(const GameCore::Reporting::Notification::Instance&);
bool PromoteUnitExpired(const GameCore::Reporting::Notification::PromoteUnit&);

} // namespace Decisions
} // namespace Simulation
