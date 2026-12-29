#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Culture; }
namespace GameCore::City { class Culture; }
namespace GameCore::CityCulture::Reflection { struct Constants1; }
namespace GameCore::CityCulture::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCulture.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class CityCulture : public GameCore::Interfaces::ICityCulture1 {
protected:
    GameCore::City::Culture * m_pkCulture;
    const GameCore::Cache::City::Culture * m_pkCacheCulture;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c7b5e0
    CityCulture(GameCore::City::Culture * pkCulture);
    // XP2 declaration 0x2c7b620
    CityCulture(const GameCore::Cache::City::Culture * pkCulture);
    // XP2 declaration 0x2c7b660
    ~CityCulture();
    // XP2 declaration 0x2c7b670
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7b6e0
    virtual void FillCache(GameCore::CityCulture::Reflection::Constants1 * pkData);
    // XP2 declaration 0x2c7b6f0
    virtual void FillCache(GameCore::CityCulture::Reflection::Variants1 * pkData, bool bOnlyChanged);
protected:
    // XP2 declaration 0x2c7b6d0
    virtual void Destroy();
    // XP2 declaration 0x2c7b740
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b750
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7b5c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c7b5d0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCulture_Reflection.h"
namespace GameCore::Exports {
inline unsigned int CityCulture::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityCulture::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void CityCulture::FillCache(GameCore::CityCulture::Reflection::Constants1 *) {}
}
namespace GameCore::Exports {
inline void CityCulture::FillCache(GameCore::CityCulture::Reflection::Variants1 *, bool) {}
}
namespace GameCore::Exports {
inline CityCulture::~CityCulture() = default;
}
