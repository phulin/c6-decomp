#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class RockBand; }
namespace GameCore::UnitRockBand::Reflection { struct Variants1; }

#include "GameCore/Interfaces/IUnitRockBand1.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class UnitRockBand : public GameCore::Interfaces::IUnitRockBand1 {
protected:
    GameCore::Unit::RockBand * m_pkRockBand;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c943f0
    UnitRockBand(GameCore::Unit::RockBand * pkRockBand);
    // XP2 declaration 0x2c94420
    ~UnitRockBand() = default;
    // XP2 declaration 0x2c94430
    virtual void * QueryInterface(::Types::GUID guidInterface);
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
    // XP2 declaration 0x2c94490
    virtual void Destroy();
    // XP2 declaration 0x2c94530
    unsigned int IncrementReference();
    // XP2 declaration 0x2c94540
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c943d0
    static void operator delete(void * p);
    // XP2 declaration 0x2c943e0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
