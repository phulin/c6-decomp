#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTreasury.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTreasury_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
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
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTreasury.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90dd0
PlayerTreasury::PlayerTreasury(GameCore::Player::Treasury * pkTreasury)
    : m_pkPlayerTreasury(pkTreasury), m_pkCachePlayerTreasury(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90e10
PlayerTreasury::PlayerTreasury(const GameCore::Cache::Player::Treasury * pkTreasury)
    : m_pkPlayerTreasury(nullptr), m_pkCachePlayerTreasury(pkTreasury), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90ec0
void PlayerTreasury::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90db0
void PlayerTreasury::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c90dc0
void * PlayerTreasury::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c90e60
void * PlayerTreasury::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerTreasury1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerTreasury1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91070
void PlayerTreasury::FillCache(GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer) const {
    GameCore::Cache::Player::Treasury::Fill(m_pkPlayerTreasury, pkBuffer);
}

// Linux XP2 RVA 0x2c90f70
int PlayerTreasury::GetBuildingMaintenance() const {
    if (m_pkPlayerTreasury) return m_pkPlayerTreasury->GetBuildingMaintenance();
    return m_pkCachePlayerTreasury->GetBuildingMaintenance();
}

// Linux XP2 RVA 0x2c90f90
int PlayerTreasury::GetDistrictMaintenance() const {
    if (m_pkPlayerTreasury) return m_pkPlayerTreasury->GetDistrictMaintenance();
    return m_pkCachePlayerTreasury->GetDistrictMaintenance();
}

// Linux XP2 RVA 0x2c90fb0
int PlayerTreasury::GetUnitMaintenance() const {
    if (m_pkPlayerTreasury) return m_pkPlayerTreasury->GetUnitMaintenance();
    return m_pkCachePlayerTreasury->GetUnitMaintenance();
}

// Linux XP2 RVA 0x2c90fd0
int PlayerTreasury::GetWMDMaintenance() const {
    if (m_pkPlayerTreasury) return m_pkPlayerTreasury->GetWMDMaintenance();
    return m_pkCachePlayerTreasury->GetWMDMaintenance();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90f00
GameCore::FixedPoint PlayerTreasury::GetGoldBalance() const {
    if (m_pkPlayerTreasury) return m_pkPlayerTreasury->GetGoldBalance();
    return m_pkCachePlayerTreasury->GetGoldBalance();
}

// Linux XP2 RVA 0x2c90ed0
GameCore::FixedPoint PlayerTreasury::GetGoldYield() const {
    if (m_pkPlayerTreasury) return m_pkPlayerTreasury->GetGoldYield();
    return m_pkCachePlayerTreasury->GetGoldYield();
}

// Linux XP2 RVA 0x2c90f30
int PlayerTreasury::GetTotalMaintenance() const {
    if (m_pkPlayerTreasury) return m_pkPlayerTreasury->GetTotalMaintenance().AsInt();
    return m_pkCachePlayerTreasury->GetTotalMaintenance();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90ff0
bool PlayerTreasury::CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    GameCore::HashID hashID(eProductionHash);
    if (m_pkPlayerTreasury != nullptr) {
        const auto indexT = GameCore::Types::GetIndexT<GameCore::BuildingTypes>(hashID);
        if (indexT != static_cast<GameCore::BuildingTypes>(-1)) return m_pkPlayerTreasury->CanAffordBuilding(uiCityID, indexT);
        const auto indexT2 = GameCore::Types::GetIndexT<GameCore::UnitTypes>(hashID);
        if (indexT2 != static_cast<GameCore::UnitTypes>(-1)) return m_pkPlayerTreasury->CanAffordUnit(uiCityID, indexT2, eMilitaryFormation);
        return false;
    }
    return m_pkCachePlayerTreasury->CanAfford(uiCityID, eProductionHash, eMilitaryFormation);
}

} // namespace GameCore::Exports
