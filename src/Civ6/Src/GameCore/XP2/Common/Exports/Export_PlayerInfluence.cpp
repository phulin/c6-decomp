#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerInfluence.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerInfluence_Reflection.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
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
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerInfluence.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fc50
PlayerInfluence::PlayerInfluence(GameCore::Player::Influence * pkInfluence)
    : m_pkPlayerInfluence(pkInfluence), m_pkCachePlayerInfluence(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fc90
PlayerInfluence::PlayerInfluence(const GameCore::Cache::Player::Influence * pkInfluence)
    : m_pkPlayerInfluence(nullptr), m_pkCachePlayerInfluence(pkInfluence), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fd40
void PlayerInfluence::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fc30
void PlayerInfluence::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8fc40
void * PlayerInfluence::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8fce0
void * PlayerInfluence::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerInfluence1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerInfluence1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fd50
bool PlayerInfluence::CanGiveInfluence() const {
    if (m_pkPlayerInfluence) return m_pkPlayerInfluence->CanGiveInfluence();
    return m_pkCachePlayerInfluence->CanGiveInfluence();
}

// Linux XP2 RVA 0x2c8fe30
bool PlayerInfluence::CanReceiveInfluence() const {
    if (m_pkPlayerInfluence) return m_pkPlayerInfluence->CanReceiveInfluence();
    return m_pkCachePlayerInfluence->CanReceiveInfluence();
}

// Linux XP2 RVA 0x2c8feb0
void PlayerInfluence::FillCache(GameCore::PlayerInfluence::Reflection::Variants1 * pkBuffer) {
    GameCore::Cache::Player::Influence::Fill(m_pkPlayerInfluence, pkBuffer);
}

// Linux XP2 RVA 0x2c8fe90
int PlayerInfluence::GetMostTokensReceived() const {
    if (m_pkPlayerInfluence) return m_pkPlayerInfluence->GetMostTokensReceived();
    return m_pkCachePlayerInfluence->GetMostTokensReceived();
}

// Linux XP2 RVA 0x2c8fdd0
int PlayerInfluence::GetPointsThreshold() const {
    if (m_pkPlayerInfluence) return m_pkPlayerInfluence->GetPointsThreshold();
    return m_pkCachePlayerInfluence->GetPointsThreshold();
}

// Linux XP2 RVA 0x2c8fe50
GameCore::PlayerTypes PlayerInfluence::GetSuzerain() const {
    if (m_pkPlayerInfluence) return m_pkPlayerInfluence->GetSuzerain();
    return m_pkCachePlayerInfluence->GetSuzerain();
}

// Linux XP2 RVA 0x2c8fdf0
int PlayerInfluence::GetTokensPerThreshold() const {
    if (m_pkPlayerInfluence) return m_pkPlayerInfluence->GetTokensPerThreshold();
    return m_pkCachePlayerInfluence->GetTokensPerThreshold();
}

// Linux XP2 RVA 0x2c8fe70
int PlayerInfluence::GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const {
    if (m_pkPlayerInfluence) return m_pkPlayerInfluence->GetTokensReceived(eFromPlayer);
    return m_pkCachePlayerInfluence->GetTokensReceived(eFromPlayer);
}

// Linux XP2 RVA 0x2c8fe10
int PlayerInfluence::GetTokensToGive() const {
    if (m_pkPlayerInfluence) return m_pkPlayerInfluence->GetTokensToGive();
    return m_pkCachePlayerInfluence->GetTokensToGive();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fd70
GameCore::FixedPoint PlayerInfluence::GetPointsEarned() const {
    if (m_pkPlayerInfluence) return m_pkPlayerInfluence->GetPointsEarned();
    return m_pkCachePlayerInfluence->GetPointsEarned();
}

// Linux XP2 RVA 0x2c8fda0
GameCore::FixedPoint PlayerInfluence::GetPointsPerTurn() const {
    if (m_pkPlayerInfluence) return m_pkPlayerInfluence->GetPointsPerTurn();
    return m_pkCachePlayerInfluence->GetPointsPerTurn();
}

} // namespace GameCore::Exports
