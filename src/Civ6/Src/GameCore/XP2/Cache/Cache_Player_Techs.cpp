#include <cstring>
#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.parts/Queue.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameCore/Cache/Player/TechsUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ec620
void Techs::Initialize(const GameCore::Player::Techs* pkSource, bool bInitializeChildObjects) { Update(pkSource, bInitializeChildObjects, false); }

// Linux XP2 RVA 0x27ec630
void Techs::Update(const GameCore::Player::Techs* pkTechs, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkTechs, m_kValues);
    Fill(pkTechs, m_kValues, bUpdateChildObjects);
    GetTurnsLeftForTechs(pkTechs, m_TurnsLeftForTech, m_kValues.m_ScienceYield.Value());
}

// Linux XP2 RVA 0x27ec6b0
void Techs::Check(const GameCore::Player::Techs* pkTechs, const Values& kValues) {
    Values kCurrent;
    Fill(pkTechs, kCurrent, C6_CACHE_FULL);
    const auto sOld = kValues.m_ScienceYield.GenerateToolTip();
    const auto sNew = kCurrent.m_ScienceYield.GenerateToolTip();
}

// Linux XP2 RVA 0x27ec760
void Techs::Fill(const GameCore::Player::Techs* pkTechs, Values& kValues, bool) {
    const uint uiQueued = pkTechs->GetResearchQueue().GetSize();
    kValues.m_kResearchQueue.resize(uiQueued);
    std::memcpy(kValues.m_kResearchQueue.data(), pkTechs->GetResearchQueue().Front(), uiQueued * sizeof(TechTypes));
    Fill(pkTechs, &kValues.m_kVariants);

    const uint uiTechs = GameCore::Game::Techs::Get().GetNumTechs();
    kValues.m_abBoostTriggered.resize(uiTechs);
    std::memcpy(kValues.m_abBoostTriggered.data(), pkTechs->m_abBoostTriggered.get().data(), uiTechs * sizeof(bool));
    kValues.m_abCanTriggerBoost.resize(uiTechs);
    for (uint i = 0; i < uiTechs; ++i)
        kValues.m_abCanTriggerBoost[i] = pkTechs->CanTriggerBoost(static_cast<TechTypes>(i));
    kValues.m_abHasTech.resize(uiTechs);
    std::memcpy(kValues.m_abHasTech.data(), pkTechs->m_abHasTech.get().data(), uiTechs * sizeof(bool));
    kValues.m_abTechRevealed.resize(uiTechs);
    for (uint i = 0; i < uiTechs; ++i)
        kValues.m_abTechRevealed[i] = pkTechs->IsTechRevealed(static_cast<TechTypes>(i));
    kValues.m_axResearchProgress.resize(uiTechs);
    std::memcpy(static_cast<void*>(kValues.m_axResearchProgress.data()), pkTechs->m_axResearchProgress.get().data(),
                uiTechs * sizeof(FixedPoint));
    kValues.m_ScienceYield = pkTechs->CalculateScienceYield(true);
}

// Linux XP2 RVA 0x27ec950
void Techs::GetTurnsLeftForTechs(const GameCore::Player::Techs* pkTechs, std::vector<int>& rTurnsLeftForTech,
                                 FixedPoint xScienceYield) {
    const uint uiTechs = GameCore::Game::Techs::Get().GetNumTechs();
    rTurnsLeftForTech.resize(uiTechs);
    for (uint i = 0; i < uiTechs; ++i)
        rTurnsLeftForTech[i] = pkTechs->GetTurnsLeft(static_cast<TechTypes>(i), xScienceYield);
}

// Linux XP2 RVA 0x27ecab0
void Techs::Fill(const GameCore::Player::Techs* pkTechs, GameCore::PlayerTechs::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_eCurrentResearch = pkTechs->GetResearchingTech();
    pkBuffer->m_iTurnsLeft = pkTechs->GetTurnsLeft();
}

} // namespace GameCore::Cache::Player
