#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::UnitExperience
namespace GameCore::Exports {
class UnitExperience : public GameCore::Interfaces::IUnitExperience1 {
public:
    // XP2 declaration 0x2c93f60
    UnitExperience(GameCore::Unit::Experience * pkExperience);
    // XP2 declaration 0x2c93f90
    ~UnitExperience();
    // XP2 declaration 0x2c93fa0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c94010
    virtual void FillCache(GameCore::UnitExperience::Reflection::Constants1 * pkBuffer);  // virtual slot 5
    // XP2 declaration 0x2c94020
    virtual void FillCache(GameCore::UnitExperience::Reflection::Variants1 * pkBuffer);  // virtual slot 2
    // XP2 declaration 0x2c94030
    virtual uint GetPromotionListSize();  // virtual slot 3
    // XP2 declaration 0x2c94040
    virtual void GetPromotionList(bool * pkBuffer, uint uiBufferSize);  // virtual slot 4
protected:
    GameCore::Unit::Experience * m_pkExperience;  // offset 0x8
    // XP2 declaration 0x2c94000
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c940d0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c940e0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c93f40
    static void operator delete(void * p);
    // XP2 declaration 0x2c93f50
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
