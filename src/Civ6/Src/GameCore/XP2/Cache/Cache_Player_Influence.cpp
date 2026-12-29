#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27de5b0
Influence::Influence(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27de760
void Influence::Update(const GameCore::Cache::PlayerInfluence::EventStream::Entry & kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
}

// Linux XP2 RVA 0x27de770
bool Influence::CanGiveInfluence() const {
    return m_Variants.m_bCanGiveInfluence;
}

// Linux XP2 RVA 0x27de780
bool Influence::CanGiveTokensToPlayer(GameCore::PlayerTypes eToPlayer) const {
    return m_Variants.m_abCanGiveInfluenceToPlayer[static_cast<int>(eToPlayer)];
}

// Linux XP2 RVA 0x27de7e0
int Influence::GetPointsThreshold() const {
    return m_Variants.m_iPointsThreshold;
}

// Linux XP2 RVA 0x27de7f0
int Influence::GetTokensPerThreshold() const {
    return m_Variants.m_iTokensPerThreshold;
}

// Linux XP2 RVA 0x27de800
int Influence::GetTokensToGive() const {
    return m_Variants.m_iTokensToGive;
}

// Linux XP2 RVA 0x27de8d0
bool Influence::CanReceiveInfluence() const {
    return m_Variants.m_bCanReceiveInfluence;
}

// Linux XP2 RVA 0x27de8e0
GameCore::PlayerTypes Influence::GetSuzerain() const {
    return m_Variants.m_eSuzerainPlayer;
}

// Linux XP2 RVA 0x27de8f0
bool Influence::IsSuzerainUniqueBonusDisabled() const {
    return m_Variants.m_bIsSuzerainUniqueBonusDisabled;
}

// Linux XP2 RVA 0x27de900
int Influence::GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const {
    return m_Variants.m_aiTokensReceived[static_cast<int>(eFromPlayer)];
}

// Linux XP2 RVA 0x27de920
int Influence::GetMostTokensReceived() const {
    return m_Variants.m_iMostTokensReceived;
}

// Linux XP2 RVA 0x27de930
int Influence::GetLevyTurnCounter() const {
    return m_Variants.m_iLevyTurnCounter;
}

// Linux XP2 RVA 0x27de940
int Influence::GetLevyTurnLimit() const {
    return m_Variants.m_iLevyTurnLimit;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27de7a0
GameCore::FixedPoint Influence::GetPointsEarned() const {
    return m_Variants.m_xPointsEarned;
}

// Linux XP2 RVA 0x27de7c0
GameCore::FixedPoint Influence::GetPointsPerTurn() const {
    return m_Variants.m_xPointsPerTurn;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27de810
bool Influence::CanLevyMilitary(GameCore::PlayerTypes subjectPlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetInfluence().CanLevyMilitary(subjectPlayer);
}

// Linux XP2 RVA 0x27de840
int Influence::GetLevyMilitaryCost(GameCore::PlayerTypes subjectPlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetInfluence().GetLevyMilitaryCost(subjectPlayer);
}

// Linux XP2 RVA 0x27de870
bool Influence::IsGivingTokensConsidered() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetInfluence().IsGivingTokensConsidered();
}

// Linux XP2 RVA 0x27de8a0
void Influence::SetGivingTokensConsidered(bool bConsidered) {
    GameCore::Context::Globals::EditPlayer(m_pkPlayer->GetID()).EditInfluence().SetGivingTokensConsidered(bConsidered);
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

Influence::~Influence() = default;

} // namespace GameCore::Cache::Player

void GameCore::Cache::Player::Influence::Uninitialize() {
}

#include "Reconstruction/inc/Localization/String.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27de5d0
void Influence::Initialize(const GameCore::Player::Influence* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27de5e0
void Influence::Update(const GameCore::Player::Influence* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::PlayerInfluence::Reflection::Variants1 kVariants;
        Fill(pkSource, &kVariants);
    }
    Fill(pkSource, &m_Variants);
}

// Linux XP2 RVA 0x27de640
void Influence::Fill(const GameCore::Player::Influence* pkInfluence, GameCore::PlayerInfluence::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_bCanGiveInfluence = pkInfluence->CanGiveInfluence();
    pkBuffer->m_xPointsEarned = pkInfluence->GetPointsEarned();
    pkBuffer->m_xPointsPerTurn = pkInfluence->GetPointsPerTurn();
    pkBuffer->m_iPointsThreshold = pkInfluence->GetPointsThreshold();
    pkBuffer->m_iTokensPerThreshold = pkInfluence->GetTokensPerThreshold();
    pkBuffer->m_iTokensToGive = pkInfluence->GetTokensToGive();
    pkBuffer->m_bCanReceiveInfluence = pkInfluence->CanReceiveInfluence();
    pkBuffer->m_eSuzerainPlayer = pkInfluence->GetSuzerain();
    pkBuffer->m_bIsSuzerainUniqueBonusDisabled = pkInfluence->IsSuzerainUniqueBonusDisabled();
    pkBuffer->m_iMostTokensReceived = pkInfluence->GetMostTokensReceived();
    pkBuffer->m_iLevyTurnCounter = pkInfluence->GetLevyTurnCounter();
    pkBuffer->m_iLevyTurnLimit = pkInfluence->GetLevyTurnLimit();
    for (int i = 0; i < 64; ++i) {
        const auto ePlayer = static_cast<PlayerTypes>(i);
        pkBuffer->m_aiTokensReceived[i] = pkInfluence->GetTokensReceived(ePlayer);
        pkBuffer->m_abCanGiveInfluenceToPlayer[i] = pkInfluence->CanGiveTokensToPlayer(ePlayer);
    }
}

} // namespace GameCore::Cache::Player
