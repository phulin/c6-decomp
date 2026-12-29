#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCulture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCulture_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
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

} // namespace GameCore::Exports
