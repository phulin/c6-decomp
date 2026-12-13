#pragma once

#include "c6/rivers.hpp"

#include <cstdint>
#include <functional>
#include <vector>

namespace c6 {
namespace world { struct Volcanoes; }

namespace map_turn {

struct FeatureManager {
    const plot_yield::Rules& rules;
    std::vector<Id> susceptible{};
    Reports reports{};
    bool generating = false;

    void DoTurn(Id turn, world::Volcanoes& volcanoes);
    void UpdateVolcanoes(Id turn, world::Volcanoes& volcanoes) const;
    void CalculateSusceptibleTiles(const world::Volcanoes& volcanoes);
    [[nodiscard]] std::vector<Id> GetAffectedNaturalWonderPlots(
        Id feature, const world::Volcanoes& volcanoes) const;
    void GetEruptionSusceptibleTiles(Id player, std::vector<Id>& out,
        const std::function<bool(Id, Id)>& is_revealed) const;
};

} // namespace map_turn

namespace world {

using Id = std::int32_t;

struct Effects;

struct Eruption {
    Id start, duration, severity;
    bool operator==(const Eruption&) const = default;
};

struct Volcano {
    Id type;
    Id plot;
    std::int32_t active_since = -1;
    std::vector<Id> affected_plots{};
    std::vector<Eruption> eruptions{};
    std::uint32_t discovering_civ = 0;
    std::vector<Id> periods_q8{}, chances_q8{};

    [[nodiscard]] bool IsNaturalWonder() const;
    void StoreVolcanoData(const Map&, const RandomEvents&, const random_events::Manager&);
    [[nodiscard]] const std::vector<Id>& GetEruptionPeriods() const;

