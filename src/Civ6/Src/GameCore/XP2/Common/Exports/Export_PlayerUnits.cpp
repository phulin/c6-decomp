#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerUnits.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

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

// Linux XP2 RVA 0x2c912a0
uint PlayerUnits::GetSize() const {
    if (m_pkPlayerUnits) return m_pkPlayerUnits->GetList().Size();
    return m_pkCachePlayerUnits->GetList().Size();
}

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
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"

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

namespace GameCore::Exports {

PlayerUnits::~PlayerUnits() = default;

} // namespace GameCore::Exports
