#pragma once

#include "c6/identity.hpp"
#include "c6/production.hpp"
#include "c6/random.hpp"
#include "c6/religion.hpp"

#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace c6::civics { struct PlayerCulture; }
namespace c6::governors { struct Governors; }

namespace c6::relics {

using Int = std::int32_t;
using Hash = std::uint32_t;
inline constexpr Hash martyred_apostle = 0x6e490dd0, tribal_village = 0xb9d496f5,
    city_state = 0xe914de96, natural_wonder = 0x28c7ddf5, governor = 0xb8cd57a7;

struct Definition {
    Int object;
    Int required_governor = -1; // -1 for missing mode or unresolved governor.
    std::string governor_name{};
    std::optional<std::string> person{};
    Int era = -1;
    bool has_object_name = true;
};

struct SlotRule {
    Int type, count;
    Int tourism_multiplier = 0, yield_multiplier = 0;
    bool unique_person = false, unique_civs = false, same_object = false, same_eras = false;
};

struct Building {
    std::vector<SlotRule> rows{};
    bool wonder = false;
};

struct SubType {
    Int slot, object;
};

struct Rules {
    Int relic_object = -1;
    std::vector<Int> relic_buildings{}; // Object reference order, -1 for null.
    std::vector<Definition> definitions{}; // Great Work collection order.
    std::vector<SubType> valid{};
    std::vector<Building> buildings{};
};

struct GreatWork {
    Int type, player, turn;
    std::string name;
    GreatWork();
    GreatWork(Int type, Int player, std::string name, Int current_turn);

#if 0 // XP2 scaffold
// GameCore::Game::GreatWork
public:
    // XP2 declaration 0x29074c0
    GreatWork(const GameCore::Game::GreatWork &);
    // XP2 declaration 0x29074e0
    ~GreatWork();
    // XP2 declaration 0x297e890
    GreatWork(GameCore::Game::GreatWork &&);
    // XP2 declaration 0x297e9f0
    GameCore::Game::GreatWork & operator=(GameCore::Game::GreatWork &&);
    // XP2 declaration 0x297f030
    GameCore::Game::GreatWork & operator=(const GameCore::Game::GreatWork &);
    // XP2 declaration 0x2977600
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Slot {
    Int type, work = -1; // Index into the game list, distinct from GreatWork::type.
    bool operator==(const Slot&) const = default;
};

struct GreatWorkBuilding {
    Int building;
    std::vector<Slot> slots{};
};

struct Extra {
    Int building, slot, count;
};

struct AutoTheme {
    Int building = -1;
    Int buildings_with_slots = std::numeric_limits<Int>::max();
    Int wonders_with_slots = std::numeric_limits<Int>::max();
};

struct Culture;

// Live city and building views, with the ordered Great Work records for this city.
struct Buildings {
    identity::CulturalIdentity& city;
    const CityBuildings& buildings;
    std::vector<GreatWorkBuilding> works{};
    std::vector<Extra> extra{};
    const governors::Governors* governors = nullptr;
    const AutoTheme* auto_theme = nullptr;

    [[nodiscard]] const std::vector<GreatWorkBuilding>& GetGreatWorkBuildings() const;
    [[nodiscard]] Int GetExtraGreatWorkSlotsAnyType(Int building) const;
    [[nodiscard]] Int GetExtraGreatWorkSlots(Int building, Int slot) const;
    void AddGreatWorkSlots(Int building, const Rules&);
    void RemoveGreatWorkSlots(Int building);
    void ChangeExtraGreatWorkSlots(Int building, Int slot, Int delta, const Rules&);

