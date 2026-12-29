#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Trade {

using PlotIndexFixedArray = ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0> >;

using PlotIndexArray = eastl::vector<int, eastl::allocator>;

} // namespace GameCore::Trade

class AutoVariableString;
namespace GameCore::Cache::City { class Trade; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Trade { class Route; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Trade::Route &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Trade::Route &);
}

namespace GameCore::Trade {

class Route {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Trade::Route &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Trade::Route &);
    friend class GameCore::Cache::City::Trade;
    int m_iID;
    int m_iStartTurn;
    GameCore::Player::UnitID m_kTraderUnit;
    GameCore::Player::CityID m_Origin;
    GameCore::Player::CityID m_Destination;
    GameCore::ResourceTypes m_eResourceType;
    int m_iResourceQuantity;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axOriginYields;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axDestinationYields;
    bool m_bFinalizing;
public:
    // XP2 declaration 0x2c116d0
    Route();
    // XP2 declaration 0x2c117a0
    ~Route();
    // XP2 declaration 0x2c117c0
    void Initialize(int id, int startTurn, GameCore::Player::UnitID traderUnit, GameCore::Player::CityID origin, GameCore::Player::CityID destination);
    bool operator==(const GameCore::Trade::Route &) const;
    bool operator!=(const GameCore::Trade::Route &) const;
    // XP2 declaration 0x2c0db10
    int GetID() const;
    int GetStartTurn() const;
    // XP2 declaration 0x2bfd7f0
    GameCore::Player::UnitID GetTraderUnit() const;
    // XP2 declaration 0x20e3620
    GameCore::Player::CityID GetOriginCity() const;
    // XP2 declaration 0x20e35b0
    GameCore::Player::CityID GetDestinationCity() const;
    // XP2 declaration 0x2c11920
    GameCore::FixedPoint GetOriginYieldAmount(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2c119a0
    GameCore::FixedPoint GetDestinationYieldAmount(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2c11cb0
    GameCore::FixedPoint GetOriginYieldBonus(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2c11d00
    GameCore::FixedPoint GetDestinationYieldBonus(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2c11860
    void AdjustOriginYieldAmount(GameCore::YieldTypes yield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2c118c0
    void AdjustDestinationYieldAmount(GameCore::YieldTypes yield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2c11a20
    GameCore::ResourceTypes GetResourceTypeAttached() const;
    // XP2 declaration 0x2c11a30
    int GetResourceAmountAttached() const;
    // XP2 declaration 0x2c11a40
    void SetResourceAttached(GameCore::ResourceTypes type, int amount);
    // XP2 declaration 0x2c11a50
    AutoVariableString toString() const;
    // XP2 declaration 0x2c11b40
    ::String::Basic toLogString() const;
    bool IsFinalizing() const;
    // XP2 declaration 0x2c0d2b0
    void SetFinalizing();
};

struct CityRouteInfo {
    GameCore::Trade::Route m_kRoute;
    GameCore::Player::CityID m_kOriginCity;
    GameCore::Player::CityID m_kDestinationCity;
};

} // namespace GameCore::Trade

namespace GameCore::Trade { struct CityRouteInfo; }

namespace GameCore::Trade {

using CityRouteInfoArray = eastl::vector<GameCore::Trade::CityRouteInfo, eastl::allocator>;

} // namespace GameCore::Trade

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
inline int GameCore::Trade::Route::GetID() const { return m_iID; }
inline void GameCore::Trade::Route::SetFinalizing() { m_bFinalizing = true; }
namespace GameCore::Trade {
inline Player::UnitID Route::GetTraderUnit() const {
    return m_kTraderUnit;
}
}
namespace GameCore::Trade {
inline Player::CityID Route::GetOriginCity() const {
    return m_Origin;
}
}
namespace GameCore::Trade {
inline Player::CityID Route::GetDestinationCity() const {
    return m_Destination;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
