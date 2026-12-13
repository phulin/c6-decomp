#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::CityGold
namespace GameCore::Exports {
class CityGold : public GameCore::Interfaces::ICityGold1 {
public:
    // XP2 declaration 0x2c7ba30
    CityGold(GameCore::City::Gold * pkGold);
    // XP2 declaration 0x2c7ba70
    CityGold(const GameCore::Cache::City::Gold * pkGold);
    // XP2 declaration 0x2c7bab0
    ~CityGold();
    // XP2 declaration 0x2c7bac0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c7bb30
    virtual int GetPurchaseCost(GameCore::YieldTypes ePurchaseYield, uint itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation);  // virtual slot 2
    // XP2 declaration 0x2c7bb90
    virtual int GetPlotPurchaseCost(GameCore::PlotCoord kCoord);  // virtual slot 3
    // XP2 declaration 0x2c7bbe0
    virtual bool CanPlaceUnit(uint unitHash);  // virtual slot 4
    // XP2 declaration 0x2c7bc20
    virtual void FillCache(GameCore::CityGold::Reflection::Constants1 * pkData);  // virtual slot 5
    // XP2 declaration 0x2c7bc30
    virtual void FillCache(GameCore::CityGold::Reflection::Variants1 * pkData, bool bOnlyChanged);  // virtual slot 6
protected:
    GameCore::City::Gold * m_pkGold;  // offset 0x8
    const GameCore::Cache::City::Gold * m_pkCacheGold;  // offset 0x10
    // XP2 declaration 0x2c7bb20
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c7bc80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7bc90
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7ba10
    static void operator delete(void * p);
    // XP2 declaration 0x2c7ba20
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
