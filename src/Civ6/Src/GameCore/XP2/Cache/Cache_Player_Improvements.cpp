#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dc9d0
Improvements::Improvements(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27dca60
void Improvements::Update(const GameCore::Cache::PlayerImprovements::EventStream::Entry & kEventData) {
    m_kValues = kEventData.m_kValues;
}

// Linux XP2 RVA 0x27dca70
void Improvements::GetImprovementPlots(GameCore::Cache::Player::Improvements::ImprovementLocationArray & kImprovements) const {
    const auto& plots = m_kValues.m_aiImprovements;
    for (unsigned int i = 0; i < plots.size(); ++i)
        kImprovements.push_back(plots[i]);
}

Improvements::~Improvements() = default;
}

void GameCore::Cache::Player::Improvements::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dc9f0
void Improvements::Initialize(const GameCore::Player::Improvements* pkSource) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27dca00
void Improvements::Update(const GameCore::Player::Improvements* pkSource, bool, bool) { Fill(pkSource, m_kValues); }

// Linux XP2 RVA 0x27dca20
void Improvements::Fill(const GameCore::Player::Improvements* pkSource, Values& kValues) {
    const uint uiCount = pkSource->GetImprovementPlotListSize();
    kValues.m_aiImprovements.resize(uiCount);
    pkSource->GetImprovementPlots(kValues.m_aiImprovements.data(), uiCount);
}

} // namespace GameCore::Cache::Player
