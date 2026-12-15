#pragma once

#include <cstdint>
#include <functional>
#include <span>

namespace GameCore::Boost { struct Manager; }
namespace GameCore::Game { struct Signals; }
namespace GameCore::Player { struct Techs; }
namespace Simulation::ResourceReveal { struct Resources; }

namespace Simulation::Research {

using TechId = std::int32_t;

enum class Report : std::uint32_t {
    science_changed = 0xdca96e74,
    queue_changed = 0x4378a305,
    progress_changed = 0x48062f97,
    completed = 0xf621c5ac,
    completed_notification = 0x715a6581,
    choose_tech = 0x592df4c8
};

// Bound to this player. Subscribers run immediately and may change the queue.
using Observer = std::function<void(Report, TechId)>;

struct ResearchEffects;

// The player manager supplies alive majors in its own iteration order.
struct Major {
    GameCore::Player::Techs& techs;
    const ResearchEffects& effects;
};

enum class ResearchStep {
    player_acquired, ai_gain_tech, unit_costs, unit_tech_updates,
    district_costs, early_research_agreement, game_acquired, game_boosted
};

enum class BoostReport : std::uint32_t { triggered = 0xbf48fda8, notification = 0x223fbe46 };

struct ResearchEffects {
    Observer report{};
    std::int32_t player = -1;
    std::int32_t team = -1;
    std::span<const Major> alive_majors{};
    std::function<void(ResearchStep, TechId)> dispatch{};
    // Arguments after the type are technology, pre-trigger whole progress and source.
    std::function<void(BoostReport, TechId, std::int32_t, std::int32_t)> boost{};
    bool game_present = true;
    GameCore::Boost::Manager* boost_manager = nullptr;
    ResourceReveal::Resources* resources = nullptr;
    // When attached, the player's event listener delivers the resource callback.
    GameCore::Game::Signals* game_signals = nullptr;
};

} // namespace Simulation::Research
