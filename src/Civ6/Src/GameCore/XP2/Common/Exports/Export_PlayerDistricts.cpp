#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerDistricts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerDistricts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDistrict.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerDistricts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8f200
PlayerDistricts::PlayerDistricts(GameCore::Player::Districts * pkPlayerDistricts)
    : m_pkPlayerDistricts(pkPlayerDistricts), m_pkCachePlayerDistricts(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8f240
PlayerDistricts::PlayerDistricts(const GameCore::Cache::Player::Districts * pkPlayerDistricts)
    : m_pkPlayerDistricts(nullptr), m_pkCachePlayerDistricts(pkPlayerDistricts), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8f2f0
void PlayerDistricts::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8f1e0
void PlayerDistricts::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8f1f0
void * PlayerDistricts::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8f290
void * PlayerDistricts::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerDistricts1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerDistricts1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8f330
GameCore::Interfaces::IDistrict1 * PlayerDistricts::Find(GameCore::IDType id) const {
    if (m_pkPlayerDistricts) {
        auto* value = m_pkPlayerDistricts->Find(id);
        if (value) return new GameCore::Exports::District(value);
        return nullptr;
    }
    auto* value2 = m_pkCachePlayerDistricts->Find(id);
    if (value2) return new GameCore::Exports::District(value2);
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8f300
uint PlayerDistricts::GetSize() const {
    if (m_pkPlayerDistricts) return m_pkPlayerDistricts->GetList().Size();
    return m_pkCachePlayerDistricts->GetList().Size();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

GameCore::Interfaces::IDistrict1 * PlayerDistricts::Get(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator kIter) const {
    if (m_pkPlayerDistricts) {
        RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator it(static_cast<decltype(RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator().data())>(kIter));
        return new GameCore::Exports::District(&*it);
    }
    ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::iterator it(static_cast<decltype(ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::iterator().data())>(kIter));
    return new GameCore::Exports::District(&*it);
}

GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator PlayerDistricts::Begin() const {
    if (m_pkPlayerDistricts) return m_pkPlayerDistricts->Begin().data();
    return const_cast<decltype(ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::iterator().data())>(m_pkCachePlayerDistricts->Begin().data());
}

} // namespace GameCore::Exports

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.inl"

namespace GameCore::Exports {

void* PlayerDistricts::End() const {
    if (m_pkPlayerDistricts) return m_pkPlayerDistricts->End().data();
    return const_cast<void*>(static_cast<const void*>(m_pkCachePlayerDistricts->End().data()));
}

void* PlayerDistricts::Next(void* entry) const {
    if (m_pkPlayerDistricts) {
        using List = RecycledIDContainer<GameCore::District::Instance, 8, 16>;
        List::iterator it(static_cast<decltype(List::iterator().data())>(entry));
        ++it;
        return it.data();
    }
    using List = ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>;
    List::iterator it(static_cast<decltype(List::iterator().data())>(entry));
    ++it;
    return it.data();
}

} // namespace GameCore::Exports
#endif
