#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/GovernorTypes.hpp"
#include "GameCore/Player/Manager.hpp"
#include "auto/GameCore/Cache/Governor/Instance.inl"
#include "GameCore/Player/Operations/ResultsType.hpp"
#include "GameCore/GovernorPromotionTypes.hpp"
#include "auto/GameCore/Cache/Player/Governors.inl"
#include "auto/GameCore/Definition/Governor.inl"
#include "GameCore/Definitions/GetGovernorDefinitions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "auto/GameCore/Cache/City/Instance.inl"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Player/Functions.hpp"
#include "Types/Vector.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Cache/Governor/Instance.hpp"
#include "GameCore/Cache/Player/Governors.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerGovernors/EventStream/Entry.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Player/Governors.hpp"
#include "au/GameCore/Cache/Player/Governors.cpp.h"

namespace GameCore::Cache::Player {











// Linux XP2 RVA 0x27d7800
Governors::Governors(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27d7850
void Governors::Uninitialize() {
    m_kValues.m_aPlayerGovernors.clear();
    m_kValues.m_iGovernorPoints = 0;
    m_kValues.m_iGovernorPointsSpent = 0;
    m_kValues.m_iBaseTurnsToEstablish = -1;
    m_kValues.m_bCanAppoint = false;
    m_kValues.m_bCanPromote = false;
}

// Linux XP2 RVA 0x27d79b0
void Governors::Update(const GameCore::Cache::PlayerGovernors::EventStream::Entry & kEventData) {
    m_kValues = kEventData.m_kValues;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {


// Linux XP2 RVA 0x27d7e80
bool Governors::GetGovernorList(eastl::vector<const GameCore::Cache::Governor::Instance *, eastl::allocator> * pGovernorList) const {
    const auto& governors = m_kValues.m_aPlayerGovernors;
    for (auto it = governors.begin(); it != governors.end(); ++it) pGovernorList->push_back(it);
    return pGovernorList->size() != 0;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Governors::~Governors() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d7f00
bool Governors::HasTitleBeenConsidered() const {
    return GameCore::Player::Governors::Get(m_pkPlayer->GetID()).HasTitleBeenConsidered();
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d7c90
const GameCore::Cache::City::Instance * Governors::GetAssignedCity(GameCore::Cache::Governor::Instance * pkGovernor) const {
    if (pkGovernor) {
        auto* city = GameCore::Cache::City::Manager::GetCity(pkGovernor->GetAssignedCityID());
        if (!city) return nullptr;
        return city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x27d7cc0
int Governors::GetTurnsToEstablish(GameCore::HashID eGovernorHash) const {
    const auto baseTurnsUntilEstablished = GetBaseTurnsUntilEstablished();
    auto& governorDefinitions = GameCore::Definitions::GetGovernorDefinitions();
    auto* value = governorDefinitions.Find(static_cast<unsigned int>(eGovernorHash));
    if (value) return (baseTurnsUntilEstablished * 100) / value->GetTransitionStrength();
    return -1;
}

// Linux XP2 RVA 0x27d7f20
void Governors::SetTitleConsidered(bool bConsidered) {
    GameCore::Player::Governors::Edit(m_pkPlayer->GetID()).SetTitleConsidered(bConsidered);
}

} // namespace GameCore::Cache::Player
