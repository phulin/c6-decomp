#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::Trade
namespace GameCore::Cache::Unit {
class Trade {
public:
    // XP2 declaration 0x2809b80
    Trade(GameCore::Cache::Unit::Instance * pkParent);
    // XP2 declaration 0x2809b90
    void Initialize(const GameCore::Unit::Trade * pkUnitTrade, bool bInitailizeChildObjects);
    // XP2 declaration 0x2809ba0
    void Update(const GameCore::Unit::Trade * pkUnitTrade, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2809c40
    void Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x2809c50
    GameCore::Player::CityID GetLastOriginTradeCityComponentID() const;
    // XP2 declaration 0x2809c70
    GameCore::Player::CityID GetLastDestinationTradeCityComponentID() const;
    // XP2 declaration 0x2809bf0
    static void Fill(const GameCore::Unit::Trade * pkUnitTrade, GameCore::UnitTrade::Reflection::Variants1 * pkBuffer);
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;  // offset 0x0
    GameCore::UnitTrade::Reflection::Variants1 m_Variants;  // offset 0x8
};
}
#endif // XP2 scaffold
