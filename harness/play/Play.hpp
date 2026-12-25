#pragma once

// Plays turns of a started game. The same source is linked into the compiled
// GameCore's harness and built as a plugin for the original game, so both sides
// make the same calls and write the same lines.

namespace GameCore::Messages { class BaseMessage; }
namespace GameCore::Player { class Instance; }

namespace Play {

// Decides for a major civilization, in place of Civ6's own AI.
class Policy {
public:
    virtual ~Policy() = default;
    // Gives this player's orders. The turn ends when it returns. It is called
    // again if the game hands the same turn back, for example to a unit whose
    // earlier order was interrupted.
    virtual void TakeTurn(GameCore::Player::Instance& player) = 0;
};

using WriteLine = void (*)(const char* line);

// Runs one update of the game and writes "update". Civ6's own controller does
// this in the original game.
using UpdateGame = void (*)();

// Gives the game a message as Civ6 does when one arrives from the player or the
// network. The game carries it out before this returns.
void Send(GameCore::Player::Instance& sender, const GameCore::Messages::BaseMessage& message);

// Plays until `turns` more game turns have passed. Returns false if the game
// stops making progress.
bool Run(Policy& policy, int turns, UpdateGame update, WriteLine write);

// Chooses among legal orders at random. Uses its own random numbers, not the
// game's.
class RandomPolicy final : public Policy {
public:
    RandomPolicy(unsigned long long seed, WriteLine write) : m_state(seed), m_write(write) {}
    void TakeTurn(GameCore::Player::Instance& player) override;

private:
    unsigned Pick(unsigned count);
    void ChooseResearch(GameCore::Player::Instance& player);
    void ChooseProduction(GameCore::Player::Instance& player);
    void ChooseGovernment(GameCore::Player::Instance& player);
    void ChooseBeliefs(GameCore::Player::Instance& player);
    void ChooseGovernors(GameCore::Player::Instance& player);
    void ChooseGreatPeople(GameCore::Player::Instance& player);
    void ChooseDiplomacy(GameCore::Player::Instance& player);
    void OrderCities(GameCore::Player::Instance& player);
    void OrderUnits(GameCore::Player::Instance& player);
    void CommandUnits(GameCore::Player::Instance& player);

    unsigned long long m_state;
    WriteLine m_write;
};

} // namespace Play
