#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dadb0
GreatPeoplePoints::GreatPeoplePoints(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27daf30
void GreatPeoplePoints::Update(const GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry & kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27daf40
GameCore::FixedPoint GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes eClass) const {
    return m_Variants.m_axPointsTotal[static_cast<int>(eClass)];
}

// Linux XP2 RVA 0x27daf60
GameCore::FixedPoint GreatPeoplePoints::GetPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const {
    return m_Variants.m_axPointsPerTurn[static_cast<int>(eClass)];
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
GreatPeoplePoints::~GreatPeoplePoints() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27daf80
bool GreatPeoplePoints::IsNoPatronageWith(GameCore::YieldTypes eYield) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetGreatPeoplePoints().IsNoPatronageWith(eYield);
}

} // namespace GameCore::Cache::Player

void GameCore::Cache::Player::GreatPeoplePoints::Uninitialize() {
}

#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/inc/Localization/String.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dadd0
void GreatPeoplePoints::Initialize(const GameCore::Player::GreatPeoplePoints* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27dade0
void GreatPeoplePoints::Update(const GameCore::Player::GreatPeoplePoints* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 kVariants;
        Fill(pkSource, &kVariants, C6_CACHE_FULL);
    }
    Fill(pkSource, &m_Variants, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x27dae60
void GreatPeoplePoints::Fill(const GameCore::Player::GreatPeoplePoints* pkSource,
                             GameCore::PlayerGreatPeoplePoints::Reflection::Variants1* pkBuffer, bool) {
    const int iCount = pkSource->m_axPointsTotal.get().size();
    pkBuffer->m_axPointsTotal.resize(iCount, 0);
    pkBuffer->m_axPointsPerTurn.resize(iCount, 0);
    for (int i = 0; i < iCount; ++i) {
        const auto eClass = static_cast<GreatPersonClassTypes>(i);
        pkBuffer->m_axPointsTotal[i] = pkSource->GetPointsTotal(eClass);
        pkBuffer->m_axPointsPerTurn[i] = pkSource->GetPointsEarnedThisTurn(eClass);
    }
}

} // namespace GameCore::Cache::Player
