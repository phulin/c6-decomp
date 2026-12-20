#include "GameCore/Exports/CityCulture.hpp"
#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/CityCulture/Reflection/Variants1.hpp"
#include "GameCore/Messages/Manager.hpp"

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
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
