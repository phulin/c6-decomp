#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_YieldManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IYieldManager.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_YieldManager.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c947e0
YieldManager::YieldManager(GameCore::Map::Improvement::Yields * pkYieldManager)
    : m_pkYieldManager(pkYieldManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c94880
void YieldManager::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c947c0
void YieldManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c947d0
void * YieldManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c94820
void * YieldManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IYieldManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IYieldManager1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
YieldManager::~YieldManager() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c948f0
int YieldManager::GetYieldFrom(GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, uint uiPlotIndex) {
    if (m_pkYieldManager) return m_pkYieldManager->GetYieldFrom(eImprovement, eYield, GameCore::Map::GetInstance().GetPlot(uiPlotIndex), nullptr);
    return 0;
}

// Linux XP2 RVA 0x2c94890
int YieldManager::GetYieldFrom(GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield, uint uiPlotIndex) {
    if (m_pkYieldManager) return m_pkYieldManager->GetYieldFrom(eDistrict, eYield, GameCore::Map::GetInstance().GetPlot(uiPlotIndex), nullptr);
    return 0;
}

} // namespace GameCore::Exports

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Interfaces/GameCore_IYieldManager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

namespace GameCore::Exports {

int YieldManager::GetPlayerYieldFrom(PlayerTypes player, ImprovementTypes improvement, YieldTypes yield,
                                     uint plotIndex, Interfaces::YieldContributions::Container* output) {
    if (!m_pkYieldManager) return 0;
    GameCore::Map::Improvement::Yields::YieldContributionsList contributions;
    const auto* plot = GameCore::Map::GetInstance().GetPlot(plotIndex);
    const int value = m_pkYieldManager->GetPlayerYieldFrom(player, improvement, yield, plot, &contributions);
    if (output && !contributions.empty()) {
        using namespace Interfaces::YieldContributions;
        using ::Data::VariantValueType;
        output->SetVariant(Version, 1);
        ::Data::TypedVariantVector* list = *output->CreateVariantType(List, VariantValueType::dvt_TypedVariantVector);
        for (const auto& item : contributions) {
            ::Data::TypedVariantVectorMap* record = *list->AddVariantType(VariantValueType::dvt_TypedVariantVectorMap);
            record->SetVariant(YieldChangeType, item.uiAdjacencyYieldChangeType);
            ::Data::TypedVariantVector* plots = *record->CreateVariantType(Plots, VariantValueType::dvt_TypedVariantVector);
            for (auto index : item.kPlots) plots->AddVariant(index);
        }
    }
    return value;
}

} // namespace GameCore::Exports
#endif
