#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityGold.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityGold_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityGold.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityGold.inl"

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

} // namespace GameCore::Exports
