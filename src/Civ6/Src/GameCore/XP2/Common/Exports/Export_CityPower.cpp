#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityPower.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityPower.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityPower.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c190
CityPower::CityPower(GameCore::City::Power * pkPower)
    : m_pkPower(pkPower), m_pkCachePower(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c1d0
CityPower::CityPower(const GameCore::Cache::City::Power * pkPower)
    : m_pkPower(nullptr), m_pkCachePower(pkPower), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c280
void CityPower::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c170
void CityPower::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7c180
void * CityPower::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7c220
void * CityPower::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityPower1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityPower1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7c290
GameCore::FixedPoint CityPower::GetFreePower() const {
    return m_pkPower ? m_pkPower->GetFreePower() : m_pkCachePower->GetFreePower();
}

// Linux XP2 RVA 0x2c7c2c0
GameCore::FixedPoint CityPower::GetTemporaryPower() const {
    return m_pkPower ? m_pkPower->GetTemporaryPower() : m_pkCachePower->GetTemporaryPower();
}

// Linux XP2 RVA 0x2c7c2f0
GameCore::FixedPoint CityPower::GetRequiredPower() const {
    if (m_pkPower) return m_pkPower->GetRequiredPower();
    return m_pkCachePower->GetRequiredPower();
}

// Linux XP2 RVA 0x2c7c320
GameCore::FixedPoint CityPower::GetMissingPower() const {
    return m_pkPower ? m_pkPower->GetMissingPower() : m_pkCachePower->GetMissingPower();
}

// Linux XP2 RVA 0x2c7c350
bool CityPower::IsFullyPowered() const {
    return m_pkPower ? m_pkPower->IsFullyPowered() : m_pkCachePower->IsFullyPowered();
}

} // namespace GameCore::Exports
