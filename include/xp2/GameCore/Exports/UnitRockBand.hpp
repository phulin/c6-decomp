#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IUnitRockBand1.hpp"

namespace xp2::GameCore::Exports {

class UnitRockBand : public GameCore::Interfaces::IUnitRockBand1 {
public:
    // XP2 declaration 0x2c943d0
    static void operator delete(void * p);
    // XP2 declaration 0x2c943e0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c943f0
    UnitRockBand(GameCore::Unit::RockBand * pkRockBand);
    // XP2 declaration 0x2c94420
    ~UnitRockBand();
    // XP2 declaration 0x2c94430
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c94490
    virtual void Destroy();
public:
    // XP2 declaration 0x2c944a0
    virtual int GetRockBandLevel() const;
    // XP2 declaration 0x2c944b0
    virtual int GetAlbumSales() const;
    // XP2 declaration 0x2c944c0
    virtual bool IsMaxLevel() const;
    // XP2 declaration 0x2c944d0
    virtual bool IsMaxPromotions() const;
    // XP2 declaration 0x2c944e0
    virtual void FillCache(GameCore::UnitRockBand::Reflection::Variants1 * pkBuffer);
protected:
    // XP2 declaration 0x2c94530
    unsigned int IncrementReference();
    // XP2 declaration 0x2c94540
    unsigned int DecrementReference();
private:
    GameCore::Unit::RockBand * m_pkRockBand;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace xp2::GameCore::Exports
