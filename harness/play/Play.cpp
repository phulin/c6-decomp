#include "Play.hpp"

#include <cstdio>
#include <vector>

#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/TurnRequest/RequestSubTypes.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace Play {
namespace {

// A turn takes tens of updates. This many without a new turn means that
// something is stuck.
constexpr int STUCK = 1000;
// The reason Civ6 gives when a player presses End Turn.
constexpr auto END_TURN = static_cast<GameCore::Events::TurnRequest::RequestSubTypes>(0xb6fa1284u);

const GameCore::Player::Manager& Players() { return GameCore::Context::Globals::GetPlayerManager(); }

int Raw(const GameCore::FixedPoint& value) { return reinterpret_cast<const int&>(value); }

// One line per living player, city and unit. Fractions are in 256ths.
void WriteState(WriteLine write) {
    char line[256];
    for (const auto* living : Players().GetAlive()) {
        const auto& player = *living;
        const int id = static_cast<int>(player.GetID());
        std::snprintf(line, sizeof line, "player %d active %d gold %d faith %d tech %d civic %d cities %u units %u", id,
                      player.IsTurnActive(), Raw(player.GetTreasury().GetGoldBalance()),
                      Raw(player.GetReligion().GetFaithBalance()), static_cast<int>(player.GetTechs().GetResearchingTech()),
                      static_cast<int>(player.GetCulture().GetProgressingCivic()), player.GetCities().GetCount(),
                      player.GetUnits().GetCount());
        write(line);
        for (const auto& city : player.GetCities()) {
            const auto& queue = city.GetBuildQueue();
            std::snprintf(line, sizeof line, "city %d %u at %d %d population %d builds %u progress %d", id, city.GetID(),
                          city.GetX(), city.GetY(), city.GetPopulation(), queue.GetCurrentProductionTypeHash(),
                          Raw(queue.GetCurrentBuildProgress()));
            write(line);
        }
        for (const auto& unit : player.GetUnits()) {
            std::snprintf(line, sizeof line, "unit %d %u type %d at %d %d damage %d moves %d", id, unit.GetID(),
                          static_cast<int>(unit.GetType()), unit.GetX(), unit.GetY(), unit.GetDamage(),
                          Raw(unit.GetMovesRemaining()));
            write(line);
        }
    }
}

// Whether this major civilization's turn has begun and is still open.
bool CanPlay(const GameCore::Player::Instance& player) {
    return player.IsAlive() && player.IsTurnActive() && player.IsTurnActiveComplete() &&
           !GameCore::Player::Processor::IsTurnComplete(player);
}

bool AnyoneToPlay() {
    for (const auto* player : Players().GetAliveMajors())
        if (CanPlay(*player)) return true;
    return false;
}

} // namespace

bool Run(Policy& policy, int turns, WriteLine write) {
    using GameCore::Player::Processor;
    auto& game = GameCore::Game::GetInstance();
    for (int idle = 0; !AnyoneToPlay(); ++idle) {
        if (idle == STUCK) return false;
        game.Update();
        write("update");
    }
    int turn = game.GetCurrentGameTurn();
    const int last = turn + turns;
    char line[64];
    std::snprintf(line, sizeof line, "start on turn %d", turn);
    write(line);
    WriteState(write);
    for (int idle = 0; idle < STUCK; ++idle) {
        // Orders can end a civilization, so go through a copy.
        const auto& majors = Players().GetAliveMajors();
        for (auto* major : std::vector<GameCore::Player::Instance*>(majors.begin(), majors.end())) {
            auto& player = *major;
            if (!CanPlay(player)) continue;
            std::snprintf(line, sizeof line, "turn %d player %d", turn, static_cast<int>(player.GetID()));
            write(line);
            policy.TakeTurn(player);
            WriteState(write);
            Processor::SetTurnComplete(player, true, END_TURN);
        }
        game.Update();
        write("update");
        if (game.GetCurrentGameTurn() == turn) continue;
        turn = game.GetCurrentGameTurn();
        idle = 0;
        std::snprintf(line, sizeof line, "new turn %d", turn);
        write(line);
        WriteState(write);
        if (turn >= last) return true;
    }
    return false;
}

} // namespace Play
