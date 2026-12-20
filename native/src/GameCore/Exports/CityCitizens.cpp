#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/CityCitizens.hpp"
#include "GameCore/Cache/City/Citizens.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b0a0
CityCitizens::CityCitizens(GameCore::City::Citizens * pkCityCitizens)
    : m_pkCityCitizens(pkCityCitizens), m_pkCacheCityCitizens(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b0e0
CityCitizens::CityCitizens(const GameCore::Cache::City::Citizens * pkCityCitizens)
    : m_pkCityCitizens(nullptr), m_pkCacheCityCitizens(pkCityCitizens), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b190
void CityCitizens::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7b220
unsigned int CityCitizens::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7b230
unsigned int CityCitizens::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b080
void CityCitizens::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7b090
void * CityCitizens::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7b120
CityCitizens::~CityCitizens() = default;

// Linux XP2 RVA 0x2c7b130
void * CityCitizens::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityCitizens1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityCitizens1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports
