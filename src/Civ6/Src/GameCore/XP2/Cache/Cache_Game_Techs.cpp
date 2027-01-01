#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "EASTL/vector.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2769ef0
bool Techs::Values::operator==(const Values& rhs) const { return m_vActiveTechNodes == rhs.m_vActiveTechNodes; }

// Linux XP2 RVA 0x2769f00
void Techs::Initialize(const GameCore::Game::Techs* pkGame, bool) { Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy); }

// Linux XP2 RVA 0x2769fe0
void Techs::Uninitialize() {}

// Linux XP2 RVA 0x2769ff0
void Techs::Update(const GameCore::Game::Techs* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy);
}

// Linux XP2 RVA 0x276a070
bool Techs::HasTech(GameCore::TechTypes eTech) const {
    if (eTech != static_cast<GameCore::TechTypes>(-1)) {
        const int iIndex = static_cast<int>(GameCore::Types::GetIndex(eTech));
        if (iIndex >= 0 && iIndex < static_cast<int>(m_kValues.m_vActiveTechNodes.size())) {
            if (m_kValues.m_vActiveTechNodes.at(static_cast<unsigned int>(iIndex)).m_eType == eTech) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2769f10
void Techs::Fill(const GameCore::Game::Techs* pkGame, Values& kValues, bool) {
    if (!pkGame) return;
    kValues.m_vActiveTechNodes.resize(pkGame->GetNumTechs());
    auto* pkNode = kValues.m_vActiveTechNodes.data();
    for (const auto eType : *pkGame) {
        if (const auto* pkSource = pkGame->GetTechNode(eType)) {
            pkNode->m_eType = pkSource->GetType();
            pkNode->m_xCost = pkSource->GetCost();
            pkNode->m_vPrereqs = pkSource->GetPrereqs();
            ++pkNode;
        }
    }
}

// Linux XP2 RVA 0x276a020
void Techs::Check(const GameCore::Game::Techs* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, ::GameCore::Cache::FullCopy);
}

// Linux XP2 RVA 0x276a080
const GameCore::Cache::Game::Techs::TechNode * Techs::GetTechNode(GameCore::TechTypes eTech) const {
    if (eTech != static_cast<GameCore::TechTypes>(-1)) {
        const auto index = GameCore::Types::GetIndex(eTech);
        if (static_cast<int>(index) >= 0 && static_cast<int>(index) < m_kValues.m_vActiveTechNodes.size()) {
            auto& at2 = m_kValues.m_vActiveTechNodes.at(static_cast<unsigned int>(index));
            if (at2.m_eType != eTech) return nullptr;
            return &at2;
        }
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x276a0d0
uint Techs::GetNumTechs() const {
    return GameCore::Game::Techs::Get().GetNumTechs();
}

Techs::Techs() = default;

Techs::~Techs() = default;

// Linux XP2 RVA 0x276a0e0
int Techs::GetTechCost(GameCore::TechTypes eTech) const {
    return GameCore::Game::Techs::Get().GetTechCost(eTech, true);
}

const Techs::TechNodeList& Techs::GetActiveTechNodes() const { return m_kValues.m_vActiveTechNodes; }

} // namespace GameCore::Cache::Game
