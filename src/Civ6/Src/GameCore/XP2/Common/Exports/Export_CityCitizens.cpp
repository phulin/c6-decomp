#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCitizens.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCitizens.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCitizens.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b0a0
CityCitizens::CityCitizens(GameCore::City::Citizens * pkCityCitizens)
    : m_pkCityCitizens(pkCityCitizens), m_pkCacheCityCitizens(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b0e0
CityCitizens::CityCitizens(const GameCore::Cache::City::Citizens * pkCityCitizens)
    : m_pkCityCitizens(nullptr), m_pkCacheCityCitizens(pkCityCitizens), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7b190
void CityCitizens::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b080
void CityCitizens::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7b090
void * CityCitizens::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7b130
void * CityCitizens::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityCitizens1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityCitizens1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7b1a0
bool CityCitizens::IsPlotWorked(const GameCore::PlotCoord & kLocation) const {
    return m_pkCityCitizens ? m_pkCityCitizens->IsPlotWorked(kLocation)
        : m_pkCacheCityCitizens->IsPlotWorked(kLocation);
}

} // namespace GameCore::Exports
