#pragma once

#include "Strategy.hpp"

namespace Policies::Heuristic {

// Settles, scouts, develops, defends and conquers in the Ancient and Classical
// eras. Written for c6-sim, whose version of it is in Rust.
class Player {
public:
    // The seed only breaks ties between places to scout.
    explicit Player(unsigned long long seed) : m_seed(seed) {}
    // The next order. OTHER means that something else must settle a need.
    // Nothing means that no order is legal, not even ending the turn.
    std::optional<Command> Choose(const View& view);
    // The player it is preparing to attack, or NONE.
    int GetNextEnemy() const { return m_campaign && !m_campaign->at_war ? m_campaign->owner : NONE; }

private:
    std::optional<Command> SettleNeeds(const View& view);
    std::optional<Command> ChooseFreely(const View& view);
    std::optional<Command> OrderSettlers(const View& view, bool opening);
    std::optional<Command> OrderScouts(const View& view);
    std::optional<Command> OrderScout(const View& view, int unit, const std::function<bool(int)>& is_safe);
    std::optional<Command> OrderTroops(const View& view);
    void PrepareCampaign(const View& view);
    bool CanChoose(const View& view, const Command& command) const;
    bool IsInCampaign(int unit) const;
    void Record(const View& view, const Command& command);

    unsigned long long m_seed;
    int m_turn = NONE;
    std::vector<Command> m_used;
    // Places each unit has left this turn, so that it does not go back.
    std::map<int, std::set<int>> m_departed;
    std::map<int, int> m_settling;
    std::optional<Campaign> m_campaign;
    int m_plans = 0;
    std::set<int> m_recalled;
};

} // namespace Policies::Heuristic
