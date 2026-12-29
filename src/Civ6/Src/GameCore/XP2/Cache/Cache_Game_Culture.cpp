#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2746430
void Culture::Initialize(const GameCore::Game::Culture* pkGame, bool) { Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy); }

// Linux XP2 RVA 0x2746440
void Culture::Fill(const GameCore::Game::Culture* pkGame, Values& kValues, bool) {
    if (!pkGame) return;
    kValues.m_vActiveCivicNodes.resize(pkGame->GetNumCivics());
    auto* pkNode = kValues.m_vActiveCivicNodes.data();
    for (const auto eType : *pkGame) {
        if (const auto* pkSource = pkGame->GetCivicNode(eType)) {
            pkNode->m_eType = pkSource->GetType();
            pkNode->m_xCost = pkSource->GetCost();
            pkNode->m_vPrereqs = pkSource->GetPrereqs();
            ++pkNode;
        }
    }
}

// Linux XP2 RVA 0x2746420
bool Culture::Values::operator==(const Values& rhs) const { return m_vActiveCivicNodes == rhs.m_vActiveCivicNodes; }

// Linux XP2 RVA 0x2746520
void Culture::Update(const GameCore::Game::Culture* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy);
}

Culture::Culture() = default;
}

namespace GameCore::Cache::Game {
Culture::~Culture() = default;
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x27465f0
int Culture::GetCivicCost(GameCore::CivicTypes eCivic) const {
    return GameCore::Game::Culture::Get().GetCivicCost(eCivic, true);
}

// Linux XP2 RVA 0x27465b0
bool Culture::HasCivic(GameCore::CivicTypes eCivic) const {
    return GameCore::Game::Culture::Get().HasCivic(eCivic);
}

// Linux XP2 RVA 0x27465d0
uint Culture::GetNumCivics() const {
    return GameCore::Game::Culture::Get().GetNumCivics();
}

// Linux XP2 RVA 0x2746510
void Culture::Uninitialize() {}

// Linux XP2 RVA 0x2746550
void Culture::Check(const GameCore::Game::Culture* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, ::GameCore::Cache::FullCopy);
}

} // namespace GameCore::Cache::Game

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"

#ifdef _MSC_VER
namespace GameCore::Cache::Game {

const Culture::CivicNodeList& Culture::GetActiveCivicNodes() const { return m_kValues.m_vActiveCivicNodes; }

} // namespace GameCore::Cache::Game
#endif
