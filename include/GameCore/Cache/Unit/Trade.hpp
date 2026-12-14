#pragma once

#include "xp2/types.hpp"
#include "GameCore/UnitTrade/Reflection/Variants1.hpp"

namespace GameCore::Cache::Unit {

class Trade {
public:
    Trade(GameCore::Cache::Unit::Instance * pkParent);
    void Initialize(const GameCore::Unit::Trade * pkUnitTrade, bool bInitailizeChildObjects);
    void Update(const GameCore::Unit::Trade * pkUnitTrade, bool bUpdateChildObjects, bool bSyncCheck);
    static void Fill(const GameCore::Unit::Trade * pkUnitTrade, GameCore::UnitTrade::Reflection::Variants1 * pkBuffer);
    void Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    GameCore::Player::CityID GetLastOriginTradeCityComponentID() const;
    GameCore::Player::CityID GetLastDestinationTradeCityComponentID() const;
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;  // 0x0
    GameCore::UnitTrade::Reflection::Variants1 m_Variants;  // 0x8
};

} // namespace GameCore::Cache::Unit
