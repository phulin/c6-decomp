#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706050
Diplomatic::Diplomatic(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27061b0
void Diplomatic::Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool) {
    m_kValues = kEventData.m_kAIValues;
}

// Linux XP2 RVA 0x27061d0
int Diplomatic::GetDiplomaticStateIndex(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_iDiplomaticStateIndex[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x27061f0
int Diplomatic::GetDiplomaticScore(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_iDiplomaticScore[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x2706280
GameCore::AI::DiplomaticThreat Diplomatic::GetThreatFrom(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_iKnownThreat[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x27062a0
GameCore::AI::DiplomaticTrust Diplomatic::GetTrustFrom(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_iKnownTrust[static_cast<int>(ePlayer)];
}

} // namespace GameCore::Cache::AI

void GameCore::Cache::AI::Diplomatic::Uninitialize() {
}

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706210
std::vector<std::pair<FixedPointT<8>, Localization::String>, std::allocator<std::pair<FixedPointT<8>, Localization::String> > > Diplomatic::GetDiplomaticModifiers(GameCore::PlayerTypes player) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    auto diplomaticModifiers = GameCore::Context::Globals::GetPlayer(m_pkParent->GetID()).GetDiplomaticAI().GetDiplomaticModifiers(player);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return diplomaticModifiers;
}

} // namespace GameCore::Cache::AI

#include "CivTech/Libs/Types/Types_BaseMath.h"

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706060
void Diplomatic::Initialize(const GameCore::AI::Diplomatic* pkSource, bool) { Update(pkSource, false); }

// Linux XP2 RVA 0x2706070
void Diplomatic::Update(const GameCore::AI::Diplomatic* pkDiplomaticAI, bool) {
    if (m_pkParent->WasEverAlive()) Fill(pkDiplomaticAI, m_kValues);
}

// Linux XP2 RVA 0x27060c0
void Diplomatic::Fill(const GameCore::AI::Diplomatic* pkDiplomaticAI, Values& kValues) {
    if (!pkDiplomaticAI->GetPlayer() || !pkDiplomaticAI->GetPlayer()->IsInitialized()) return;
    auto& kVariants = kValues.m_kVariants;
    for (int i = 0; i < 64; ++i) {
        const auto ePlayer = static_cast<PlayerTypes>(i);
        kVariants.m_iDiplomaticScore[i] = pkDiplomaticAI->GetDiplomaticScore(ePlayer);
        kVariants.m_iDiplomaticStateIndex[i] = pkDiplomaticAI->GetDiplomaticStateIndex(ePlayer);
        kVariants.m_iKnownThreat[i] = pkDiplomaticAI->GetOpponentThreatRatingOfMe(ePlayer);
        kVariants.m_iKnownTrust[i] = pkDiplomaticAI->GetOpponentTrustRatingOfMe(ePlayer);
    }
}

} // namespace GameCore::Cache::AI
