#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/YieldManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/YieldManager.cpp.h"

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
#include "GameCore/Interfaces/YieldContributions/Keys.hpp"
#include "Data/VariantValueType.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantVector.hpp"
#include "Data/TypedVariantVectorMap.hpp"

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
