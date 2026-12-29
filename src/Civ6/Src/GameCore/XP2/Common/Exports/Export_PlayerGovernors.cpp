#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Platform/Windows/Platform_Math.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGovernors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerGovernors.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8f740
void PlayerGovernors::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8f6e0
void * PlayerGovernors::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IPlayerGovernors1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

PlayerGovernors::PlayerGovernors(const GameCore::Player::Governors & governors) : m_uiRefCount(1), m_Governors(governors) {}

int PlayerGovernors::GetMinGovernorPromotionsEarned() const {
    int value = 0;
    for (const auto & governor : m_Governors) {
        if (governor.IsEstablished()) {
            const int titles = governor.GetNumTitles();
            value = value == 0 ? titles : Platform::Min(titles, value);
        }
    }
    return value;
}

int PlayerGovernors::GetMaxGovernorPromotionsEarned() const {
    int value = 0;
    for (const auto & governor : m_Governors) {
        if (governor.IsEstablished()) {
            const int titles = governor.GetNumTitles();
            value = value == 0 ? titles : Platform::Max(titles, value);
        }
    }
    return value;
}

float PlayerGovernors::GetAverageGovernorPromotionsEarned() const {
    int total = 0;
    float count = 0.0f;
    for (const auto & governor : m_Governors) {
        if (governor.IsEstablished()) {
            total += governor.GetNumTitles();
            count += 1.0f;
        }
    }
    if (count == 0.0f) return 0.0f;
    return total / count;
}

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeature.h"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitOperations.h"

namespace GameCore::Exports {

void PlayerGovernors::operator delete(void* p) { Context::Free(p); }

// Linux XP2 RVA 0x2c8f6a0
void* PlayerGovernors::operator new(size_t bytes) { return Context::Allocate(bytes); }

} // namespace GameCore::Exports
