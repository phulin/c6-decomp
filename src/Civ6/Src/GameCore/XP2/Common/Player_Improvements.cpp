#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/Improvements.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Improvements = 1;

// Linux XP2 RVA 0x2b1cd70
OStream& operator<<(OStream& stream, const GameCore::Player::Improvements& value) {
    stream << CurrentVersion_Player_Improvements;
    stream << value.m_aiImprovements;
    stream << value.m_uiImprovementArraySize;
    return stream;
}

// Linux XP2 RVA 0x2b1cdc0
IStream& operator>>(IStream& stream, GameCore::Player::Improvements& value) {
    int version;
    stream >> version;
    stream >> value.m_aiImprovements;
    stream >> value.m_uiImprovementArraySize;
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Player/Improvements.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1ce00
Improvements::Improvements(const GameCore::Player::Instance * player)
    : m_syncArchive(*this, "Player::Improvements", AutoVariable::GetSyncManager()),
      m_aiImprovements("m_aiImprovements", m_syncArchive),
      m_uiImprovementArraySize("m_uiImprovementArraySize", m_syncArchive) {}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1cff0
void Improvements::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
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
    for (int i = 0; i < plots.size(); ++i) {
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
    for (uint i = 0; i < plots.size(); ++i) {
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

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {
Improvements::~Improvements() = default;
}
