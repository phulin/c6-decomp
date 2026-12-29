#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include <cstring>

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2801430
Experience::Experience(GameCore::Cache::Unit::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2801520
void Experience::Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEntry, bool) {
    m_kValues.m_kVariants = kEntry.m_kValues.m_kVariants;
    m_kValues.m_abHasPromotion = kEntry.m_kValues.m_abHasPromotion;
}

// Linux XP2 RVA 0x28015b0
int Experience::GetExperiencePoints() const {
    return m_kValues.m_kVariants.m_iExperience;
}

// Linux XP2 RVA 0x28015c0
int Experience::GetExperienceForNextLevel() const {
    return m_kValues.m_kVariants.m_iExperienceForNextLevel;
}

// Linux XP2 RVA 0x28015d0
int Experience::GetLevel() const {
    return m_kValues.m_kVariants.m_iLevel;
}

// Linux XP2 RVA 0x2801650
GameCore::Cache::Unit::Instance * Experience::GetUnit() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2801660
const char * Experience::GetVeteranName() const {
    return m_kValues.m_kVariants.m_sVeteranName.c_str();
}

// Linux XP2 RVA 0x28015e0
void Experience::GetPromotions(GameCore::Cache::Unit::Experience::PromotionTypeArray & kPromotions) const {
    const auto* promotions = m_kValues.m_abHasPromotion.begin();
    const auto* promotionsEnd = m_kValues.m_abHasPromotion.end();
    if (promotions != promotionsEnd) {
        const auto count = promotionsEnd - promotions;
        std::size_t i = 0;
        do {
            if (promotions[i])
                kPromotions.push_back(static_cast<GameCore::UnitPromotionTypes>(i));
            ++i;
        } while (i != count);
    }
}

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

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

void Experience::Fill(const GameCore::Unit::Experience*, GameCore::UnitExperience::Reflection::Constants1*) {}

} // namespace GameCore::Cache::Unit
