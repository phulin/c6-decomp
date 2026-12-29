#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class RockBand; }
namespace GameCore::UnitRockBand::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitRockBand.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
    ~UnitRockBand();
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

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitRockBand_Reflection.h"
namespace GameCore::Exports {
inline UnitRockBand::UnitRockBand(GameCore::Unit::RockBand * pkRockBand)
    : m_pkRockBand(pkRockBand), m_uiRefCount(1) {}
}
namespace GameCore::Exports {
inline void UnitRockBand::Destroy() {
    DecrementReference();
}
}
namespace GameCore::Exports {
inline unsigned int UnitRockBand::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int UnitRockBand::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void * UnitRockBand::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitRockBand1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitRockBand1*>(this);
    }
    return nullptr;
}
}
namespace GameCore::Exports {
inline UnitRockBand::~UnitRockBand() = default;
}
