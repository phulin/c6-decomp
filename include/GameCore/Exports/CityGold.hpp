#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICityGold1.hpp"

namespace GameCore::Exports {

class CityGold : public GameCore::Interfaces::ICityGold1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    CityGold(GameCore::City::Gold * pkGold);
    CityGold(const GameCore::Cache::City::Gold * pkGold);
    ~CityGold();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c7bb30
    int GetPurchaseCost(GameCore::YieldTypes ePurchaseYield, unsigned int itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) override;
    // XP2 declaration 0x2c7bb90
    int GetPlotPurchaseCost(GameCore::PlotCoord kCoord) override;
    // XP2 declaration 0x2c7bbe0
    bool CanPlaceUnit(unsigned int unitHash) override;
    // XP2 declaration 0x2c7bc20
    // DWARF: virtual void FillCache(GameCore::CityGold::Reflection::Constants1 * pkData);
    void FillCache(xp2::Type<"GameCore::CityGold::Reflection::Constants1"> * pkData) override;
    // XP2 declaration 0x2c7bc30
    // DWARF: virtual void FillCache(GameCore::CityGold::Reflection::Variants1 * pkData, bool bOnlyChanged);
    void FillCache(xp2::Type<"GameCore::CityGold::Reflection::Variants1"> * pkData, bool bOnlyChanged) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::City::Gold * m_pkGold;  // 0x8
    const GameCore::Cache::City::Gold * m_pkCacheGold;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
