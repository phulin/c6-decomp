#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitOperations.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitOperations.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94340
bool UnitOperations::CanStart(
    const GameCore::Player::ComponentID& kUnit,
    GameCore::Unit::Operations::Types::TypeHash eOperation,
    const ::Data::TypedVariantMap& kParameters,
    bool bIsExclusionTest,
    ::Data::TypedVariantMap* pkResults) const {
    return Cache::Unit::Manager::CanStartOperation(
        kUnit, eOperation, nullptr, kParameters, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2c94350
void UnitOperations::Request(
    const GameCore::Player::ComponentID& kUnit,
    GameCore::Unit::Operations::Types::TypeHash eOperation,
    const ::Data::TypedVariantMap& kParameters) const {
    Cache::Unit::Manager::RequestOperation(kUnit, eOperation, kParameters);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94330
void UnitOperations::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c942d0
void * UnitOperations::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IUnitOperations1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c943a0
unsigned int UnitOperations::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

// Linux XP2 RVA 0x2c942a0
UnitOperations::UnitOperations() {
    m_uiRefCount = 1;
}

} // namespace GameCore::Exports
