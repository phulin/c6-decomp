#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerDistricts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerDistricts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDistrict.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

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

// Linux XP2 RVA 0x2c8f300
uint PlayerDistricts::GetSize() const {
    if (m_pkPlayerDistricts) return m_pkPlayerDistricts->GetList().Size();
    return m_pkCachePlayerDistricts->GetList().Size();
}

GameCore::Interfaces::IDistrict1 * PlayerDistricts::Get(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator kIter) const {
    if (m_pkPlayerDistricts) {
        RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator it(static_cast<decltype(RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator().data())>(kIter));
        auto& kDistrict = *it;
        return new GameCore::Exports::District(&kDistrict);
    }
    ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::iterator it(static_cast<decltype(ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::iterator().data())>(kIter));
    auto& kDistrict = *it;
    return new GameCore::Exports::District(&kDistrict);
}

GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator PlayerDistricts::Begin() const {
    if (m_pkPlayerDistricts) return m_pkPlayerDistricts->Begin().data();
    return const_cast<decltype(ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::iterator().data())>(m_pkCachePlayerDistricts->Begin().data());
}

} // namespace GameCore::Exports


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

namespace GameCore::Exports {

PlayerDistricts::~PlayerDistricts() = default;

} // namespace GameCore::Exports
