#include "GameCore/FixedPoint.hpp"
#include "GameCore/Functions.hpp"
#include "auto/GameCore/Cache/Player/Techs.inl"
#include "GameCore/TechTypes.hpp"
#include "auto/GameCore/Player/Techs.inl"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerTechs.hpp"
#include "GameCore/Cache/Player/Techs.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/PlayerTechs/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/PlayerTechs.cpp.h"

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

}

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

} // namespace GameCore::Exports

namespace GameCore::Exports {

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
