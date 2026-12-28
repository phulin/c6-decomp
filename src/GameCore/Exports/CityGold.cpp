#include "GameCore/HashID.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/CityGold.hpp"
#include "GameCore/Cache/City/Gold.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/CityGold/Reflection/Variants1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Exports/CityGold.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7ba30
CityGold::CityGold(GameCore::City::Gold * pkGold)
    : m_pkGold(pkGold), m_pkCacheGold(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7ba70
CityGold::CityGold(const GameCore::Cache::City::Gold * pkGold)
    : m_pkGold(nullptr), m_pkCacheGold(pkGold), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7bb20
void CityGold::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7bc80
unsigned int CityGold::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7bc90
unsigned int CityGold::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7ba10
void CityGold::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7ba20
void * CityGold::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c7bac0
void * CityGold::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityGold1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityGold1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7bb30
int CityGold::GetPurchaseCost(GameCore::YieldTypes ePurchaseYield, unsigned int itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) {
    return m_pkGold ? m_pkGold->GetPurchaseCostByHash(ePurchaseYield, itemHash, eMilitaryFormation)
        : m_pkCacheGold->GetPurchaseCost(ePurchaseYield, itemHash, eMilitaryFormation);
}

// Linux XP2 RVA 0x2c7bb90
int CityGold::GetPlotPurchaseCost(GameCore::PlotCoord kCoord) {
    if (m_pkGold) return m_pkGold->GetPlotPurchaseCost(kCoord, false);
    return m_pkCacheGold->GetPlotPurchaseCost(kCoord);
}

// Linux XP2 RVA 0x2c7bbe0
bool CityGold::CanPlaceUnit(unsigned int unitHash) {
    return m_pkGold ? m_pkGold->CanPlaceUnitByHash(unitHash) : m_pkCacheGold->CanPlaceUnit(unitHash);
}

// Linux XP2 RVA 0x2c7bc20
void CityGold::FillCache(GameCore::CityGold::Reflection::Constants1 *) {}

// Linux XP2 RVA 0x2c7bc30
void CityGold::FillCache(GameCore::CityGold::Reflection::Variants1 *, bool) {}

} // namespace GameCore::Exports

namespace GameCore::Exports {
CityGold::~CityGold() = default;
}
