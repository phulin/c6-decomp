#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapUnits.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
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
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapUnits.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapUnits.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c050
MapUnits::MapUnits(const GameCore::Map::UnitContainer * pkMapUnits)
    : m_pkMapUnits(pkMapUnits), m_pkCacheMapUnits(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8c090
MapUnits::MapUnits(const GameCore::Cache::Map::UnitContainer * pkMapUnits)
    : m_pkMapUnits(nullptr), m_pkCacheMapUnits(pkMapUnits), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8c140
void MapUnits::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c030
void MapUnits::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8c040
void * MapUnits::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8c0e0
void * MapUnits::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapUnits1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapUnits1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c150
int MapUnits::GetLayerCount() const {
    if (m_pkMapUnits) return m_pkMapUnits->GetLayerCount();
    return m_pkCacheMapUnits->GetLayerCount();
}

// Linux XP2 RVA 0x2c8c170
int MapUnits::GetLayerIDIndex(uint uiLayerID) const {
    if (m_pkMapUnits) return m_pkMapUnits->GetLayerIDIndex(uiLayerID);
    return m_pkCacheMapUnits->GetLayerIDIndex(uiLayerID);
}

// Linux XP2 RVA 0x2c8c190
uint MapUnits::GetLayerIndexID(int iLayerIndex) const {
    if (m_pkMapUnits) return m_pkMapUnits->GetLayerIndexID(iLayerIndex);
    return m_pkCacheMapUnits->GetLayerIndexID(iLayerIndex);
}

// Linux XP2 RVA 0x2c8c210
int MapUnits::GetUnitCount(int iX, int iY, uint uiLayerID) const {
    if (m_pkMapUnits) return m_pkMapUnits->GetUnitCount(iX, iY, uiLayerID);
    return m_pkCacheMapUnits->GetUnitCount(iX, iY, uiLayerID);
}

// Linux XP2 RVA 0x2c8c230
int MapUnits::GetUnitCountByIndex(int iX, int iY, int iLayerIndex) const {
    if (m_pkMapUnits) return m_pkMapUnits->GetUnitCountByIndex(iX, iY, iLayerIndex);
    return m_pkCacheMapUnits->GetUnitCountByIndex(iX, iY, iLayerIndex);
}

// Linux XP2 RVA 0x2c8c1f0
uint MapUnits::GetUnitLayer(const GameCore::Player::ComponentID & kID, int iX, int iY) const {
    if (m_pkMapUnits) return m_pkMapUnits->GetUnitLayerID(kID, iX, iY);
    return m_pkCacheMapUnits->GetUnitLayerID(kID, iX, iY);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c1b0
const GameCore::Map::ComponentIDFixedVector & MapUnits::GetUnits(int iX, int iY, uint uiLayerID) const {
    return (!m_pkMapUnits ? m_pkCacheMapUnits : m_pkMapUnits)->GetUnits(iX, iY, uiLayerID);
}

// Linux XP2 RVA 0x2c8c1d0
const GameCore::Map::ComponentIDFixedVector & MapUnits::GetUnitsByIndex(int iX, int iY, int iLayerIndex) const {
    return (!m_pkMapUnits ? m_pkCacheMapUnits : m_pkMapUnits)->GetUnitsByIndex(iX, iY, iLayerIndex);
}

} // namespace GameCore::Exports
