#pragma once

#include <functional>

#include "View.hpp"

// The parts of the strategy. See Heuristic.hpp for the whole.
namespace Policies::Heuristic {

using Accept = std::function<bool(const Command&)>;

// Hexagons in rows, odd rows half a tile further on.
class Board {
public:
    explicit Board(const Facts& facts) : m_width(facts.width), m_height(facts.height), m_wraps(facts.wraps) {}
    int GetDistance(int from, int to) const;
    // Fills `out` and returns how many there are.
    int GetNeighbors(int plot, int (&out)[6]) const;
    // Every place at most `radius` away, nearest first.
    std::vector<int> GetDisk(int plot, int radius) const;

private:
    int m_width, m_height;
    bool m_wraps;
};

// How many hit points a blow takes, for a difference in strength.
int CombatDamage(int difference, int base);
const Tile* FindTile(const View& view, int plot);
int CountCities(const View& view);
Command MoveTo(int unit, int plot);

struct Site {
    int plot, score;
};
// Places to settle within a settler's reach, best first.
std::vector<Site> RankSites(const View& view, int origin);
// What other cities do to the loyalty of one here, in 1/256 a turn.
int GetPopulationLoyalty(long long own, long long foreign);
extern const int DISTANCE_PRESSURE[11];

// Zero allows peaceful development. Fifty or more calls for urgent defense.
int GetDefenseNeed(const View& view);
bool NeedsEscort(const View& view, const std::vector<int>& route);
bool IsEscort(const View& view, int unit);
bool IsProtectedStep(const View& view, int settler, int plot);
bool IsSafeScoutStep(const View& view, int scout, int plot);
std::optional<Command> OrderEscort(const View& view, int settler, int next, const std::function<bool(int)>& is_available);
// Strikes, captures and good attacks, then recovery and defense.
std::optional<Command> OrderTactics(const View& view, const std::vector<int>& campaign, const Accept& accept);

struct Campaign {
    int owner = NONE, city = NONE, plot = NONE;
    std::vector<int> troops;
    bool at_war = false;
};
constexpr int RECRUITMENT_TURNS = 7;
std::optional<Campaign> PlanCampaign(const View& view);
// The unit type worth training for a campaign, among (type, turns).
int FindRecruit(const View& view, int origin, const std::vector<std::pair<int, int>>& recruits);
std::optional<Command> OrderCampaign(const View& view, const Campaign& campaign, const Accept& accept);

std::optional<Command> OrderPeace(const View& view, int continuing_campaign, const Accept& accept);
std::optional<Command> OrderTrader(const View& view);
std::optional<Command> OrderBuilder(const View& view);
std::optional<Command> ChooseResearch(const View& view, bool civic);
std::optional<Command> ChooseProduction(const View& view, int city);

} // namespace Policies::Heuristic
