#include "FAutoVariableAccess.inl"
#include "GameCore/Player/PromiseData.hpp"
#include "c6elems.hpp"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/ParentPtr.inl"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1ce00
Improvements::Improvements(const GameCore::Player::Instance * player)
    : m_syncArchive(*this, "Player::Improvements", AutoVariable::GetSyncManager()),
      m_aiImprovements("m_aiImprovements", m_syncArchive),
      m_uiImprovementArraySize("m_uiImprovementArraySize", m_syncArchive) {}

// Linux XP2 RVA 0x2b1d570
const GameCore::Player::Instance & Improvements::GetPlayer() const { return *m_pPlayer; }

} // namespace GameCore::Player

#include "GameCore/Player/ComponentID.hpp"
#include "FAutoVariableDestructor.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1cf00
Improvements::~Improvements() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x27dcaf0
uint Improvements::GetImprovementPlotListSize() const {
    return m_aiImprovements.get().size();
}

// Linux XP2 RVA 0x2b1cff0
void Improvements::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b1cfb0
void Improvements::Reset() {
    m_aiImprovements.edit().clear();
    m_uiImprovementArraySize = 0u;
}

// Linux XP2 RVA 0x2b1cf40
void Improvements::Initialize(GameCore::Player::Instance * player) {
    m_pPlayer = player;
    Reset();
    m_syncArchive.SetID(ComponentID(GetPlayer().GetID(), 0, ComponentID::PLAYER_IMPROVEMENTS).GetBits());
}

// Linux XP2 RVA 0x2b1d000
void Improvements::AddImprovement(int iPlotID) {
    if (iPlotID < 0) return;
    const auto& plots = m_aiImprovements.get();
    bool found = false;
    for (size_t i = 0; i < plots.size(); ++i) {
        if (plots[i] == iPlotID) found = true;
    }
    if (!found) m_aiImprovements.edit().push_back(iPlotID);
}

// Linux XP2 RVA 0x2b1d090
void Improvements::RemoveImprovement(int iPlotID) {
    if (iPlotID < 0) return;
    auto it = m_aiImprovements.edit().begin();
    while (it != m_aiImprovements.edit().end()) {
        if (*it == iPlotID) it = m_aiImprovements.edit().erase(it);
        else ++it;
    }
}

// Linux XP2 RVA 0x2b1d180
bool Improvements::OwnsImprovementAtPlot(int iPlotID) const {
    const auto& plots = m_aiImprovements.get();
    for (size_t i = 0; i < plots.size(); ++i) {
        if (plots[i] == iPlotID) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b1d110
void Improvements::GetImprovementPlots(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer || uiBufferSize == 0) return;
    const auto& plots = m_aiImprovements.get();
    uint i = 0;
    do {
        if (i >= plots.size()) break;
        pkBuffer[i] = plots[i];
        ++i;
    } while (i < uiBufferSize);
}

// Linux XP2 RVA 0x2b1d1d0
bool Improvements::IsOccupiedByEnemy(int iPlotID) const {
    const auto& plots = m_aiImprovements.get();
    for (size_t i = 0; i < plots.size(); ++i) {
        if (plots[i] == iPlotID)
            return GameCore::Rules::Movement::Get().IsOccupiedByEnemy(m_pPlayer->GetID(), iPlotID, true);
    }
    return false;
}

// Linux XP2 RVA 0x2b1d270
GameCore::PlayerTypes Improvements::GetOccupyingPlayer(int iPlotID) const {
    GameCore::PlayerTypes ePlayer = GameCore::PlayerTypes::NO_PLAYER;
    const auto& plots = m_aiImprovements.get();
    for (size_t i = 0; i < plots.size(); ++i) {
        if (plots[i] != iPlotID) continue;

        const auto* map = GameCore::Context::Globals::GetMap();
        const auto* plot = map->GetPlot(iPlotID);
        if (!plot) continue;

        const auto& units = map->GetUnits().GetUnits(plot->GetLocation(), 0u);
        for (auto unit = units.begin(); unit != units.end(); ++unit) {
            const auto* instance = GameCore::Unit::CManager::GetUnit(*unit);
            if (instance && !instance->IsDelayedDeath()) ePlayer = instance->GetOwner();
        }
    }
    return ePlayer;
}

// Linux XP2 RVA 0x20e0990
const ImprovementPlotVec& Improvements::GetImprovementPlots() const {
    return m_aiImprovements.get();
}

} // namespace GameCore::Player
