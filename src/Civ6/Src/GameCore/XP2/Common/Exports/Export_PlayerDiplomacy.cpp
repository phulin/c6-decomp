#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerDiplomacy.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerDiplomacy_Reflection.h"

#include "CivTech/Libs/Platform/Common/Platform_Assert.h"

#include "CivTech/Libs/Platform/Common/Platform_dprintf.h"

#include "CivTech/Libs/Platform/Windows/Platform_Math.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerDiplomacy.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ec80
void PlayerDiplomacy::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8ec90
void * PlayerDiplomacy::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8eca0
PlayerDiplomacy::PlayerDiplomacy(GameCore::Player::Diplomacy * pkDiplomacy)
    : m_pkPlayerDiplomacy(pkDiplomacy), m_pkCachePlayerDiplomacy(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8ecf0
PlayerDiplomacy::PlayerDiplomacy(const GameCore::Cache::Player::Diplomacy * pkDiplomacy)
    : m_pkPlayerDiplomacy(nullptr), m_pkCachePlayerDiplomacy(pkDiplomacy), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8ed40
void * PlayerDiplomacy::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerDiplomacy1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerDiplomacy1*>(this);
    }
    if (guidInterface == Interfaces::IPlayerDiplomacy2::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerDiplomacy2*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c8edd0
void PlayerDiplomacy::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8edf0
bool PlayerDiplomacy::IsAtWarWith(GameCore::PlayerTypes ePlayer) const {
    if (m_pkPlayerDiplomacy) return m_pkPlayerDiplomacy->IsAtWarWith(ePlayer);
    return m_pkCachePlayerDiplomacy->IsAtWarWith(ePlayer);
}

// Linux XP2 RVA 0x2c8ee10
bool PlayerDiplomacy::IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const {
    if (m_pkPlayerDiplomacy) return m_pkPlayerDiplomacy->IsEnforcingBorders(ePlayer);
    return m_pkCachePlayerDiplomacy->IsEnforcingBorders(ePlayer);
}

// Linux XP2 RVA 0x2c8ee30
void PlayerDiplomacy::FillCache(GameCore::PlayerDiplomacy::Reflection::Variants1 * pkBuffer) {
    GameCore::Cache::Player::Diplomacy::Fill(m_pkPlayerDiplomacy, pkBuffer);
}

// Linux XP2 RVA 0x2c8ee40
int PlayerDiplomacy::GetMinAllianceLevel() const {
    if (m_pkPlayerDiplomacy) {
        int lowest = 0;
        const auto player = m_pkPlayerDiplomacy->GetPlayer().GetID();
        for (auto* const& other : GameCore::Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (!other || other->GetID() == player) continue;
            const int level = m_pkPlayerDiplomacy->GetAllianceLevelWithPlayer(other->GetID());
            if (level == 0) continue;
            lowest = lowest == 0 ? level : Platform::Min(lowest, level);
        }
        return lowest;
    }
    return 0;
}

// Linux XP2 RVA 0x2c8ef30
int PlayerDiplomacy::GetMaxAllianceLevel() const {
    if (m_pkPlayerDiplomacy) {
        int highest = 0;
        const auto player = m_pkPlayerDiplomacy->GetPlayer().GetID();
        for (auto* const& other : GameCore::Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (!other || other->GetID() == player) continue;
            const int level = m_pkPlayerDiplomacy->GetAllianceLevelWithPlayer(other->GetID());
            if (level == 0) continue;
            highest = highest == 0 ? level : Platform::Max(highest, level);
        }
        return highest;
    }
    return 0;
}

// Linux XP2 RVA 0x2c8f020
float PlayerDiplomacy::GetAverageAllianceLevel() const {
    if (m_pkPlayerDiplomacy) {
        float alliances = 0.0f;
        int total = 0;
        const auto player = m_pkPlayerDiplomacy->GetPlayer().GetID();
        for (auto* const& other : GameCore::Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (!other || other->GetID() == player) continue;
            const int level = m_pkPlayerDiplomacy->GetAllianceLevelWithPlayer(other->GetID());
            if (level != 0) alliances += 1.0f;
            total += level;
        }
        return alliances == 0.0f ? 0.0f : total / alliances;
    }
    return 0.0f;
}

} // namespace GameCore::Exports
