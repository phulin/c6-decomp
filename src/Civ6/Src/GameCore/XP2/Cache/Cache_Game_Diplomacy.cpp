#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2747190
void DiplomaticRelations::Initialize(const GameCore::Game::DiplomaticRelations* pkGame, bool) { Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy); }

// Linux XP2 RVA 0x27471a0
void DiplomaticRelations::Fill(const GameCore::Game::DiplomaticRelations* pkGame, Values& kValues, bool) {
    constexpr auto SCALING = static_cast<GameSpeed_ScalingTypes>(0xafc894aa);
    kValues.m_vkGameSpeedCache.m_iMin_War_or_Peace =
        Rules::Economic::Get().AdjustForGameSpeed(GameCore::Context::Globals::GetParameters()->DIPLOMACY_PEACE_MIN_TURNS(), SCALING);
    kValues.m_vkGameSpeedCache.m_iDenounce =
        Rules::Economic::Get().AdjustForGameSpeed(GameCore::Context::Globals::GetParameters()->DIPLOMACY_DENOUNCE_TIME_LIMIT(), SCALING);

    const uint uiLevels = GameCore::Context::Globals::GetParameters()->ALLIANCE_LEVEL_COUNT();
    const uint uiCount = Definitions::GetAllianceDefinitions().GetCount() * uiLevels;
    kValues.m_vkCurrentCache.resize(uiCount);
    auto* pkEntry = kValues.m_vkCurrentCache.data();
    for (uint i = 0; i < uiCount; ++i, ++pkEntry) {
        pkEntry->m_eAlliance = static_cast<AllianceTypes>(i / uiLevels);
        pkEntry->m_iLevel = i - i / uiLevels * uiLevels + 1;
        pkGame->GetAllianceTypeLevelEffectText(pkEntry->m_sAllEffectsText, pkEntry->m_eAlliance, pkEntry->m_iLevel, true);
        pkGame->GetAllianceTypeLevelEffectText(pkEntry->m_sSingleEffectsText, pkEntry->m_eAlliance, pkEntry->m_iLevel, false);
    }
}

// Linux XP2 RVA 0x27472c0
void DiplomaticRelations::Update(const GameCore::Game::DiplomaticRelations* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy);
}

DiplomaticRelations::DiplomaticRelations() = default;
}

namespace GameCore::Cache::Game {
DiplomaticRelations::~DiplomaticRelations() = default;
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2747420
int DiplomaticRelations::GetGrievanceChangePerTurn(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator) {
    return GameCore::Game::DiplomaticRelations::Edit().GetGrievanceChangePerTurn(eTarget, eInitiator);
}

// Linux XP2 RVA 0x27473f0
const GameCore::Cache::Game::GrievanceLogItem * DiplomaticRelations::GetGrievanceLogEntryByIndex(int iIndex) const {
    return GameCore::Game::DiplomaticRelations::Get().GetGrievanceLogEntryByIndex(iIndex);
}

// Linux XP2 RVA 0x2747410
int DiplomaticRelations::GetNumGrievanceLogEntries() const {
    return GameCore::Game::DiplomaticRelations::Get().GetNumGrievanceLogEntries();
}

// Linux XP2 RVA 0x27473e0
int DiplomaticRelations::GetDenounceTimeLimit() {
    return m_kValues.m_vkGameSpeedCache.m_iDenounce;
}

// Linux XP2 RVA 0x27473d0
int DiplomaticRelations::GetMinPeaceDuration() {
    return m_kValues.m_vkGameSpeedCache.m_iMin_War_or_Peace;
}


// Linux XP2 RVA 0x2747340
::String::Basic DiplomaticRelations::GetAllianceBenefitsString(AllianceTypes eAlliance, int iLevel, bool bIncludePrevious) const {
    const int iAllianceLevels = GameCore::Context::Globals::GetParameters()->ALLIANCE_LEVEL_COUNT();

    if (iLevel > iAllianceLevels || eAlliance == AllianceTypes::NO_ALLIANCE || eAlliance * iAllianceLevels + iLevel > static_cast<int>(m_kValues.m_vkCurrentCache.size()) || iLevel < 1 || eAlliance < 0) {
        return ::String::Basic();
    }

    if (bIncludePrevious) {
        return m_kValues.m_vkCurrentCache.at(eAlliance * iAllianceLevels + iLevel - 1).m_sAllEffectsText;
    }

    return m_kValues.m_vkCurrentCache.at(eAlliance * iAllianceLevels + iLevel - 1).m_sSingleEffectsText;
}

::String::Basic DiplomaticRelations::GetGrievanceChangeTooltip(PlayerTypes target, PlayerTypes initiator) {
    return GameCore::Game::DiplomaticRelations::Edit().GetGrievanceChangeTooltip(target, initiator);
}


// Linux XP2 RVA 0x27472b0
void DiplomaticRelations::Uninitialize() {}

// Linux XP2 RVA 0x27472f0
void DiplomaticRelations::Check(const GameCore::Game::DiplomaticRelations* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, ::GameCore::Cache::FullCopy);
}

} // namespace GameCore::Cache::Game
