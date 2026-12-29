#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameNationalParks.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameNationalParks_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameNationalParks.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameNationalParks.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88740
GameNationalParks::GameNationalParks(GameCore::Game::NationalParks * pkGameNationalParks)
    : m_pkGameNationalParks(pkGameNationalParks), m_pkCacheGameNationalParks(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c88780
GameNationalParks::GameNationalParks(GameCore::Cache::Game::NationalParks * pkGameNationalParks)
    : m_pkGameNationalParks(nullptr), m_pkCacheGameNationalParks(pkGameNationalParks), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c88830
void GameNationalParks::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88720
void GameNationalParks::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c88730
void * GameNationalParks::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c887d0
void * GameNationalParks::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameNationalParks1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameNationalParks1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88840
uint GameNationalParks::GetCount() const {
    if (m_pkGameNationalParks) return m_pkGameNationalParks->GetCount();
    if (m_pkCacheGameNationalParks) return m_pkCacheGameNationalParks->GetCount();
    return 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c889e0
bool GameNationalParks::HasParkAtLocation(const GameCore::PlotCoord & kLocation) const {
    if (m_pkGameNationalParks) return m_pkGameNationalParks->GetAtLocation(kLocation);
    if (m_pkCacheGameNationalParks) return m_pkCacheGameNationalParks->GetAtLocation(kLocation);
    return false;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

bool GameNationalParks::FindParkID(GameCore::NationalParkID kParkID, GameCore::GameNationalParks::Reflection::ParkData1 * pkData) const {
    if (pkData) {
        if (m_pkGameNationalParks) {
            const auto* park = m_pkGameNationalParks->FindParkID(kParkID);
            if (park) {
                GameCore::Cache::Game::NationalParks::Fill(park, *pkData, true);
                return true;
            }
        } else if (m_pkCacheGameNationalParks) {
            const auto* park = m_pkCacheGameNationalParks->FindParkID(kParkID);
            if (park) {
                *pkData = *park;
                return true;
            }
        }
    }
    return false;
}

bool GameNationalParks::GetAtLocation(const GameCore::PlotCoord & kLocation, GameCore::GameNationalParks::Reflection::ParkData1 * pkData) const {
    if (pkData) {
        if (m_pkGameNationalParks) {
            const auto* park = m_pkGameNationalParks->GetAtLocation(kLocation);
            if (park) {
                GameCore::Cache::Game::NationalParks::Fill(park, *pkData, true);
                return true;
            }
        } else if (m_pkCacheGameNationalParks) {
            const auto* park = m_pkCacheGameNationalParks->GetAtLocation(kLocation);
            if (park) {
                *pkData = *park;
                return true;
            }
        }
    }
    return false;
}

void GameNationalParks::GetAtIndex(uint uiIndex, GameCore::GameNationalParks::Reflection::ParkData1 * pkData) const {
    if (pkData) {
        if (m_pkGameNationalParks) {
            const auto* park = m_pkGameNationalParks->GetAtIndex(uiIndex);
            if (park) {
                GameCore::Cache::Game::NationalParks::Fill(park, *pkData, true);
            }
        } else if (m_pkCacheGameNationalParks) {
            const auto* park = m_pkCacheGameNationalParks->GetAtIndex(uiIndex);
            if (park) {
                *pkData = *park;
            }
        }
    }
}

} // namespace GameCore::Exports
