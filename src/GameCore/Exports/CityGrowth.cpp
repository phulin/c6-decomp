#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/CityGrowth.hpp"
#include "GameCore/Cache/City/Growth.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/CityGrowth/Reflection/Variants1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/CityGrowth.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7bcd0
CityGrowth::CityGrowth(GameCore::City::Growth * pkGrowth)
    : m_pkGrowth(pkGrowth), m_pkCacheGrowth(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7bd10
CityGrowth::CityGrowth(const GameCore::Cache::City::Growth * pkGrowth)
    : m_pkGrowth(nullptr), m_pkCacheGrowth(pkGrowth), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7bdc0
void CityGrowth::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7be30
unsigned int CityGrowth::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7be40
unsigned int CityGrowth::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7bcb0
void CityGrowth::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7bcc0
void * CityGrowth::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c7bd60
void * CityGrowth::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityGrowth1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityGrowth1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7bdd0
void CityGrowth::FillCache(GameCore::CityGrowth::Reflection::Constants1 *) {}

// Linux XP2 RVA 0x2c7bde0
void CityGrowth::FillCache(GameCore::CityGrowth::Reflection::Variants1 *, bool) {}

} // namespace GameCore::Exports

namespace GameCore::Exports {
CityGrowth::~CityGrowth() = default;
}
