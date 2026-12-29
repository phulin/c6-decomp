#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/auto/GameCore/Types/Functions.inl"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2769f00
void Techs::Initialize(const GameCore::Game::Techs* pkGame, bool) { Fill(pkGame, m_kValues, C6_CACHE_FULL); }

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

// Linux XP2 RVA 0x2769ef0
bool Techs::Values::operator==(const Values& rhs) const { return m_vActiveTechNodes == rhs.m_vActiveTechNodes; }

// Linux XP2 RVA 0x2769ff0
void Techs::Update(const GameCore::Game::Techs* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, C6_CACHE_FULL);
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {
Techs::Techs() = default;
}

namespace GameCore::Cache::Game {
Techs::~Techs() = default;
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x276a0e0
int Techs::GetTechCost(GameCore::TechTypes eTech) const {
    return GameCore::Game::Techs::Get().GetTechCost(eTech, true);
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x276a070
bool Techs::HasTech(GameCore::TechTypes eTech) const {
    return GetTechNode(eTech);
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x276a0d0
uint Techs::GetNumTechs() const {
    return GameCore::Game::Techs::Get().GetNumTechs();
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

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

} // namespace GameCore::Cache::Game
