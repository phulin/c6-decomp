#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Definition { class Yield; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Trade { class Route; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::YieldMonitor {

class Instance {
    struct TradeYieldsKey;
    struct TradeYields;
protected:
    std::vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, std::allocator<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > > m_PlotYields;
private:
    struct TradeYieldsKey {
        GameCore::Player::CityID m_Origin;
        GameCore::Player::CityID m_Destination;
        // XP2 declaration 0x2c671b0
        TradeYieldsKey() = default;
        // XP2 declaration 0x2c67050
        TradeYieldsKey(GameCore::Player::CityID kOrigin, GameCore::Player::CityID kDestination);
        // XP2 declaration 0x2c67660
        const bool operator<(const GameCore::YieldMonitor::Instance::TradeYieldsKey & rhs) const;
        const bool operator==(const GameCore::YieldMonitor::Instance::TradeYieldsKey &) const;
        // XP2 declaration 0x2c67090
        const bool operator!=(const GameCore::YieldMonitor::Instance::TradeYieldsKey & rhs) const;
    };
    struct TradeYields : public GameCore::YieldMonitor::Instance::TradeYieldsKey {
        GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> m_axOriginYields;
        GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> m_axDestinationYields;
    };
protected:
    std::vector<GameCore::YieldMonitor::Instance::TradeYields, std::allocator<GameCore::YieldMonitor::Instance::TradeYields> > m_TradeYields;
public:
    // XP2 declaration 0x2c66bc0
    Instance() = default;
    // XP2 declaration 0x2c66bd0
    ~Instance() = default;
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
    void OnMessagesProcessed(uint, const GameCore::Events::EventData1 *, const ::Data::TypedVariantMap *);
    // XP2 declaration 0x2c66450
    void OnTradeRouteActivityChanged(uint, const GameCore::Events::EventData1 * pEventData, const ::Data::TypedVariantMap *);
    // XP2 declaration 0x2c665a0
    void OnTunerRequestUpdate(uint hEvent, const GameCore::Events::EventData1 * pEventData, const ::Data::TypedVariantMap * pEventMap);
    // XP2 declaration 0x2c665d0
    void OnRandomEventOccurred(uint hEvent, const GameCore::Events::EventData1 * pEventData, const ::Data::TypedVariantMap * pEventMap);
private:
    Instance(const GameCore::YieldMonitor::Instance &);
    const GameCore::YieldMonitor::Instance & operator=(const GameCore::YieldMonitor::Instance &);
};

} // namespace GameCore::YieldMonitor

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

namespace GameCore::YieldMonitor {

// Linux XP2 RVA 0x2c67050
inline Instance::TradeYieldsKey::TradeYieldsKey(
    GameCore::Player::CityID kOrigin, GameCore::Player::CityID kDestination)
    : m_Origin(kOrigin), m_Destination(kDestination) {}

// Linux XP2 RVA 0x2c67090
inline const bool Instance::TradeYieldsKey::operator!=(const GameCore::YieldMonitor::Instance::TradeYieldsKey& rhs) const {
    return m_Origin != rhs.m_Origin || m_Destination != rhs.m_Destination;
}

// Linux XP2 RVA 0x2c67660
inline const bool Instance::TradeYieldsKey::operator<(const GameCore::YieldMonitor::Instance::TradeYieldsKey& rhs) const {
    if (m_Origin.GetBits() == rhs.m_Origin.GetBits())
        return m_Destination.GetBits() < rhs.m_Destination.GetBits();
    return m_Origin.GetBits() < rhs.m_Origin.GetBits();
}

} // namespace GameCore::YieldMonitor

namespace GameCore::YieldMonitor { class Instance; }

namespace GameCore::YieldMonitor {

// XP2 declaration 0x2c66940
GameCore::YieldMonitor::Instance & EditInstance();
// XP2 declaration 0x2c66930
const GameCore::YieldMonitor::Instance & GetInstance();

} // namespace GameCore::YieldMonitor
