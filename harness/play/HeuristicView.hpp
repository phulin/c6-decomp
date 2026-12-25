#pragma once

#include <functional>
#include <map>
#include <set>
#include <tuple>
#include <utility>
#include <vector>

#include "policies/heuristic/View.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }

namespace Play {

// Peace offered by the first player to the second.
using PeaceOffers = std::set<std::pair<int, int>>;

// What a player has seen in earlier turns.
struct Memory {
    // The strategy knows a unit or city by one number, whoever owns it. That is
    // the place of its owner and its own number in this list.
    std::vector<std::pair<int, unsigned>> names;
    std::vector<Policies::Heuristic::Tile> tiles;
    std::map<int, Policies::Heuristic::ForeignUnit> units;
    std::map<int, Policies::Heuristic::ForeignCity> cities;
    std::map<int, Policies::Heuristic::UnitType> unit_types;
    std::map<int, Policies::Heuristic::ResourceType> resources;
    std::map<int, Policies::Heuristic::ImprovementType> improvements;

    int Name(int owner, unsigned id);
};

// Shows the heuristic strategy the game as one player may see it, and carries
// out its orders. It describes one moment, so make another after each order.
class HeuristicView final : public Policies::Heuristic::View {
public:
    using Command = Policies::Heuristic::Command;

    HeuristicView(GameCore::Player::Instance& player, Memory& memory, PeaceOffers& offers);
    // Gives the order. Returns false if the game does not allow it.
    bool Give(const Command& command) const;
    // Lets the player declare a formal war some turns later, which angers others less.
    bool Denounce(int player) const;

    bool Allows(const Command& command) const override;
    std::vector<int> Steps(int unit) const override;
    std::vector<int> Route(int unit, int plot) const override;
    bool HasMovesAfter(int unit, int plot) const override;
    bool HasRiver(int from, int to) const override;
    bool HasCliff(int from, int to) const override;
    std::optional<Target> AttackTarget(int unit, Policies::Heuristic::Mode mode, int plot) const override;
    std::vector<Command> Attacks(int unit) const override;
    std::vector<Command> Captures(int unit) const override;
    std::vector<Command> Promotions(int unit) const override;
    std::vector<Command> CityStrikes() const override;
    bool CanEscort(int soldier, int settler) const override;
    int CityAttackBonus(int unit) const override;
    std::vector<int> Founders() const override;
    bool CanFoundCities() const override;
    bool ForbidsFounding(int plot) const override;
    bool IsReserved(int plot) const override;
    Policies::Heuristic::Yields SiteYields(int plot, bool center) const override;
    long long OwnPressure(int plot) const override;
    int LoyaltySupport(int plot) const override;
    bool SettlerEmbarks(int plot) const override;
    bool SettlerSails(int plot) const override;
    std::vector<Policies::Heuristic::Research> Technologies() const override;
    std::vector<Policies::Heuristic::Research> Civics() const override;
    std::vector<Policies::Heuristic::Government> Governments() const override;
    std::optional<Policies::Heuristic::PolicyChoice> Policies() const override;
    bool CanSetPolicies(const std::vector<int>& cards) const override;
    std::vector<Policies::Heuristic::Item> Production(int city) const override;
    std::vector<int> Improvements(int plot) const override;
    bool IsReadyToWork(int unit) const override;
    std::vector<Command> Work(int unit) const override;
    std::vector<Policies::Heuristic::TradeRoute> TradeRoutes() const override;
    std::vector<Policies::Heuristic::TradeOrigin> TradeOrigins() const override;
    std::vector<Command> WarDeclarations(int player) const override;
    std::vector<Command> PeaceOrders(int player) const override;

private:
    using Action = std::function<void()>;
    // A way for a unit to get somewhere.
    struct Path {
        // None if there is no way.
        int turns = 0;
        // Without its own place.
        std::vector<int> places;
        bool has_moves_left = false;
    };
    struct Choice {
        Policies::Heuristic::Item item;
        Action act;
    };

    void SeeMap();
    void SeeUnits();
    void SeeCities();
    void SeePlayers();
    void SeeNeeds();
    // What an order does. Empty if the game does not allow it.
    Action Prepare(const Command& command) const;
    Action PrepareUnit(const Command& command, const GameCore::Unit::Instance& unit) const;
    const std::vector<Choice>& Choices(int city) const;
    const Path& FindPath(const GameCore::Unit::Instance& unit, int plot, bool attack) const;
    // The slot for each card, or nothing if they do not fit together.
    std::optional<std::vector<int>> FitCards(const std::vector<int>& cards) const;

    const GameCore::Unit::Instance* FindUnit(int name) const;
    const GameCore::City::Instance* FindCity(int name) const;
    const GameCore::District::Instance* FindDistrict(int plot) const;
    // The best defender in sight there that this player may fight, or NONE.
    int FindDefender(int plot, bool civilian) const;

    GameCore::Player::Instance& m_player;
    Memory& m_memory;
    PeaceOffers& m_offers;
    // Answers so far. By city, and by unit, place and whether to attack there.
    mutable std::map<int, std::vector<Choice>> m_choices;
    mutable std::map<std::tuple<unsigned, int, bool>, Path> m_paths;
};

} // namespace Play
