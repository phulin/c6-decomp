#include "GameCore/Types/Functions.inl"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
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

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d7a20
bool Governors::CanAppointGovernor(GameCore::HashID eGovernorHash) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorTypes>(eGovernorHash);
    auto& instance = GameCore::Player::Manager::GetInstance();
    auto& value = GameCore::Player::Governors::Get(instance.GetPlayer(m_pkPlayer->GetID()));
    const auto appointGovernor = value.CanAppointGovernor(indexT);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return appointGovernor;
}

// Linux XP2 RVA 0x27d7b70
bool Governors::CanEarnPromotion(GameCore::HashID eGovernorHash, GameCore::HashID ePromotionHash) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorTypes>(eGovernorHash);
    const auto indexT2 = GameCore::Types::GetIndexT<GameCore::GovernorPromotionTypes>(ePromotionHash);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return indexT2 != static_cast<GameCore::GovernorPromotionTypes>(-1) && GameCore::Player::Governors::Get(GameCore::Player::Manager::GetInstance().GetPlayer(m_pkPlayer->GetID())).CanEarnPromotion(indexT, indexT2);
}

// Linux XP2 RVA 0x27d7a90
bool Governors::CanEverAppointGovernor(GameCore::HashID eGovernorHash) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorTypes>(eGovernorHash);
    auto& instance = GameCore::Player::Manager::GetInstance();
    auto& value = GameCore::Player::Governors::Get(instance.GetPlayer(m_pkPlayer->GetID()));
    const auto everAppointGovernor = value.CanEverAppointGovernor(indexT);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return everAppointGovernor;
}

// Linux XP2 RVA 0x27d7e20
const GameCore::Cache::Governor::Instance * Governors::GetGovernor(GameCore::HashID eGovernorHash) const {
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorTypes>(eGovernorHash);
    GameCore::Cache::Governor::Instance * it2 = const_cast<GameCore::Cache::Governor::Instance *>(m_kValues.m_aPlayerGovernors.begin());
    while (it2 != m_kValues.m_aPlayerGovernors.end()) {
        if (it2->GetType() == indexT) return it2;
        ++it2;
    }
    return nullptr;
}

// Linux XP2 RVA 0x27d79c0
bool Governors::HasGovernor(GameCore::HashID eGovernorHash) const {
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorTypes>(eGovernorHash);
    for (auto& playerGovernor : m_kValues.m_aPlayerGovernors) {
        if (playerGovernor.GetType() == indexT) return true;
    }
    return false;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d7c00
const GameCore::Cache::Governor::Instance * Governors::GetAssignedGovernor(GameCore::Cache::City::Instance * pkCity) const {
    for (GameCore::Cache::Governor::Instance * it2 = const_cast<GameCore::Cache::Governor::Instance *>(m_kValues.m_aPlayerGovernors.begin()); it2 != m_kValues.m_aPlayerGovernors.end(); ++it2) {
        if (it2->GetAssignedCityID() == pkCity->GetComponentID()) return it2;
    }
    return nullptr;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d7d20
bool Governors::CanAssignGovernor(GameCore::HashID eGovernorHash, GameCore::Cache::City::Instance * pkCity, GameCore::Player::Operations::ResultsType * pkResults) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    bool result = false;
    const auto governorType = GameCore::Types::GetIndexT<GameCore::GovernorTypes>(eGovernorHash);
    for (auto it = m_kValues.m_aPlayerGovernors.begin(); it != m_kValues.m_aPlayerGovernors.end(); ++it) {
        if (it->GetType() == governorType && pkCity) {
            if (GameCore::Player::Governors::Get(m_pkPlayer->GetID()).CanAssignGovernor(governorType, pkCity->GetComponentID(), pkResults)) result = true;
        }
    }
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

} // namespace GameCore::Cache::Player

#ifdef _MSC_VER
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "auto/GameCore/Player/Governors.inl"
#include "GameCore/Context/Globals.hpp"

namespace GameCore::Cache::Player {

HashID Governors::GetSecretSociety() const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto society = GameCore::Player::Governors::Get(m_pkPlayer->GetID()).GetSecretSociety();
    const HashID result(GameCore::Types::GetHashT<SecretSocietyTypes>(HashID(static_cast<int>(society))));
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

bool Governors::IsAwareOfSecretSociety(HashID hash) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto society = GameCore::Types::GetIndexT<SecretSocietyTypes>(hash);
    const bool aware = GameCore::Player::Governors::Get(m_pkPlayer->GetID()).IsAwareOfSecretSociety(society);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return aware;
}

} // namespace GameCore::Cache::Player
#endif

#ifdef _MSC_VER

namespace GameCore::Cache::Player {

bool Governors::CanPromoteGovernor(HashID hash) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto type = GameCore::Types::GetIndexT<GovernorTypes>(hash);
    const bool result = GameCore::Player::Governors::Get(m_pkPlayer->GetID()).CanPromoteGovernor(type);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

} // namespace GameCore::Cache::Player
#endif
