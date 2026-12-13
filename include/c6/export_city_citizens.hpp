#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::CityCitizens
namespace GameCore::Exports {
class CityCitizens : public GameCore::Interfaces::ICityCitizens1 {
public:
    // XP2 declaration 0x2c7b0a0
    CityCitizens(GameCore::City::Citizens * pkCityCitizens);
    // XP2 declaration 0x2c7b0e0
    CityCitizens(const GameCore::Cache::City::Citizens * pkCityCitizens);
    // XP2 declaration 0x2c7b120
    ~CityCitizens();
    // XP2 declaration 0x2c7b130
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c7b1a0
    virtual bool IsPlotWorked(const GameCore::PlotCoord & kLocation) const;  // virtual slot 2
    // XP2 declaration 0x2c7b1c0
    virtual void FillCache(GameCore::CityCitizens::Reflection::Constants1 * pkData);  // virtual slot 3
    // XP2 declaration 0x2c7b1d0
    virtual void FillCache(GameCore::CityCitizens::Reflection::Variants1 * pkData, bool bOnlyChanged);  // virtual slot 4
protected:
    GameCore::City::Citizens * m_pkCityCitizens;  // offset 0x8
    const GameCore::Cache::City::Citizens * m_pkCacheCityCitizens;  // offset 0x10
    // XP2 declaration 0x2c7b190
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c7b220
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b230
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7b080
    static void operator delete(void * p);
    // XP2 declaration 0x2c7b090
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