    [[nodiscard]] bool IsActive() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAffectedPlots() const;
    [[nodiscard]] Id GetEruptions(Id severity) const;
    [[nodiscard]] bool IsErupting(Id turn, Id* severity = nullptr, Id* remaining = nullptr) const;
    void SetErupting(const Eruption& eruption, const map_turn::FeatureManager& manager);
    void DoTurn(Id turn, const map_turn::FeatureManager& manager);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Feature::Volcano
public:
    // XP2 declaration 0x2dd9250  stock constructor
    Volcano();
    // XP2 declaration 0x2dd9430
    // XP2 declaration 0x2dd9a20
    virtual ~Volcano();  // virtual slot 0
    // XP2 declaration 0x2ddcd40  stock constructor
    Volcano(GameCore::Map::Feature::Volcano &&);
    // XP2 declaration 0x2ddd1c0
    GameCore::Map::Feature::Volcano & operator=(GameCore::Map::Feature::Volcano &&);
    // XP2 declaration 0x2de2bf0  stock constructor
    Volcano(const GameCore::Map::Feature::Volcano &);
    // XP2 declaration 0x2de2e00
    GameCore::Map::Feature::Volcano & operator=(const GameCore::Map::Feature::Volcano &);
    // XP2 declaration 0x2dd9940
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct NaturalWonderVolcano {
    Id feature;
    std::vector<Id> plots{};
    std::vector<Eruption> eruptions{};

    [[nodiscard]] bool IsNaturalWonder() const;

    [[nodiscard]] bool IsActive() const noexcept;
    [[nodiscard]] Id GetEruptions(Id severity) const;
    [[nodiscard]] bool IsErupting(Id turn, Id* severity = nullptr, Id* remaining = nullptr) const;
    void SetErupting(const Eruption& eruption, const map_turn::FeatureManager& manager);
    void DoTurn(Id turn, const map_turn::FeatureManager& manager);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Feature::NaturalWonderVolcano
public:
    // XP2 declaration 0x2dd9760  stock constructor
    NaturalWonderVolcano();
    // XP2 declaration 0x2dd9810
    // XP2 declaration 0x2dd9a60
    virtual ~NaturalWonderVolcano();  // virtual slot 0
    // XP2 declaration 0x2dde5f0  stock constructor
    NaturalWonderVolcano(GameCore::Map::Feature::NaturalWonderVolcano &&);
    // XP2 declaration 0x2dde7a0
    GameCore::Map::Feature::NaturalWonderVolcano & operator=(GameCore::Map::Feature::NaturalWonderVolcano &&);
    // XP2 declaration 0x2de22d0
    GameCore::Map::Feature::NaturalWonderVolcano & operator=(const GameCore::Map::Feature::NaturalWonderVolcano &);
    // XP2 declaration 0x2de2640  stock constructor
    NaturalWonderVolcano(const GameCore::Map::Feature::NaturalWonderVolcano &);
    // XP2 declaration 0x2dd99d0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Volcanoes {
    std::vector<Volcano> normal;
    std::vector<NaturalWonderVolcano> wonders;

    [[nodiscard]] const Volcano* GetVolcano(Id type) const;
    [[nodiscard]] Id GetVolcanoTypeAtIndex(std::uint32_t index) const;
    [[nodiscard]] std::vector<Id> GetVolcanosEffecting(Id plot) const;
    [[nodiscard]] Id GetVolcanicPeriod(Id plot, Id minimum_severity) const; // Q8
    [[nodiscard]] std::uint32_t GetNumVolcanoes() const;
    [[nodiscard]] std::uint32_t GetNumNaturalWonderVolcanoes() const;
    [[nodiscard]] std::uint32_t GetTotalVolcanoes() const;
    [[nodiscard]] std::int32_t GetNumNormalVolcanoes(bool named_only) const noexcept;
    [[nodiscard]] std::int32_t GetNumActiveVolcanoes() const noexcept;
    [[nodiscard]] std::int32_t GetPercentVolcanoesActive() const noexcept;
    void SetVolcanoActive(bool named_only, std::int32_t turn, Random& gameplay, Effects& effects);
    void SetVolcanoInactive(bool named_only, Random& gameplay, Effects& effects);

    [[nodiscard]] PlotCoord GetVolcanoLocation(Id type, const Map& map) const;
    [[nodiscard]] const std::vector<Id>& GetNaturalWonderVolcanoLocation(Id feature) const;
    [[nodiscard]] Id GetNumEruptions() const;
    [[nodiscard]] Id GetNumNaturalWondersEruptions() const;
    [[nodiscard]] static Id GetDefaultEruptionDuration(Id severity);
    void MarkErupted(Id type, Id severity, Id turn, const map_turn::FeatureManager& manager);
    void MarkEruptedNaturalWonder(Id feature, Id severity, Id turn,
        const map_turn::FeatureManager& manager);
};

} // namespace world
} // namespace c6

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Feature::Manager
namespace GameCore::Map::Feature {
class Manager : public GameCore::Map::Component::IInstance, public GameCore::Map::Feature::IManager {
public:
    // XP2 declaration 0x2dd9aa0
    // XP2 declaration 0x2dd9b30
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2dd2a50  stock game-access
    static const GameCore::Map::Feature::Manager & Get();
    // XP2 declaration 0x2dd2a70
    static const GameCore::Map::Feature::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2a90
    static const GameCore::Map::Feature::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2dd2ab0  stock game-access
    static GameCore::Map::Feature::Manager & Edit();
    // XP2 declaration 0x2dd2ad0
    static GameCore::Map::Feature::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2af0
    static GameCore::Map::Feature::Manager & Edit(GameCore::Map::IInstance & kParent);
protected:
    static uint ms_uiComponentIndex;
public:
    // XP2 declaration 0x2dd2b10
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2dd2b80
    static GameCore::Map::Feature::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2c00
    Manager(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd91a0
    const GameCore::XP2::Map::Instance & GetParent() const;
    // No separate body
    GameCore::XP2::Map::Instance & EditParent();
    // XP2 declaration 0x2dd2fd0
    virtual bool Read(Serialization::IStream & loadFrom, uint uiBlockSize);  // virtual slot 9
    // XP2 declaration 0x2dd35a0
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 10
    // XP2 declaration 0x2dd54e0
    void SendNotification(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x2dd6060
    virtual Localization::String GetVolcanoName(int iPlotIndex) const;  // virtual slot 16
    // XP2 declaration 0x2dd61b0
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;  // virtual slot 17
    // No separate body
    const GameCore::Map::Feature::NaturalWonderVolcano * GetNaturalWonderVolcanoAt(int) const;
protected:
    FAutoArchiveClassContainer<GameCore::Map::Feature::Manager> m_syncArchive;  // offset 0x20
private:
    using VolcanoIdList = eastl::vector<int, eastl::allocator>;
protected:
    FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager> m_aPlotExtraYields;  // offset 0xb8
    FAutoVariable<eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager> m_aVolcanoes;  // offset 0x118
    FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager> m_aNaturalWonderVolcanoes;  // offset 0x148
    FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager> m_aVolcanoPlots;  // offset 0x178
    FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager> m_aIcePlots;  // offset 0x1d8
    const uint NW_VOLCANO_FLAG;  // offset 0x208
private:
    using VolcanoPlotToIndexMap = eastl::map<int, unsigned int, eastl::less<int>, eastl::allocator>;
protected:
    GameCore::Map::Feature::Manager::VolcanoPlotToIndexMap m_mVolcanoes;  // offset 0x210
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_VolcanoAdjacentTiles;  // offset 0x240
};
}
#endif // XP2 scaffold
