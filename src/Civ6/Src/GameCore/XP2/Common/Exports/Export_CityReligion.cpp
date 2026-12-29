#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityReligion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityReligion.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityReligion.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c400
CityReligion::CityReligion(GameCore::City::Religion * pkInstance)
    : m_pkInstance(pkInstance), m_pkCacheInstance(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c440
CityReligion::CityReligion(const GameCore::Cache::City::Religion * pkInstance)
    : m_pkInstance(nullptr), m_pkCacheInstance(pkInstance), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c4f0
void CityReligion::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c3e0
void CityReligion::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7c3f0
void * CityReligion::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7c490
void * CityReligion::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityReligion1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityReligion1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7c500
GameCore::ReligionTypes CityReligion::GetMajorityReligion() const {
    return m_pkInstance ? m_pkInstance->GetMajorityReligion() : m_pkCacheInstance->GetMajorityReligion();
}

// Linux XP2 RVA 0x2c7c520
GameCore::BeliefTypes CityReligion::GetActivePantheon() const {
    return m_pkInstance ? m_pkInstance->GetActivePantheon() : m_pkCacheInstance->GetActivePantheon();
}

// Linux XP2 RVA 0x2c7c540
GameCore::FixedPoint CityReligion::GetPressureFromCity() const {
    if (m_pkInstance) return m_pkInstance->GetPressureFromCity();
    return m_pkCacheInstance->GetPressureFromCity();
}

// Linux XP2 RVA 0x2c7c570
GameCore::FixedPoint CityReligion::GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const {
    if (m_pkInstance) return m_pkInstance->GetTotalPressureOnCity(eReligion);
    return m_pkCacheInstance->GetTotalPressureOnCity(eReligion);
}

// Linux XP2 RVA 0x2c7c5a0
GameCore::FixedPoint CityReligion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const {
    if (m_pkInstance) return m_pkInstance->GetAdjacentCityReligiousPressure(eReligion, kSourceCityID);
    return m_pkCacheInstance->GetAdjacentCityReligiousPressure(eReligion, kSourceCityID);
}

// Linux XP2 RVA 0x2c7c5d0
GameCore::ReligionTypes CityReligion::GetNextReligion() const {
    return m_pkInstance ? m_pkInstance->GetNextReligion() : m_pkCacheInstance->GetNextReligion();
}

// Linux XP2 RVA 0x2c7c5f0
int CityReligion::GetTurnsToNextReligion() const {
    return m_pkInstance ? m_pkInstance->GetTurnsToNextReligion()
        : m_pkCacheInstance->GetTurnsToNextReligion();
}

} // namespace GameCore::Exports
