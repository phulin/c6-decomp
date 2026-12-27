#pragma once
#include "GameCore/City/Districts.hpp"
#include "AutoVariable/ToString.inl"
#include "GameCore/City/DistrictsList.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/PlotCoordXY.inl"
#include "Types/Vector.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Signals.hpp"
#include "Localization/Functions.hpp"
namespace GameCore::City {
inline void Districts::InitializeLists() {
    Definitions::GetDistrictDefinitions().GetCount();
}
}
namespace GameCore::City {
inline uint Districts::size() const {
    return m_kDistricts.size();
}
}
namespace GameCore::City {
inline int Districts::GetExtraDistricts() const {
    return m_iExtraDistricts;
}
}
namespace GameCore::City {
inline void Districts::ChangeExtraDistricts(int iDelta) {
    m_iExtraDistricts += iDelta;
}
}
namespace GameCore::City {
inline GameCore::Player::Instance & Districts::EditPlayer() {
    return Player::Manager::Edit().EditPlayer(GetCity().GetOwner());
}
}
namespace GameCore::City {
inline bool Districts::AreAnyPillaged(GameCore::DistrictTypes eDistrictType) const {
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetCityID() == GetCity().GetID() &&
            district->GetType() == eDistrictType && district->IsPillaged()) return true;
    }
    return false;
}
}
