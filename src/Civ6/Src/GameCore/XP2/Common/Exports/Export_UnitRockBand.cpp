#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitRockBand.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitRockBand_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitRockBand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Reconstruction/auto/Types/Functions.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c943d0
void UnitRockBand::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c943e0
void * UnitRockBand::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c943f0
UnitRockBand::UnitRockBand(GameCore::Unit::RockBand * pkRockBand)
    : m_pkRockBand(pkRockBand), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c94430
void * UnitRockBand::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitRockBand1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitRockBand1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c94490
void UnitRockBand::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports
