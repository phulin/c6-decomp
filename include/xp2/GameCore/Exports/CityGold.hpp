#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICityGold1.hpp"

namespace xp2::GameCore::Exports {

class CityGold : public GameCore::Interfaces::ICityGold1 {
public:
    // XP2 declaration 0x2c7ba10
    static void operator delete(void * p);
    // XP2 declaration 0x2c7ba20
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c7ba30
    CityGold(GameCore::City::Gold * pkGold);
    // XP2 declaration 0x2c7ba70
    CityGold(const GameCore::Cache::City::Gold * pkGold);
    // XP2 declaration 0x2c7bab0
    ~CityGold();
    // XP2 declaration 0x2c7bac0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c7bb20
    virtual void Destroy();
public:
    // XP2 declaration 0x2c7bb30
    virtual int GetPurchaseCost(GameCore::YieldTypes ePurchaseYield, unsigned int itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation);
    // XP2 declaration 0x2c7bb90
    virtual int GetPlotPurchaseCost(GameCore::PlotCoord kCoord);
    // XP2 declaration 0x2c7bbe0
    virtual bool CanPlaceUnit(unsigned int unitHash);
    // XP2 declaration 0x2c7bc20
    // DWARF: virtual void FillCache(GameCore::CityGold::Reflection::Constants1 * pkData);
    virtual void FillCache(xp2::Type<"GameCore::CityGold::Reflection::Constants1"> * pkData);
    // XP2 declaration 0x2c7bc30
    // DWARF: virtual void FillCache(GameCore::CityGold::Reflection::Variants1 * pkData, bool bOnlyChanged);
    virtual void FillCache(xp2::Type<"GameCore::CityGold::Reflection::Variants1"> * pkData, bool bOnlyChanged);
protected:
    // XP2 declaration 0x2c7bc80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7bc90
    unsigned int DecrementReference();
private:
    GameCore::City::Gold * m_pkGold;  // 0x8
    const GameCore::Cache::City::Gold * m_pkCacheGold;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
