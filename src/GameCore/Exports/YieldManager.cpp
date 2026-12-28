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

// Linux XP2 RVA 0x2c94b80
unsigned int YieldManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c94b90
unsigned int YieldManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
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
