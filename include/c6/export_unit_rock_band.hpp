#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::UnitRockBand
namespace GameCore::Exports {
class UnitRockBand : public GameCore::Interfaces::IUnitRockBand1 {
public:
    // XP2 declaration 0x2c943f0
    UnitRockBand(GameCore::Unit::RockBand * pkRockBand);
    // XP2 declaration 0x2c94420
    ~UnitRockBand();
    // XP2 declaration 0x2c94430
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c944a0
    virtual int GetRockBandLevel() const;  // virtual slot 2
    // XP2 declaration 0x2c944b0
    virtual int GetAlbumSales() const;  // virtual slot 3
    // XP2 declaration 0x2c944c0
    virtual bool IsMaxLevel() const;  // virtual slot 4
    // XP2 declaration 0x2c944d0
    virtual bool IsMaxPromotions() const;  // virtual slot 5
    // XP2 declaration 0x2c944e0
    virtual void FillCache(GameCore::UnitRockBand::Reflection::Variants1 * pkBuffer);  // virtual slot 6
protected:
    GameCore::Unit::RockBand * m_pkRockBand;  // offset 0x8
    // XP2 declaration 0x2c94490
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c94530
    unsigned int IncrementReference();
    // XP2 declaration 0x2c94540
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c943d0
    static void operator delete(void * p);
    // XP2 declaration 0x2c943e0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