    [[nodiscard]] Int GetNumGreatWorkSlots(Int building) const;
    [[nodiscard]] Int GetGreatWorkInSlot(Int building, Int slot) const;
    [[nodiscard]] Int GetGreatWorkSlotType(Int building, Int slot) const;
    [[nodiscard]] Int GetFreeSlot(Int building) const;
    [[nodiscard]] Int GetFreeSlotOfType(Int building, Int type) const;
    [[nodiscard]] Int GetNumFreeSlots(Int type) const;
    [[nodiscard]] Int GetNumGreatWorks(const Culture&, Int object = -1) const;
    void GetGreatWorks(const Culture&, std::vector<Int>& output, Int object = -1) const;
    [[nodiscard]] bool IsBuildingThemedCorrectly(Int building, const Culture&,
        const civics::PlayerCulture* player = nullptr) const;
    void CheckForThemedBuilding(Int building, const Culture&) const;
    [[nodiscard]] bool CanAddGreatWork(Int work, const Culture&, Int* building = nullptr) const;
    void AddGreatWork(Int work, const Culture&);
    void AddGreatWorkToSlot(Int work, Int building, Int slot, const Culture&);
};

struct Notice {
    static constexpr Hash type = 0xae278cfa;
    Int player;
    PlotCoord city;
    Int building, work;
};

struct Report {
    static constexpr Hash type = 0x1a71e9f0;
    Int player;
    std::uint32_t unit;
    PlotCoord city;
    Int building, work;
};

struct Culture {
    Random& gameplay;
    const Rules& rules;
    Int current_turn = 0;
    std::vector<GreatWork> works{};
    std::function<void(const Buildings&, Int building)> themed{};
    std::function<void(Int player, Int type)> created{};
    std::function<void(Notice)> notify{};
    std::function<void(Report)> report{};

    // Resolved per game, in place of the native process-wide indices.
    struct Slots {
        Int art, artifact, cathedral, music, palace, relic, writing, hero, product;
    };
    struct Objects {
        Int sculpture, portrait, landscape, religious, artifact, writing, music, relic, hero, product;
    };
    std::optional<Slots> slots{};
    std::optional<Objects> objects{};
    [[nodiscard]] Int RelicObject() const { return objects ? objects->relic : rules.relic_object; }

    Int FindOrAddGreatWork(Int type);
    [[nodiscard]] bool HasGreatWorkBeenCreated(Int type) const;
    [[nodiscard]] bool IsValidObjectForSlot(Int slot, Int object) const;
    Int AddRelic(Buildings&, Int building, Int slot, Hash source);
};

[[nodiscard]] Int ChooseAtRandom(std::span<const Int> candidates, Random& gameplay);

struct Player {
    const religion::PlayerReligion& owner;
    const Map& map;
    Culture& culture;
    std::span<Buildings> cities; // Player manager order.

    void AddGreatWork(Int work) const;
    [[nodiscard]] Buildings* GetNearestRelicSlot(PlotCoord, Int& building, Int& slot) const;
    void CreateRelic(PlotCoord, Hash source) const;
};

} // namespace c6::relics

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::WeightedVector<int, 30>
namespace GameCore::Utilities {
class WeightedVector<int, 30> {
private:
    /* template argument T = int */
    /* template argument Nui = 30 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<int, 30>::WeightedElement, 30>;
    using iterator = GameCore::Utilities::WeightedVector<int, 30>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<int, 30>::WeightedElement *;
public:
    // XP2 declaration 0x297a9b0
    WeightedVector();
    // XP2 declaration 0x297ab90
    ~WeightedVector();
    // No separate body
    const int & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x297aa50
    unsigned int push_back(const int & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x297aa90
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<int, 30>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<int, 30>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<int, 30>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<int, 30>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<int, 30>::iterator erase(GameCore::Utilities::WeightedVector<int, 30>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    int ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<int, 30>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 30>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<int, 30>::WeightedElement {
public:
    // XP2 declaration 0x297f350
    WeightedElement();
    // XP2 declaration 0x297f500
    WeightedElement(const GameCore::Utilities::WeightedVector<int, 30>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    int m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<int, 30>::WeightedElement &) const;
};
}
#endif // XP2 scaffold
