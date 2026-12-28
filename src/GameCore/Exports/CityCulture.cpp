#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/CityCulture.hpp"
#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/CityCulture/Reflection/Variants1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/CityCulture.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b5e0
CityCulture::CityCulture(GameCore::City::Culture * pkCulture)
    : m_pkCulture(pkCulture), m_pkCacheCulture(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b620
CityCulture::CityCulture(const GameCore::Cache::City::Culture * pkCulture)
    : m_pkCulture(nullptr), m_pkCacheCulture(pkCulture), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b6d0
void CityCulture::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7b740
unsigned int CityCulture::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7b750
unsigned int CityCulture::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b5c0
void CityCulture::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7b5d0
void * CityCulture::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c7b670
void * CityCulture::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityCulture1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityCulture1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7b6e0
void CityCulture::FillCache(GameCore::CityCulture::Reflection::Constants1 *) {}

// Linux XP2 RVA 0x2c7b6f0
void CityCulture::FillCache(GameCore::CityCulture::Reflection::Variants1 *, bool) {}

} // namespace GameCore::Exports

namespace GameCore::Exports {
CityCulture::~CityCulture() = default;
}
