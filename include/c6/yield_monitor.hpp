#pragma once

#if 0 // XP2 scaffold
// GameCore::YieldMonitor::Instance
namespace GameCore::YieldMonitor {
class Instance {
public:
    // XP2 declaration 0x2c66bc0
    Instance();
    // XP2 declaration 0x2c66bd0
    ~Instance();
    // XP2 declaration 0x2c660d0
    void Initialize();
    // XP2 declaration 0x2c663d0
    void Uninitialize();
protected:
    // XP2 declaration 0x2c662b0
    void RegisterEvents();
    // XP2 declaration 0x2c660f0
    void InitializePlotYields();
    // XP2 declaration 0x2c665f0
    void CheckForPlotYieldChanges();
    // XP2 declaration 0x2c661f0
    void InitializeTradeYields();
    // XP2 declaration 0x2c66740
    void OnTradeRouteAdded(const GameCore::Trade::Route & rRoute);
    // XP2 declaration 0x2c668b0
    void CheckForTradeYieldChanges();
    // XP2 declaration 0x2c66430
    void OnMessagesProcessed(uint, const GameCore::Events::EventData1 *, const Data::TypedVariantMap *);
    // XP2 declaration 0x2c66450
    void OnTradeRouteActivityChanged(uint, const GameCore::Events::EventData1 * pEventData, const Data::TypedVariantMap *);
    // XP2 declaration 0x2c665a0
    void OnTunerRequestUpdate(uint hEvent, const GameCore::Events::EventData1 * pEventData, const Data::TypedVariantMap * pEventMap);
    // XP2 declaration 0x2c665d0
    void OnRandomEventOccurred(uint hEvent, const GameCore::Events::EventData1 * pEventData, const Data::TypedVariantMap * pEventMap);
    std::__1::vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, std::__1::allocator<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > > m_PlotYields;  // offset 0x0
private:
    struct TradeYieldsKey;
    struct TradeYields;
protected:
    std::__1::vector<GameCore::YieldMonitor::Instance::TradeYields, std::__1::allocator<GameCore::YieldMonitor::Instance::TradeYields> > m_TradeYields;  // offset 0x18
private:
    // No separate body
    Instance(const GameCore::YieldMonitor::Instance &);
    // No separate body
    const GameCore::YieldMonitor::Instance & operator=(const GameCore::YieldMonitor::Instance &);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::YieldMonitor::Instance::TradeYields
namespace GameCore::YieldMonitor {
struct Instance::TradeYields : public GameCore::YieldMonitor::Instance::TradeYieldsKey {
public:
    // XP2 declaration 0x2c66d80
    TradeYields();
    // XP2 declaration 0x2c67030
    ~TradeYields();
    // XP2 declaration 0x2c67770
    GameCore::YieldMonitor::Instance::TradeYields & operator=(const GameCore::YieldMonitor::Instance::TradeYields &);
    // XP2 declaration 0x2c67980
    TradeYields(const GameCore::YieldMonitor::Instance::TradeYields &);
    // XP2 declaration 0x2c67a00
    TradeYields(GameCore::YieldMonitor::Instance::TradeYields &&);
    // XP2 declaration 0x2c67a80
    GameCore::YieldMonitor::Instance::TradeYields & operator=(GameCore::YieldMonitor::Instance::TradeYields &&);
    GameCore::YieldIndexList<GameCore::FixedPoint> m_axOriginYields;  // offset 0x10
    GameCore::YieldIndexList<GameCore::FixedPoint> m_axDestinationYields;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::YieldMonitor::Instance::TradeYieldsKey
namespace GameCore::YieldMonitor {
struct Instance::TradeYieldsKey {
public:
    // XP2 declaration 0x2c679d0
    TradeYieldsKey(const GameCore::YieldMonitor::Instance::TradeYieldsKey &);
    // XP2 declaration 0x2c67a50
    TradeYieldsKey(GameCore::YieldMonitor::Instance::TradeYieldsKey &&);
    // XP2 declaration 0x2c67ac0
    GameCore::YieldMonitor::Instance::TradeYieldsKey & operator=(GameCore::YieldMonitor::Instance::TradeYieldsKey &&);
    // XP2 declaration 0x2c67af0
    GameCore::YieldMonitor::Instance::TradeYieldsKey & operator=(const GameCore::YieldMonitor::Instance::TradeYieldsKey &);
    // XP2 declaration 0x2c671b0
    TradeYieldsKey();
    // XP2 declaration 0x2c67050
    TradeYieldsKey(GameCore::Player::CityID kOrigin, GameCore::Player::CityID kDestination);
    GameCore::Player::CityID m_Origin;  // offset 0x0
    GameCore::Player::CityID m_Destination;  // offset 0x8
    // XP2 declaration 0x2c67660
    const bool operator<(const GameCore::YieldMonitor::Instance::TradeYieldsKey & rhs) const;
    // No separate body
    const bool operator==(const GameCore::YieldMonitor::Instance::TradeYieldsKey &) const;
    // XP2 declaration 0x2c67090
    const bool operator!=(const GameCore::YieldMonitor::Instance::TradeYieldsKey & rhs) const;
};
}
#endif // XP2 scaffold
