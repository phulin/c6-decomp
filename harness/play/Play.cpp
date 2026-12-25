#include "Play.hpp"
#include "State.hpp"

#include <cstdio>
#include <vector>

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/TurnRequest/RequestSubTypes.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerTurnComplete.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Serialization/MemoryIStream.hpp"
#include "Serialization/MemoryOStream.hpp"

namespace Play {
namespace {

// A turn takes tens of updates. This many without a new turn means that
// something is stuck.
constexpr int STUCK = 1000;
// The reason Civ6 gives when a player presses End Turn.
constexpr auto END_TURN = static_cast<GameCore::Events::TurnRequest::RequestSubTypes>(0xb6fa1284u);

const GameCore::Player::Manager& Players() { return GameCore::Context::Globals::GetPlayerManager(); }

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

void Send(GameCore::Player::Instance& sender, const GameCore::Messages::BaseMessage& message) {
    using GameCore::Messages::Manager;
    static unsigned char buffer[1 << 16];
    Serialization::MemoryOStream out(buffer, sizeof buffer);
    message.PutInBuffer(out);
    Serialization::MemoryIStream in(buffer, out.GetOffset());
    Manager::QueueMessage(static_cast<int>(sender.GetID()), in);
    Manager::ProcessMessages();
}

bool Run(Policy& policy, int turns, UpdateGame update, WriteLine write) {
    auto& game = GameCore::Game::GetInstance();
    for (int idle = 0; !AnyoneToPlay(); ++idle) {
        if (idle == STUCK) return false;
        update();
    }
    int turn = game.GetCurrentGameTurn();
    const int last = turn + turns;
    char line[64];
    std::snprintf(line, sizeof line, "start on turn %d", turn);
    write(line);
    State state(write);
    state.Write();
    for (int idle = 0; idle < STUCK; ++idle) {
        // Orders can end a civilization, so go through a copy.
        const auto& majors = Players().GetAliveMajors();
        for (auto* major : std::vector<GameCore::Player::Instance*>(majors.begin(), majors.end())) {
            auto& player = *major;
            if (!CanPlay(player)) continue;
            std::snprintf(line, sizeof line, "turn %d player %d local player %d", turn, static_cast<int>(player.GetID()),
                          static_cast<int>(GameCore::Context::Globals::GetLocalPlayer()));
            write(line);
            policy.TakeTurn(player);
            state.Write();
            Send(player, GameCore::Messages::PlayerTurnComplete(player.GetID(), END_TURN));
        }
        update();
        if (game.GetCurrentGameTurn() == turn) continue;
        turn = game.GetCurrentGameTurn();
        idle = 0;
        std::snprintf(line, sizeof line, "new turn %d", turn);
        write(line);
        state.Write();
        if (turn >= last) return true;
    }
    return false;
}

} // namespace Play
