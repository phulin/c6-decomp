#pragma once

#include "Simulation/Diplomacy/Types.hpp"

#include <functional>
#include <map>
#include <optional>

namespace GameCore::Diplomacy::Statement { struct Instance; }
namespace GameCore::Diplomacy::Session { struct Instance; }
namespace GameCore::Diplomacy { struct Manager; }
namespace GameCore::Map::Player::Visibility { struct Manager; }
namespace GameCore::Player { struct Diplomacy; }
namespace GameCore::Map { struct IInstance; }

namespace Simulation::Diplomacy {

struct ActionValue;
struct Fields;

// Bind this to Manager::meetings for first-contact gameplay. Capital lookup
// returns a plot index or no city. Other statement and action handlers stay
// with the caller, including the result of any other statement type.
struct MeetingEffects {
    const GameCore::Map::IInstance& map;
    GameCore::Map::Player::Visibility::Manager& visibility;
    std::map<Int, GameCore::Player::Diplomacy*> players;
    std::function<std::optional<Int>(Int)> capital;
    std::function<void(Id, const Fields&)> report{};
    std::function<void(const GameCore::Diplomacy::Statement::Instance&)> other_result{};

    void ProcessMeeting(const GameCore::Diplomacy::Statement::Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&) const;
    void ProcessResult(const Simulation::Diplomacy::ActionValue&) const;
    void ProcessMeetingResult(const GameCore::Diplomacy::Statement::Instance&) const;
    void SendResultAction(const GameCore::Diplomacy::Statement::Instance&, GameCore::Diplomacy::Manager&) const;
};

} // namespace Simulation::Diplomacy
