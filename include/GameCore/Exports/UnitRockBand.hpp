#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IUnitRockBand1.hpp"

namespace GameCore::Exports {

class UnitRockBand : public GameCore::Interfaces::IUnitRockBand1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    UnitRockBand(GameCore::Unit::RockBand * pkRockBand);
    ~UnitRockBand();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c944a0
    int GetRockBandLevel() const override;
    // XP2 declaration 0x2c944b0
    int GetAlbumSales() const override;
    // XP2 declaration 0x2c944c0
    bool IsMaxLevel() const override;
    // XP2 declaration 0x2c944d0
    bool IsMaxPromotions() const override;
    // XP2 declaration 0x2c944e0
    void FillCache(GameCore::UnitRockBand::Reflection::Variants1 * pkBuffer) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Unit::RockBand * m_pkRockBand;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace GameCore::Exports
