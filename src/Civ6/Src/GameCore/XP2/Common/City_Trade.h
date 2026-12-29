#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::City { class Instance; }
namespace GameCore::Trade { class Route; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::City { class Trade; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::Trade &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::Trade &);
}

namespace GameCore::City {

class Trade {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::Trade &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::Trade &);
    using TradingPostArray = ::Types::Vector<bool, ::Types::LinearAlloc::DefaultInline<bool, 64, 51, 0> >;
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axFlatYieldBonusToOthersForDomestic;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axFlatYieldBonusToOthers;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axFlatYieldBonusFromOthers;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axFlatYieldBonusForDomestic;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axFlatYieldBonusForInternational;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axYieldPerLocalBonusResourceForDomestic;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axYieldPerLocalBonusResourceForInternational;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axYieldPerDestinationLuxuryResourceForInternational;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axYieldPerDestinationStrategicResourceForDomestic;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axYieldPerDestinationStrategicResourceForInternational;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axYieldFromForeignRoutesPassingThrough;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axYieldPerLocalLuxuryResourceForInternational;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axYieldPerLocalStrategicResourceForInternational;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axYieldPerMajorTradePartner;
    GameCore::City::Trade::TradingPostArray m_vbConstructedTradingPosts;
    int m_iNumForeignRoutesPassingThrough;
public:
    // XP2 declaration 0x28c79d0
    Trade();
    // XP2 declaration 0x28c7c20
    ~Trade();
    // XP2 declaration 0x28c7ce0
    void Initialize(GameCore::City::Instance * pCity);
    // XP2 declaration 0x28c77e0
    void InitializeLists();
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x28c8b10
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x28c7d20
    void IterateOutgoingRoutes(const std::function<void (const GameCore::Trade::Route &)> & fnCallback) const;
    // XP2 declaration 0x28c7d80
    void IterateIncomingRoutes(const std::function<void (const GameCore::Trade::Route &)> & fnCallback) const;
    // XP2 declaration 0x28c7de0
    int CountOutgoingRoutes() const;
    // XP2 declaration 0x28c7e30
    int CountIncomingRoutes() const;
    // XP2 declaration 0x28c7e80
    GameCore::FixedPoint GetFlatYieldBonusToOthersForDomestic(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c7ed0
    void ChangeFlatYieldBonusToOthersForDomestic(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c7f10
    GameCore::FixedPoint GetFlatYieldBonusToOthers(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c7f60
    void ChangeFlatYieldBonusToOthers(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c7fa0
    GameCore::FixedPoint GetFlatYieldBonusFromOthers(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c7ff0
    void ChangeFlatYieldBonusFromOthers(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c8030
    GameCore::FixedPoint GetFlatYieldBonusForDomestic(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c8080
    void ChangeFlatYieldBonusForDomestic(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c80c0
    GameCore::FixedPoint GetFlatYieldBonusForInternational(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c8110
    void ChangeFlatYieldBonusForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c8150
    GameCore::FixedPoint GetYieldPerLocalBonusResourceForDomestic(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c81a0
    void ChangeYieldPerLocalBonusResourceForDomestic(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c81e0
    GameCore::FixedPoint GetYieldPerLocalBonusResourceForInternational(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c8230
    void ChangeYieldPerLocalBonusResourceForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c8270
    GameCore::FixedPoint GetYieldPerDestinationLuxuryResourceForInternational(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c82c0
    void ChangeYieldPerDestinationLuxuryResourceForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c8300
    GameCore::FixedPoint GetYieldPerLocalLuxuryResourceForInternational(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c8350
    void ChangeYieldPerLocalLuxuryResourceForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c8390
    GameCore::FixedPoint GetYieldPerDestinationStrategicResourceForDomestic(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c83e0
    void ChangeYieldPerDestinationStrategicResourceForDomestic(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c8420
    GameCore::FixedPoint GetYieldPerDestinationStrategicResourceForInternational(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c8470
    void ChangeYieldPerDestinationStrategicResourceForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c84b0
    GameCore::FixedPoint GetYieldPerLocalStrategicResourceForInternational(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c8500
    void ChangeYieldPerLocalStrategicResourceForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c8540
    GameCore::FixedPoint GetYieldPerMajorTradePartner(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c8590
    void ChangeYieldPerMajorTradePartner(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c85d0
    bool HasActiveTradingPost(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x28c8680
    bool HasInactiveTradingPost(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x28c86d0
    void SetHasConstructedTradingPost(GameCore::PlayerTypes ePlayer, bool bValue);
    // XP2 declaration 0x28c87f0
    void ChangeYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x28c8770
    GameCore::FixedPoint GetYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c87e0
    int GetNumForeignRoutesPassingThrough() const;
    // XP2 declaration 0x28c8830
    void ChangeNumForeignRoutesPassingThrough(int iChange);
    // XP2 declaration 0x28c8850
    AutoVariableString toString() const;
};

} // namespace GameCore::City
