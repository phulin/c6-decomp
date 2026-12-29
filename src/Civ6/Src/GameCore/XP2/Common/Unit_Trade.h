#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Types/Types_Array.h"

namespace GameCore::Unit { class Trade; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Unit::Trade &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Unit::Trade &);
}

namespace GameCore::Unit {

class Trade {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Unit::Trade &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Unit::Trade &);
    GameCore::ParentPtr<GameCore::Unit::Instance> m_pUnit;
    GameCore::Player::CityID m_kOriginTradeCity;
    GameCore::Player::CityID m_kDestinationTradeCity;
    ::Types::StaticArray<int, 5> m_vDomainPlunderImmunities;
public:
    // XP2 declaration 0x2c485a0
    Trade();
    // XP2 declaration 0x2c48630
    void Initialize(GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2c485f0
    void Reset();
    // XP2 declaration 0x2c48670
    bool IsOnActiveRoute() const;
    // XP2 declaration 0x2c48750
    void SetActiveRoute(GameCore::Player::CityID kOriginTradeCity, GameCore::Player::CityID kDestinationTradeCity);
    // XP2 declaration 0x2809ce0
    GameCore::Player::CityID GetLastOriginTradeCity() const;
    // XP2 declaration 0x2429480
    GameCore::Player::CityID GetLastDestinationTradeCity() const;
    // XP2 declaration 0x2c487d0
    bool IsImmuneToPlunder(GameCore::DomainTypes eDomain) const;
    // XP2 declaration 0x2c487f0
    void IncrementPlunderImmunity(GameCore::DomainTypes eDomain);
    // XP2 declaration 0x2c48810
    void DecrementPlunderImmunity(GameCore::DomainTypes eDomain);
    // XP2 declaration 0x2c48860
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
namespace GameCore::Unit {
inline Player::CityID Trade::GetLastDestinationTradeCity() const {
    return m_kDestinationTradeCity;
}
}
namespace GameCore::Unit {
inline Player::CityID Trade::GetLastOriginTradeCity() const {
    return m_kOriginTradeCity;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
