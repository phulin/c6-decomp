#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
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
