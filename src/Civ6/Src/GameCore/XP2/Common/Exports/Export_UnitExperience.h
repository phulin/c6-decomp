#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Experience; }
namespace GameCore::UnitExperience::Reflection { struct Constants1; }
namespace GameCore::UnitExperience::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitExperience.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class UnitExperience : public GameCore::Interfaces::IUnitExperience1 {
protected:
    GameCore::Unit::Experience * m_pkExperience;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c93f60
    UnitExperience(GameCore::Unit::Experience * pkExperience);
    // XP2 declaration 0x2c93f90
    ~UnitExperience();
    // XP2 declaration 0x2c93fa0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c94010
    virtual void FillCache(GameCore::UnitExperience::Reflection::Constants1 * pkBuffer);
    // XP2 declaration 0x2c94020
    virtual void FillCache(GameCore::UnitExperience::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x2c94030
    virtual uint GetPromotionListSize();
    // XP2 declaration 0x2c94040
    virtual void GetPromotionList(bool * pkBuffer, uint uiBufferSize);
protected:
    // XP2 declaration 0x2c94000
    virtual void Destroy();
    // XP2 declaration 0x2c940d0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c940e0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c93f40
    static void operator delete(void * p);
    // XP2 declaration 0x2c93f50
    static void * operator new(size_t bytes);
};

inline unsigned int UnitExperience::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int UnitExperience::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline UnitExperience::~UnitExperience() = default;
}
