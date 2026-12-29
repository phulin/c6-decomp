#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_FeatureLayout.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IFeatureLayout.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.parts/FeatureLayout.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_FeatureLayout.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85b30
FeatureLayout::FeatureLayout(GameCore::Map::FeatureLayout * pkFeatureLayout)
    : m_pkFeatureLayout(pkFeatureLayout), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c85bd0
void FeatureLayout::Destroy() {
    DecrementReference();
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
