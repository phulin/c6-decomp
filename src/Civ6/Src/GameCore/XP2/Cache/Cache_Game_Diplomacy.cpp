#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "au/GameCore/Cache/Game/DiplomaticRelations.cpp.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2747190
void DiplomaticRelations::Initialize(const GameCore::Game::DiplomaticRelations* pkGame, bool) { Fill(pkGame, m_kValues, C6_CACHE_FULL); }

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
    Fill(pkGame, m_kValues, C6_CACHE_FULL);
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {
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

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x27473e0
int DiplomaticRelations::GetDenounceTimeLimit() {
    return m_kValues.m_vkGameSpeedCache.m_iDenounce;
}

// Linux XP2 RVA 0x27473d0
int DiplomaticRelations::GetMinPeaceDuration() {
    return m_kValues.m_vkGameSpeedCache.m_iMin_War_or_Peace;
}

} // namespace GameCore::Cache::Game

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
namespace GameCore::Cache::Game {

::String::Basic DiplomaticRelations::GetAllianceBenefitsString(AllianceTypes type, int level, bool previous) const {
    const int levels = GameCore::Context::Globals::GetParameters()->ALLIANCE_LEVEL_COUNT();
    if (static_cast<int>(type) < 0 || level < 1 || level > levels) return {};
    const uint index = static_cast<uint>(type) * levels + level - 1;
    if (index >= m_kValues.m_vkCurrentCache.size()) return {};
    const auto& entry = m_kValues.m_vkCurrentCache.at(index);
    return previous ? entry.m_sAllEffectsText : entry.m_sSingleEffectsText;
}

::String::Basic DiplomaticRelations::GetGrievanceChangeTooltip(PlayerTypes target, PlayerTypes initiator) {
    return GameCore::Game::DiplomaticRelations::Edit().GetGrievanceChangeTooltip(target, initiator);
}

} // namespace GameCore::Cache::Game
#endif
