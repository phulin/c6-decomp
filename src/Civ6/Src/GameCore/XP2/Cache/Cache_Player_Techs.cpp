#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs_EventStream.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTechs_Reflection.h"

#include <cstring>

#include "EASTL/vector.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

namespace GameCore::Cache::Player {

bool Techs::IsResearchingTech(TechTypes tech) const {
    const auto& queue = m_kValues.m_kResearchQueue;
    if (queue.empty()) return false;
    return queue.front() == tech;
}

// Linux XP2 RVA 0x27ec5d0
Techs::Techs(GameCore::Cache::Player::Instance* pkPlayer) : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27ec620
void Techs::Initialize(const GameCore::Player::Techs* pkSource, bool bInitializeChildObjects) { Update(pkSource, bInitializeChildObjects, false); }

// Linux XP2 RVA 0x27ec6a0
void Techs::Uninitialize() {
    m_kValues.m_kResearchQueue.clear();
}

// Linux XP2 RVA 0x27ec630
void Techs::Update(const GameCore::Player::Techs* pkTechs, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkTechs, m_kValues);
    Fill(pkTechs, m_kValues, bUpdateChildObjects);
    GetTurnsLeftForTechs(pkTechs, m_TurnsLeftForTech, m_kValues.m_ScienceYield.Value());
}

// Linux XP2 RVA 0x27ec9d0
void Techs::Update(const GameCore::Cache::PlayerTechs::EventStream::Entry& kEventData, bool) {
    m_kValues.m_kResearchQueue = kEventData.m_kValues.m_kResearchQueue;
    m_kValues.m_kVariants = kEventData.m_kValues.m_kVariants;
    m_kValues.m_abBoostTriggered = kEventData.m_kValues.m_abBoostTriggered;
    m_kValues.m_abCanTriggerBoost = kEventData.m_kValues.m_abCanTriggerBoost;
    m_kValues.m_abHasTech = kEventData.m_kValues.m_abHasTech;
    m_kValues.m_abTechRevealed = kEventData.m_kValues.m_abTechRevealed;
    m_kValues.m_axResearchProgress = kEventData.m_kValues.m_axResearchProgress;
    m_kValues.m_ScienceYield = kEventData.m_kValues.m_ScienceYield;
    m_TurnsLeftForTech = kEventData.m_TurnsLeftForTech;
}

// Linux XP2 RVA 0x27eca90
std::string Techs::GetScienceYieldToolTip() const {
    return m_kValues.m_ScienceYield.GenerateToolTip();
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

// Linux XP2 RVA 0x27ecab0
void Techs::Fill(const GameCore::Player::Techs* pkTechs, GameCore::PlayerTechs::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_eCurrentResearch = pkTechs->GetResearchingTech();
    pkBuffer->m_iTurnsLeft = pkTechs->GetTurnsLeft();
}

// Linux XP2 RVA 0x27ec6b0
void Techs::Check(const GameCore::Player::Techs* pkTechs, const Values& kValues) {
    Values kCurrent;
    Fill(pkTechs, kCurrent, ::GameCore::Cache::FullCopy);
    const auto sOld = kValues.m_ScienceYield.GenerateToolTip();
    const auto sNew = kCurrent.m_ScienceYield.GenerateToolTip();
}

// Linux XP2 RVA 0x27ec950
void Techs::GetTurnsLeftForTechs(const GameCore::Player::Techs* pkTechs, std::vector<int>& rTurnsLeftForTech,
                                 FixedPoint xScienceYield) {
    const uint uiTechs = GameCore::Game::Techs::Get().GetNumTechs();
    rTurnsLeftForTech.resize(uiTechs);
    for (uint i = 0; i < uiTechs; ++i)
        rTurnsLeftForTech[i] = pkTechs->GetTurnsLeft(static_cast<TechTypes>(i), xScienceYield);
}

// Linux XP2 RVA 0x27ecb10
int Techs::GetResearchCost(GameCore::TechTypes eTech) const {
    if (eTech != static_cast<GameCore::TechTypes>(-1)) return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetTechs().GetResearchCost(eTech);
    return 0;
}

// Linux XP2 RVA 0x27ecb40
int Techs::GetTurnsLeft(GameCore::TechTypes eTech) const {
    const auto index = static_cast<int>(eTech);
    if (index < 0 || index >= static_cast<int>(m_TurnsLeftForTech.size())) return -1;
    return m_TurnsLeftForTech[index];
}

// Linux XP2 RVA 0x27ecb70
bool Techs::CanResearch(GameCore::TechTypes eTech) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetTechs().CanResearch(eTech);
}

Techs::~Techs() = default;

} // namespace GameCore::Cache::Player
