#pragma once

#include "GameCore/ParentPtr.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "Types/Vector.hpp"

#include <EASTL/vector.h>
#include <map>

namespace Types::LinearAlloc {

template<>
struct DefaultInlineStatic<bool, 64, Platform::StaticHeapAllocator<51, 0>> {
    static constexpr unsigned inline_capacity = 64;
    bool* inline_data() {
        void* storage = m_aInlineBuffer;
        std::size_t room = sizeof(m_aInlineBuffer);
        return static_cast<bool*>(std::align(16, inline_capacity, storage, room));
    }
private:
    unsigned char m_aInlineBuffer[80];
};

} // namespace Types::LinearAlloc

namespace Simulation::Trade {

struct LocalPlot {
    CityID owner = no_city;
    Int terrain = -1, improvement = -1;
};

} // namespace Simulation::Trade

namespace GameCore::Trade { struct Route; }

namespace GameCore::City {

struct Instance;
struct Religion;
struct Resources;

struct Trade {
    using TradingPostArray = ::Types::Vector<bool, ::Types::LinearAlloc::DefaultInline<bool, 64, 51, 0>>;
    ParentPtr<Instance> m_pCity;
    eastl::vector<FixedPoint> m_axFlatYieldBonusToOthersForDomestic;
    eastl::vector<FixedPoint> m_axFlatYieldBonusToOthers;
    eastl::vector<FixedPoint> m_axFlatYieldBonusFromOthers;
    eastl::vector<FixedPoint> m_axFlatYieldBonusForDomestic;
    eastl::vector<FixedPoint> m_axFlatYieldBonusForInternational;
    eastl::vector<FixedPoint> m_axYieldPerLocalBonusResourceForDomestic;
    eastl::vector<FixedPoint> m_axYieldPerLocalBonusResourceForInternational;
    eastl::vector<FixedPoint> m_axYieldPerDestinationLuxuryResourceForInternational;
    eastl::vector<FixedPoint> m_axYieldPerDestinationStrategicResourceForDomestic;
    eastl::vector<FixedPoint> m_axYieldPerDestinationStrategicResourceForInternational;
    eastl::vector<FixedPoint> m_axYieldFromForeignRoutesPassingThrough;
    eastl::vector<FixedPoint> m_axYieldPerLocalLuxuryResourceForInternational;
    eastl::vector<FixedPoint> m_axYieldPerLocalStrategicResourceForInternational;
    eastl::vector<FixedPoint> m_axYieldPerMajorTradePartner;
    TradingPostArray m_vbConstructedTradingPosts;
    int m_iNumForeignRoutesPassingThrough = 0;

    // Simulator inputs for path, district and resource queries.
    Simulation::Trade::CityID key = Simulation::Trade::no_city;
    int plot = -1;
    bool delayed_death = false;
    int continent = -1;
    std::map<int, int> districts{}; // GetNumDistrictsOfType(type, true, false)
    int specialties = 0, bonus = 0, strategic = 0, luxury = 0;
    std::map<int, int> followers{};
    std::vector<Simulation::Trade::LocalPlot> hexspace{};

    const Religion* religion = nullptr;
    const Resources* resources = nullptr;

    Trade();
    Trade(const Trade&);
    Trade& operator=(const Trade&);
    ~Trade();
    Trade(Simulation::Trade::CityID parent, int plot = -1, int yields = 6);
    void InitializeLists(int yields);
    void Initialize(Instance* parent, int yields);
    const Instance& GetCity() const;
    Simulation::Trade::CityID CityKey() const;
    bool IsDelayedDeath() const;
    FixedPoint GetYieldFromForeignRoutesPassingThrough(YieldTypes yield) const;
    int CountOutgoingRoutes(const GameCore::Trade::Manager* game) const;
    int CountIncomingRoutes(const GameCore::Trade::Manager* game) const;
    void IterateIncomingRoutes(const GameCore::Trade::Manager* game, const std::function<void(const GameCore::Trade::Route&)>& visit) const;
    FixedPoint GetFlatYieldBonusToOthersForDomestic(YieldTypes yield) const;
    void ChangeFlatYieldBonusToOthersForDomestic(YieldTypes yield, FixedPoint delta);
    FixedPoint GetFlatYieldBonusToOthers(YieldTypes yield) const;
    void ChangeFlatYieldBonusToOthers(YieldTypes yield, FixedPoint delta);
    FixedPoint GetFlatYieldBonusFromOthers(YieldTypes yield) const;
    void ChangeFlatYieldBonusFromOthers(YieldTypes yield, FixedPoint delta);
    FixedPoint GetFlatYieldBonusForDomestic(YieldTypes yield) const;
    void ChangeFlatYieldBonusForDomestic(YieldTypes yield, FixedPoint delta);
    FixedPoint GetFlatYieldBonusForInternational(YieldTypes yield) const;
    void ChangeFlatYieldBonusForInternational(YieldTypes yield, FixedPoint delta);
    FixedPoint GetYieldPerLocalBonusResourceForDomestic(YieldTypes yield) const;
    void ChangeYieldPerLocalBonusResourceForDomestic(YieldTypes yield, FixedPoint delta);
    FixedPoint GetYieldPerLocalBonusResourceForInternational(YieldTypes yield) const;
    void ChangeYieldPerLocalBonusResourceForInternational(YieldTypes yield, FixedPoint delta);
    FixedPoint GetYieldPerDestinationLuxuryResourceForInternational(YieldTypes yield) const;
    void ChangeYieldPerDestinationLuxuryResourceForInternational(YieldTypes yield, FixedPoint delta);
    FixedPoint GetYieldPerLocalLuxuryResourceForInternational(YieldTypes yield) const;
    void ChangeYieldPerLocalLuxuryResourceForInternational(YieldTypes yield, FixedPoint delta);
    FixedPoint GetYieldPerDestinationStrategicResourceForDomestic(YieldTypes yield) const;
    void ChangeYieldPerDestinationStrategicResourceForDomestic(YieldTypes yield, FixedPoint delta);
    FixedPoint GetYieldPerDestinationStrategicResourceForInternational(YieldTypes yield) const;
    void ChangeYieldPerDestinationStrategicResourceForInternational(YieldTypes yield, FixedPoint delta);
    FixedPoint GetYieldPerLocalStrategicResourceForInternational(YieldTypes yield) const;
    void ChangeYieldPerLocalStrategicResourceForInternational(YieldTypes yield, FixedPoint delta);
    FixedPoint GetYieldPerMajorTradePartner(YieldTypes yield) const;
    void ChangeYieldPerMajorTradePartner(YieldTypes yield, FixedPoint delta);
    int GetNumForeignRoutesPassingThrough() const;
    void ChangeYieldFromForeignRoutesPassingThrough(YieldTypes yield, FixedPoint delta);

    void IterateOutgoingRoutes(const GameCore::Trade::Manager* game, const std::function<void(const GameCore::Trade::Route&)>& visit) const;
    bool HasActiveTradingPost(int owner, const GameCore::Trade::Manager& game) const;
    bool HasInactiveTradingPost(int owner, const GameCore::Trade::Manager& game) const;
    void SetHasConstructedTradingPost(int owner, bool value, GameCore::Trade::Manager* game);
    void ChangeNumForeignRoutesPassingThrough(int delta);

    // XP2 declaration 0x28c8850
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
