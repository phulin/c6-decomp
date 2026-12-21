#include "GameCore/Player/ComponentID.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ExplorationInfo.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "RecycledIDContainer.hpp"

// Linux XP2 RVA 0x21a8f80
bool GameCore::AI::Targets::IsInitialized() const {
    return m_Initialized;
}

// Linux XP2 RVA 0x21a9150
void GameCore::AI::Targets::InitializePostLoad() {
}

namespace GameCore::AI {

// Linux XP2 RVA 0x213ce60
const char * Targets::TargetName(const GameCore::AI::AiTargetType & type) {
    return Definitions::GetTargetTypeDefinitions().At(unsigned(type))->GetTargetType();
}

// Linux XP2 RVA 0x21ab6f0
GameCore::AI::CivKnowledge & Targets::EditKnowledgeBase() {
    return m_knowledgeBase.edit();
}

// Linux XP2 RVA 0x21ab700
float Targets::GetRegionPercentRevealed(GameCore::IDType regionId) const {
    const auto it = m_mapVisibility.find(regionId);
    if (it == m_mapVisibility.end()) return 0.0f;
    return static_cast<float>(it->second.CellsRevealed) / static_cast<float>(it->second.NumCells);
}

// Linux XP2 RVA 0x21ab790
float Targets::GetAreaPercentRevealed(GameCore::IDType areaId) const {
    const auto it = m_mapAreaVisibility.find(areaId);
    if (it == m_mapAreaVisibility.end()) return 0.0f;
    return static_cast<float>(it->second.CellsRevealed) / static_cast<float>(it->second.NumCells);
}

// Linux XP2 RVA 0x21ab820
int Targets::NumNotVisibleTiles() const {
    unsigned count = 0;
    for (const auto& entry : m_mapAreaVisibility)
        count += entry.second.NumCells - entry.second.CellsVisible;
    return int(count);
}

// Linux XP2 RVA 0x21ab8b0
int Targets::NumUnrevealedTiles() const {
    unsigned count = 0;
    for (const auto& entry : m_mapAreaVisibility)
        count += entry.second.NumCells - entry.second.CellsRevealed;
    return int(count);
}

// Linux XP2 RVA 0x21a8d50
Targets::~Targets() = default;

} // namespace GameCore::AI

// Linux XP2 RVA 0x213c9c0
int GameCore::AI::Targets::GetReleaseTurn() const { return m_releaseTurn.get(); }

// Linux XP2 RVA 0x21aa8a0
const GameCore::AI::CivKnowledge & GameCore::AI::Targets::GetKnowledgeBase() const { return m_knowledgeBase.get(); }

// Linux XP2 RVA 0x2171630
const ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Targets::GetOperationStartPoints() const { return m_operationStartPoints.get(); }

// Linux XP2 RVA 0x20def40
const GameCore::AI::TargetList & GameCore::AI::Targets::GetTargetList() const { return m_targets.get(); }

namespace GameCore::AI {

// Linux XP2 RVA 0x21a8570
void Targets::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_TARGETS}.GetBits()
        : UINT32_MAX);
    m_knowledgeBase.edit().InitLogging();
}

// Linux XP2 RVA 0x21ab6b0
void Targets::PlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes) {
    if (pkPlayer) m_knowledgeBase.edit().IntroducePlayer(pkPlayer->GetID());
}

} // namespace GameCore::AI
