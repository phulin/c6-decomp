#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameNationalParks.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameNationalParks_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameNationalParks.h"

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

// Linux XP2 RVA 0x2c88840
uint GameNationalParks::GetCount() const {
    if (m_pkGameNationalParks) return m_pkGameNationalParks->GetCount();
    if (m_pkCacheGameNationalParks) return m_pkCacheGameNationalParks->GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c889e0
bool GameNationalParks::HasParkAtLocation(const GameCore::PlotCoord & kLocation) const {
    if (m_pkGameNationalParks) return m_pkGameNationalParks->GetAtLocation(kLocation);
    if (m_pkCacheGameNationalParks) return m_pkCacheGameNationalParks->GetAtLocation(kLocation);
    return false;
}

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

namespace GameCore::Exports {

GameNationalParks::~GameNationalParks() = default;

} // namespace GameCore::Exports
