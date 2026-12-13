#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::CityGrowth
namespace GameCore::Exports {
class CityGrowth : public GameCore::Interfaces::ICityGrowth1 {
public:
    // XP2 declaration 0x2c7bcd0
    CityGrowth(GameCore::City::Growth * pkGrowth);
    // XP2 declaration 0x2c7bd10
    CityGrowth(const GameCore::Cache::City::Growth * pkGrowth);
    // XP2 declaration 0x2c7bd50
    ~CityGrowth();
    // XP2 declaration 0x2c7bd60
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c7bdd0
    virtual void FillCache(GameCore::CityGrowth::Reflection::Constants1 * pkData);  // virtual slot 2
    // XP2 declaration 0x2c7bde0
    virtual void FillCache(GameCore::CityGrowth::Reflection::Variants1 * pkData, bool bOnlyChanged);  // virtual slot 3
protected:
    GameCore::City::Growth * m_pkGrowth;  // offset 0x8
    const GameCore::Cache::City::Growth * m_pkCacheGrowth;  // offset 0x10
    // XP2 declaration 0x2c7bdc0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c7be30
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7be40
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7bcb0
    static void operator delete(void * p);
    // XP2 declaration 0x2c7bcc0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
