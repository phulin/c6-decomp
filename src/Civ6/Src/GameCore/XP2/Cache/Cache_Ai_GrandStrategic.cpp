#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706410
GrandStrategic::GrandStrategic(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27065f0
void GrandStrategic::Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry &, bool) {}

// Linux XP2 RVA 0x2706600
void GrandStrategic::Update(const GameCore::Cache::AiGrandStrategic::EventStream::Entry & kEventData, bool) {
    m_kValues = kEventData.m_kValues;
}

GrandStrategic::~GrandStrategic() = default;
}

void GameCore::Cache::AI::GrandStrategic::Uninitialize() {
}

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706430
void GrandStrategic::Initialize(const GameCore::AI::GrandStrategic* pkSource, bool) { Update(pkSource, false); }

// Linux XP2 RVA 0x2706440
void GrandStrategic::Update(const GameCore::AI::GrandStrategic* pkAI, bool) {
    if (m_pkParent->WasEverAlive()) Fill(pkAI, m_kValues);
}

// Linux XP2 RVA 0x2706480
void GrandStrategic::Initialize(const GameCore::AI::CultureAi* pkSource, bool) { Update(pkSource, false); }

// Linux XP2 RVA 0x2706490
void GrandStrategic::Update(const GameCore::AI::CultureAi* pkAI, bool) {
    if (m_pkParent->WasEverAlive()) Fill(pkAI, m_kValues);
}

// Linux XP2 RVA 0x27064d0
void GrandStrategic::Initialize(const GameCore::AI::Research* pkSource, bool) { Update(pkSource, false); }

// Linux XP2 RVA 0x27064e0
void GrandStrategic::Update(const GameCore::AI::Research* pkAI, bool) {
    if (m_pkParent->WasEverAlive()) Fill(pkAI, m_kValues);
}

// Linux XP2 RVA 0x2706530
void GrandStrategic::Fill(const GameCore::AI::GrandStrategic* pkAI, Values& kValues) {
    pkAI->GetBestSettleLocations(15, 0, kValues.m_kVariants.BestSettlingSpots, kValues.m_kVariants.BestSettlingScores);
}

// Linux XP2 RVA 0x2706570
void GrandStrategic::Fill(const GameCore::AI::CultureAi* pkAI, Values& kValues) {
    pkAI->GetBestCivicsToResearch(2, 0, kValues.m_kVariants.BestCivicsToResearch, kValues.m_kVariants.BestCivicsScores);
}

// Linux XP2 RVA 0x27065b0
void GrandStrategic::Fill(const GameCore::AI::Research* pkAI, Values& kValues) {
    pkAI->GetBestTechsToResearch(2, 0, kValues.m_kVariants.BestTechsToResearch, kValues.m_kVariants.BestTechScores);
}

} // namespace GameCore::Cache::AI
