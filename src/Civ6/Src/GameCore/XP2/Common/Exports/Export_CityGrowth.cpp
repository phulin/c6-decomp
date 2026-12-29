#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityGrowth.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityGrowth_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityGrowth.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityGrowth.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7bcd0
CityGrowth::CityGrowth(GameCore::City::Growth * pkGrowth)
    : m_pkGrowth(pkGrowth), m_pkCacheGrowth(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7bd10
CityGrowth::CityGrowth(const GameCore::Cache::City::Growth * pkGrowth)
    : m_pkGrowth(nullptr), m_pkCacheGrowth(pkGrowth), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7bdc0
void CityGrowth::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7bcb0
void CityGrowth::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7bcc0
void * CityGrowth::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7bd60
void * CityGrowth::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityGrowth1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityGrowth1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports
