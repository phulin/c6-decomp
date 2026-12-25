#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/CityBuildQueue.hpp"
#include "GameCore/Cache/City/BuildQueue.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/CityBuildQueue/Reflection/Variants1.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7a570
CityBuildQueue::CityBuildQueue(GameCore::City::BuildQueue * pkBuildQueue)
    : m_pkBuildQueue(pkBuildQueue), m_pkCacheBuildQueue(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7a5b0
CityBuildQueue::CityBuildQueue(const GameCore::Cache::City::BuildQueue * pkBuildQueue)
    : m_pkBuildQueue(nullptr), m_pkCacheBuildQueue(pkBuildQueue), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7a660
void CityBuildQueue::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7acc0
unsigned int CityBuildQueue::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7acd0
unsigned int CityBuildQueue::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7a550
void CityBuildQueue::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7a560
void * CityBuildQueue::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7a5f0
CityBuildQueue::~CityBuildQueue() = default;

// Linux XP2 RVA 0x2c7a600
void * CityBuildQueue::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityBuildQueue1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityBuildQueue1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7a8e0
int CityBuildQueue::GetProgress(GameCore::BuildingTypes eBuilding) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetProgress(eBuilding) : m_pkCacheBuildQueue->GetBuildingProgress(eBuilding);
}

// Linux XP2 RVA 0x2c7aa00
bool CityBuildQueue::HasBeenPlaced(GameCore::BuildingTypes eBuilding) const {
    return m_pkBuildQueue ? m_pkBuildQueue->HasBeenPlaced(eBuilding) : m_pkCacheBuildQueue->HasBeenPlaced(eBuilding);
}

} // namespace GameCore::Exports
