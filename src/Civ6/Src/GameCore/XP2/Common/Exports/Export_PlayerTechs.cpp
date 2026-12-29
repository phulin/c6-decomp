#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTechs.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTechs_Reflection.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTechs_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTechs.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c905f0
PlayerTechs::PlayerTechs(GameCore::Player::Techs * pkTechs)
    : m_pkPlayerTechs(pkTechs), m_pkCachePlayerTechs(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90630
PlayerTechs::PlayerTechs(const GameCore::Cache::Player::Techs * pkTechs)
    : m_pkPlayerTechs(nullptr), m_pkCachePlayerTechs(pkTechs), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c906e0
void PlayerTechs::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c905d0
void PlayerTechs::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c905e0
void * PlayerTechs::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c90680
void * PlayerTechs::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerTechs1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerTechs1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90710
int PlayerTechs::CanResearch(GameCore::TechTypes eTech) const {
    return (m_pkPlayerTechs ? m_pkPlayerTechs->CanResearch(eTech) : m_pkCachePlayerTechs->CanResearch(eTech));
}

// Linux XP2 RVA 0x2c90b40
void PlayerTechs::FillCache(GameCore::PlayerTechs::Reflection::Variants1 * pkBuffer) const {
    GameCore::Cache::Player::Techs::Fill(m_pkPlayerTechs, pkBuffer);
}

// Linux XP2 RVA 0x2c90740
int PlayerTechs::GetResearchCost(GameCore::TechTypes eTech) const {
    if (m_pkPlayerTechs) return m_pkPlayerTechs->GetResearchCost(eTech);
    return m_pkCachePlayerTechs->GetResearchCost(eTech);
}

// Linux XP2 RVA 0x2c906f0
int PlayerTechs::GetTurnsLeft(GameCore::TechTypes eTech) const {
    if (m_pkPlayerTechs) return m_pkPlayerTechs->GetTurnsLeft(eTech);
    return m_pkCachePlayerTechs->GetTurnsLeft(eTech);
}

// Linux XP2 RVA 0x2c90850
bool PlayerTechs::HasTech(GameCore::TechTypes eType) const {
    if (m_pkPlayerTechs) return m_pkPlayerTechs->HasTech(eType);
    return m_pkCachePlayerTechs->HasTech(eType);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90790
void PlayerTechs::GetResearchQueue(GameCore::TechTypes * pkBuffer, uint uiBufferSize) const {
    if (m_pkPlayerTechs) {
        auto& researchQueue = m_pkPlayerTechs->GetResearchQueue();
        const auto size2 = researchQueue.GetSize();
        if ((size2 <= uiBufferSize ? researchQueue.GetSize() : uiBufferSize) != 0) {
            memcpy(pkBuffer, researchQueue.Front(), (size2 <= uiBufferSize ? researchQueue.GetSize() : uiBufferSize) << 2);
            return;
        }
        return;
    }
    auto& researchQueue2 = m_pkCachePlayerTechs->GetResearchQueue();
    const auto size3 = researchQueue2.size();
    if ((size3 <= uiBufferSize ? researchQueue2.size() : uiBufferSize) != 0) memcpy(pkBuffer, researchQueue2.data(), (size3 <= uiBufferSize ? researchQueue2.size() : uiBufferSize) << 2);
}

// Linux XP2 RVA 0x2c90760
uint PlayerTechs::GetResearchQueueSize() const {
    if (m_pkPlayerTechs) return m_pkPlayerTechs->GetResearchQueue().GetSize();
    return m_pkCachePlayerTechs->GetResearchQueue().size();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90870
void PlayerTechs::GetBoostList(bool * pkBuffer, uint uiBufferSize) const {
    if (m_pkPlayerTechs) {
        const auto size2 = m_pkPlayerTechs->m_abBoostTriggered.get().size();
        if ((size2 <= uiBufferSize ? m_pkPlayerTechs->m_abBoostTriggered.get().size() : uiBufferSize) != 0) {
            memcpy(pkBuffer, &m_pkPlayerTechs->m_abBoostTriggered.get().front(), (size2 <= uiBufferSize ? m_pkPlayerTechs->m_abBoostTriggered.get().size() : uiBufferSize));
            return;
        }
        return;
    }
    const auto size3 = m_pkCachePlayerTechs->m_kValues.m_abBoostTriggered.size();
    if ((size3 <= uiBufferSize ? m_pkCachePlayerTechs->m_kValues.m_abBoostTriggered.size() : uiBufferSize) != 0) memcpy(pkBuffer, &m_pkCachePlayerTechs->m_kValues.m_abBoostTriggered.front(), (size3 <= uiBufferSize ? m_pkCachePlayerTechs->m_kValues.m_abBoostTriggered.size() : uiBufferSize));
}

// Linux XP2 RVA 0x2c90820
uint PlayerTechs::GetBoostListSize() const {
    if (m_pkPlayerTechs) return m_pkPlayerTechs->m_abBoostTriggered.get().size();
    return m_pkCachePlayerTechs->m_kValues.m_abBoostTriggered.size();
}

// Linux XP2 RVA 0x2c90ab0
void PlayerTechs::GetResearchProgressList(GameCore::FixedPoint * pkBuffer, uint uiBufferSize) const {
    if (m_pkPlayerTechs) {
        const auto size2 = m_pkPlayerTechs->m_axResearchProgress.get().size();
        if ((size2 <= uiBufferSize ? m_pkPlayerTechs->m_axResearchProgress.get().size() : uiBufferSize) != 0) {
            memcpy(pkBuffer, &m_pkPlayerTechs->m_axResearchProgress.get().front(), (size2 <= uiBufferSize ? m_pkPlayerTechs->m_axResearchProgress.get().size() : uiBufferSize) << 2);
            return;
        }
        return;
    }
    const auto size3 = m_pkCachePlayerTechs->m_kValues.m_axResearchProgress.size();
    if ((size3 <= uiBufferSize ? m_pkCachePlayerTechs->m_kValues.m_axResearchProgress.size() : uiBufferSize) != 0) memcpy(pkBuffer, &m_pkCachePlayerTechs->m_kValues.m_axResearchProgress.front(), (size3 <= uiBufferSize ? m_pkCachePlayerTechs->m_kValues.m_axResearchProgress.size() : uiBufferSize) << 2);
}

// Linux XP2 RVA 0x2c90a80
uint PlayerTechs::GetResearchProgressListSize() const {
    if (m_pkPlayerTechs) return m_pkPlayerTechs->m_axResearchProgress.get().size();
    return m_pkCachePlayerTechs->m_kValues.m_axResearchProgress.size();
}

// Linux XP2 RVA 0x2c909f0
void PlayerTechs::GetResearchedList(bool * pkBuffer, uint uiBufferSize) const {
    if (m_pkPlayerTechs) {
        const auto size2 = m_pkPlayerTechs->m_abHasTech.get().size();
        if ((size2 <= uiBufferSize ? m_pkPlayerTechs->m_abHasTech.get().size() : uiBufferSize) != 0) {
            memcpy(pkBuffer, &m_pkPlayerTechs->m_abHasTech.get().front(), (size2 <= uiBufferSize ? m_pkPlayerTechs->m_abHasTech.get().size() : uiBufferSize));
            return;
        }
        return;
    }
    const auto size3 = m_pkCachePlayerTechs->m_kValues.m_abHasTech.size();
    if ((size3 <= uiBufferSize ? m_pkCachePlayerTechs->m_kValues.m_abHasTech.size() : uiBufferSize) != 0) memcpy(pkBuffer, &m_pkCachePlayerTechs->m_kValues.m_abHasTech.front(), (size3 <= uiBufferSize ? m_pkCachePlayerTechs->m_kValues.m_abHasTech.size() : uiBufferSize));
}

// Linux XP2 RVA 0x2c909c0
uint PlayerTechs::GetResearchedListSize() const {
    if (m_pkPlayerTechs) return m_pkPlayerTechs->m_abHasTech.get().size();
    return m_pkCachePlayerTechs->m_kValues.m_abHasTech.size();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

void PlayerTechs::GetCanTriggerBoostList(bool * pbList, uint uiListSize) const {
    if (m_pkPlayerTechs) {
        const uint size = uiListSize < m_pkPlayerTechs->m_abBoostTriggered.get().size() ? uiListSize : m_pkPlayerTechs->m_abBoostTriggered.get().size();
        if (size != 0) {
            for (uint i = 0; i < size; ++i) pbList[i] = m_pkPlayerTechs->CanTriggerBoost(static_cast<GameCore::TechTypes>(i));
        }
    } else {
        const uint size = uiListSize < m_pkCachePlayerTechs->m_kValues.m_abBoostTriggered.size() ? uiListSize : m_pkCachePlayerTechs->m_kValues.m_abBoostTriggered.size();
        if (size != 0) {
            for (uint i = 0; i < size; ++i) pbList[i] = m_pkCachePlayerTechs->CanTriggerBoost(static_cast<GameCore::TechTypes>(i));
        }
    }
}

} // namespace GameCore::Exports
