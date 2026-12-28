#include "GameCore/Types/Functions.hpp"
#include "GameCore/GovernorPromotionTypes.hpp"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "auto/GameCore/Cache/Player/Manager.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "Types/Vector.inl"
#include "GameCore/Cache/Governor/Instance.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/GovernorID.hpp"
#include "au/GameCore/Cache/Governor/Instance.cpp.h"

namespace GameCore::Cache::Governor {

























} // namespace GameCore::Cache::Governor

namespace GameCore::Cache::Governor {


} // namespace GameCore::Cache::Governor

namespace GameCore::Cache::Governor {
Instance::Instance() = default;
}

namespace GameCore::Cache::Governor {

} // namespace GameCore::Cache::Governor

namespace GameCore::Cache::Governor {

} // namespace GameCore::Cache::Governor

namespace GameCore::Cache::Governor {

// Linux XP2 RVA 0x276cf80
GameCore::Cache::City::Instance * Instance::GetAssignedCity() const {
    if (m_kVariants.m_AssignedCityID.GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
        auto& instance = GameCore::Cache::Player::Manager::GetInstance();
        auto& cities = instance.GetPlayer(m_kVariants.m_AssignedCityID.GetOwner()).GetCities();
        return cities.Find(m_kVariants.m_AssignedCityID.GetID());
    }
    return nullptr;
}

} // namespace GameCore::Cache::Governor

namespace GameCore::Cache::Governor {

// Linux XP2 RVA 0x276cfe0
bool Instance::HasPromotion(GameCore::HashID ePromotionHash) const {
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorPromotionTypes>(ePromotionHash);
    if (static_cast<int>(indexT) < m_abHasPromotion.size()) return m_abHasPromotion[static_cast<size_t>(indexT)];
    return false;
}

} // namespace GameCore::Cache::Governor
