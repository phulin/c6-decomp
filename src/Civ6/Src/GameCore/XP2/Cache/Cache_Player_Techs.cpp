#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTechs_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.inl"
#include <cstring>
#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"

#ifdef _MSC_VER
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#endif

namespace GameCore::Cache::Player {

#ifdef _MSC_VER
bool Techs::IsResearchingTech(TechTypes tech) const {
    const auto& queue = m_kValues.m_kResearchQueue;
    if (queue.empty()) return false;
    return queue.front() == tech;
}
#endif

// Linux XP2 RVA 0x27ec6a0
void Techs::Uninitialize() {
    m_kValues.m_kResearchQueue.clear();
}

// Linux XP2 RVA 0x27ec9d0
void Techs::Update(const GameCore::Cache::PlayerTechs::EventStream::Entry & event, bool) {
    const auto& values = event.m_kValues;
    m_kValues.m_kResearchQueue = values.m_kResearchQueue;
    m_kValues.m_kVariants = values.m_kVariants;
    m_kValues.m_abBoostTriggered = values.m_abBoostTriggered;
    m_kValues.m_abCanTriggerBoost = values.m_abCanTriggerBoost;
    m_kValues.m_abHasTech = values.m_abHasTech;
    m_kValues.m_abTechRevealed = values.m_abTechRevealed;
    m_kValues.m_axResearchProgress = values.m_axResearchProgress;
    m_TurnsLeftForTech = event.m_TurnsLeftForTech;
    m_kValues.m_ScienceYield = values.m_ScienceYield;
}

// Linux XP2 RVA 0x27ecb40
int Techs::GetTurnsLeft(GameCore::TechTypes eTech) const {
    const auto index = static_cast<int>(eTech);
    if (index < 0 || index >= static_cast<int>(m_TurnsLeftForTech.size())) return -1;
    return m_TurnsLeftForTech[index];
}

// Linux XP2 RVA 0x27ec5d0
Techs::Techs(GameCore::Cache::Player::Instance* pkPlayer) : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27ecb70
bool Techs::CanResearch(GameCore::TechTypes eTech) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetTechs().CanResearch(eTech);
}

// Linux XP2 RVA 0x27ecb10
int Techs::GetResearchCost(GameCore::TechTypes eTech) const {
    if (eTech != static_cast<GameCore::TechTypes>(-1)) return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetTechs().GetResearchCost(eTech);
    return 0;
}

// Linux XP2 RVA 0x27eca90
std::string Techs::GetScienceYieldToolTip() const {
    return m_kValues.m_ScienceYield.GenerateToolTip();
}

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
