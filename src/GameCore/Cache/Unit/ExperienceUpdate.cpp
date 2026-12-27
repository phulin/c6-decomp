#include <cstring>
#include "GameCore/Cache/Unit/Experience.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "au/GameCore/Cache/Unit/ExperienceUpdate.cpp.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2801440
void Experience::Initialize(const GameCore::Unit::Experience* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x2801450
void Experience::Update(const GameCore::Unit::Experience* pkUnitExperience, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkUnitExperience, m_kValues);
    Fill(pkUnitExperience, m_kValues);
}

// Linux XP2 RVA 0x2801480
void Experience::Check(const GameCore::Unit::Experience* pkUnitExperience, const Values&) {
    Values kValues;
    Fill(pkUnitExperience, kValues);
}

// Linux XP2 RVA 0x28014d0
void Experience::Fill(const GameCore::Unit::Experience* pkUnitExperience, Values& kValues) {
    Fill(pkUnitExperience, &kValues.m_kVariants);
    const uint uiPromotions = pkUnitExperience->m_uiPromotionArraySize;
    kValues.m_abHasPromotion.resize(uiPromotions);
    std::memcpy(kValues.m_abHasPromotion.data(), pkUnitExperience->m_abPromotionsEarned.data(), uiPromotions * sizeof(bool));
}

// Linux XP2 RVA 0x2801550
void Experience::Fill(const GameCore::Unit::Experience* pkUnitExperience, GameCore::UnitExperience::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_iExperience = pkUnitExperience->GetExperiencePoints();
    pkBuffer->m_iExperienceForNextLevel = pkUnitExperience->GetExperienceForNextLevel();
    pkBuffer->m_iLevel = pkUnitExperience->GetLevel();
    pkBuffer->m_sVeteranName = pkUnitExperience->GetVeteranName();
}

// Linux XP2 RVA 0x28015a0
void Experience::Fill(const GameCore::Unit::Experience*, GameCore::UnitExperience::Reflection::Constants1*) {}

} // namespace GameCore::Cache::Unit
