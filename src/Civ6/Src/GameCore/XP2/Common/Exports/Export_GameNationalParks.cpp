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
#include "au/GameCore/Exports/GameNationalParks.cpp.h"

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
