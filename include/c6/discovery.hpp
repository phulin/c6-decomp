#pragma once

#include "c6/plot_yield.hpp"
#include "c6/starting_grants.hpp"
#include "c6/visibility.hpp"

namespace c6 { struct BarbarianManager; }
namespace c6::contact { struct Manager; }
namespace c6::relics { struct Player; }

namespace c6::visibility {

// Borrow the same player, unit and tile collections as the sight manager.
// Signals run synchronously. Keep the visited occupant prefix stable.
struct Discovery {
    initialization::StartingGrants& units;
    const plot_yield::Rules& tiles;
    Index continent_count;
    bool clans_active = false;
    BarbarianManager* barbarians = nullptr;
    contact::Manager* contacts = nullptr;
    std::array<const relics::Player*, 64> relic_players{};
    std::function<void(Id, const Map::Plot*, Id, bool, State, NotificationTarget)> view_plot{};
    std::function<void(Id, const TurnUnit*, const Map::Plot*, Id, bool, NotificationTarget)> view_unit{};
    std::function<void(Id, Id)> encountered{}, found_continent{};
    std::function<void(const TurnUnit&, const Map::Plot&)> clan_sighting{};
    std::function<void(const TurnUnit&, Id)> unit_continent{};
    std::function<void(Id, Id, PlotCoord)> found_wonder{};
    std::function<void(const TurnUnit&, Id, PlotCoord)> unit_wonder{};
    std::function<void(Id, Index, PlotCoord)> notify{};
    std::function<void(Id, PlotCoord, Index)> create_relic{};
    std::function<void(Id, PlotCoord)> circumnavigated{};

    [[nodiscard]] std::optional<TurnUnit> GetUnit(NotificationTarget) const;
    [[nodiscard]] bool active_clans() const;
    void VisitCamp(const TurnUnit&, const Map::Plot*);
    void UnitMoved(const TurnUnit&, PlotCoord previous);
    void after_placement(Id owner, Index unit, PlotCoord previous);
    void ViewUnit(Id viewer, const TurnUnit& unit);
    void ViewUnit(Id viewer, const TurnUnit& unit, Id origin, bool first);
};

} // namespace c6::visibility

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::PlayerTypes, 1> {
private:
    /* template argument T = GameCore::PlayerTypes */
    /* template argument Nui = 1 */
public:
    // XP2 declaration 0x2709000
    WeightedVector(const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> &);
    // XP2 declaration 0x282b5c0
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> & operator=(const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> &);
private:
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x28292e0
    WeightedVector();
    // XP2 declaration 0x26a6180
    ~WeightedVector();
    // No separate body
    const GameCore::PlayerTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2829c20
    unsigned int push_back(const GameCore::PlayerTypes & element, int iWeight);
    // XP2 declaration 0x28293c0
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x26a6170
    int size() const;
    // XP2 declaration 0x2829c00
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator begin();
    // XP2 declaration 0x2708f60
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator begin() const;
    // XP2 declaration 0x2829c10
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator end();
    // XP2 declaration 0x2708f70
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    GameCore::PlayerTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::PlayerTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::PlayerTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::PlayerTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::PlayerTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x282b670
    void Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x282a230
    void Write(Serialization::OStream & saveTo) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x282b7b0
    WeightedElement();
    // XP2 declaration 0x2708f80
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement & source);
    // XP2 declaration 0x282b7c0
    void Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x282a350
    void Write(Serialization::OStream & saveTo) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::PlayerTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
};
}
#endif // XP2 scaffold
