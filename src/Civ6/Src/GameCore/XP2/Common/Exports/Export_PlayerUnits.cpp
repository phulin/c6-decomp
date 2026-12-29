#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerUnits.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.parts/IUnit1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerUnits.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91110
PlayerUnits::PlayerUnits(GameCore::Player::Units * pkPlayerUnits)
    : m_pkPlayerUnits(pkPlayerUnits), m_pkCachePlayerUnits(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91150
PlayerUnits::PlayerUnits(const GameCore::Cache::Player::Units * pkPlayerUnits)
    : m_pkPlayerUnits(nullptr), m_pkCachePlayerUnits(pkPlayerUnits), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91200
void PlayerUnits::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c910f0
void PlayerUnits::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c91100
void * PlayerUnits::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c911a0
void * PlayerUnits::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerUnits1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerUnits1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91210
GameCore::Interfaces::IUnit1 * PlayerUnits::Find(GameCore::IDType id) const {
    if (m_pkPlayerUnits) {
        auto* value = m_pkPlayerUnits->Find(id);
        if (value) return new GameCore::Exports::Unit(value);
        return nullptr;
    }
    auto* value2 = m_pkCachePlayerUnits->Find(id);
    if (value2) return new GameCore::Exports::Unit(value2);
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c912a0
uint PlayerUnits::GetSize() const {
    if (m_pkPlayerUnits) return m_pkPlayerUnits->GetList().Size();
    return m_pkCachePlayerUnits->GetList().Size();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

GameCore::Interfaces::IUnit1 * PlayerUnits::Get(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator kIter) const {
    if (m_pkPlayerUnits) {
        RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator it(static_cast<decltype(RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator().data())>(kIter));
        return new GameCore::Exports::Unit(&*it);
    }
    ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::iterator it(static_cast<decltype(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::iterator().data())>(kIter));
    return new GameCore::Exports::Unit(&*it);
}

} // namespace GameCore::Exports

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.inl"

namespace GameCore::Exports {

void* PlayerUnits::Begin() const {
    if (m_pkPlayerUnits) return m_pkPlayerUnits->Begin().data();
    return const_cast<void*>(static_cast<const void*>(m_pkCachePlayerUnits->Begin().data()));
}

void* PlayerUnits::End() const {
    if (m_pkPlayerUnits) return m_pkPlayerUnits->End().data();
    return const_cast<void*>(static_cast<const void*>(m_pkCachePlayerUnits->End().data()));
}

void* PlayerUnits::Next(void* entry) const {
    if (m_pkPlayerUnits) {
        using List = RecycledIDContainer<GameCore::Unit::Instance, 8, 16>;
        List::iterator it(static_cast<decltype(List::iterator().data())>(entry));
        ++it;
        return it.data();
    }
    using List = ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>;
    List::iterator it(static_cast<decltype(List::iterator().data())>(entry));
    ++it;
    return it.data();
}

} // namespace GameCore::Exports
#endif
