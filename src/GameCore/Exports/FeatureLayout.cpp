#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/FeatureLayout.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/FeatureLayout.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85b30
FeatureLayout::FeatureLayout(GameCore::Map::FeatureLayout * pkFeatureLayout)
    : m_pkFeatureLayout(pkFeatureLayout), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c85bd0
void FeatureLayout::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c85c80
unsigned int FeatureLayout::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c85c90
unsigned int FeatureLayout::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85b10
void FeatureLayout::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c85b20
void * FeatureLayout::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c85b70
void * FeatureLayout::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IFeatureLayout1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IFeatureLayout1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
FeatureLayout::~FeatureLayout() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85c20
uint FeatureLayout::GetLowestPlotIndex() const {
    if (m_pkFeatureLayout) return m_pkFeatureLayout->GetLowestPlotIndex();
    return 0xffffffff;
}

// Linux XP2 RVA 0x2c85c00
uint FeatureLayout::GetPlotCount() const {
    if (m_pkFeatureLayout) return m_pkFeatureLayout->GetPlots().size();
    return 0;
}

// Linux XP2 RVA 0x2c85be0
const uint16 * FeatureLayout::GetPlots() const {
    if (m_pkFeatureLayout) return m_pkFeatureLayout->GetPlots().data();
    return nullptr;
}

} // namespace GameCore::Exports
