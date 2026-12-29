#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dadb0
GreatPeoplePoints::GreatPeoplePoints(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27daf30
void GreatPeoplePoints::Update(const GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry & kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
}

// Linux XP2 RVA 0x27daf40
GameCore::FixedPoint GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes eClass) const {
    return m_Variants.m_axPointsTotal[static_cast<int>(eClass)];
}

// Linux XP2 RVA 0x27daf60
GameCore::FixedPoint GreatPeoplePoints::GetPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const {
    return m_Variants.m_axPointsPerTurn[static_cast<int>(eClass)];
}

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

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dadd0
void GreatPeoplePoints::Initialize(const GameCore::Player::GreatPeoplePoints* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27dade0
void GreatPeoplePoints::Update(const GameCore::Player::GreatPeoplePoints* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 kVariants;
        Fill(pkSource, &kVariants, ::GameCore::Cache::FullCopy);
    }
    Fill(pkSource, &m_Variants, ::GameCore::Cache::FullCopy);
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
