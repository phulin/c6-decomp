#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::CityCulture
namespace GameCore::Exports {
class CityCulture : public GameCore::Interfaces::ICityCulture1 {
public:
    // XP2 declaration 0x2c7b5e0
    CityCulture(GameCore::City::Culture * pkCulture);
    // XP2 declaration 0x2c7b620
    CityCulture(const GameCore::Cache::City::Culture * pkCulture);
    // XP2 declaration 0x2c7b660
    ~CityCulture();
    // XP2 declaration 0x2c7b670
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c7b6e0
    virtual void FillCache(GameCore::CityCulture::Reflection::Constants1 * pkData);  // virtual slot 2
    // XP2 declaration 0x2c7b6f0
    virtual void FillCache(GameCore::CityCulture::Reflection::Variants1 * pkData, bool bOnlyChanged);  // virtual slot 3
protected:
    GameCore::City::Culture * m_pkCulture;  // offset 0x8
    const GameCore::Cache::City::Culture * m_pkCacheCulture;  // offset 0x10
    // XP2 declaration 0x2c7b6d0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c7b740
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b750
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7b5c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c7b5d0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
