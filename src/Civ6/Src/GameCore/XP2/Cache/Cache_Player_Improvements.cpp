#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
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
