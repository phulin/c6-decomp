#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Appeal/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/src/Localization/Functions.hpp"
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
inline const GameCore::City::Instance & Districts::GetCity() const {
    return *m_pCity;
}
}
namespace GameCore::City {
inline GameCore::City::Instance & Districts::EditCity() {
    return *m_pCity;
}
}
namespace GameCore::City {
inline Districts& Districts::operator=(Districts&& other) {
    m_pCity = other.m_pCity;
    m_kDistricts.operator=(std::move(other.m_kDistricts));
    m_iExtraDistricts = other.m_iExtraDistricts;
    return *this;
}
}
namespace GameCore::City {
inline const GameCore::Player::Instance & Districts::GetPlayer() const {
    return Player::Manager::Get().GetPlayer(GetCity().GetOwner());
}
}
namespace GameCore::City {
inline const GameCore::Player::Districts & Districts::GetOwnerDistricts() const {
    return GetPlayer().GetDistricts();
}
}
namespace GameCore::City {
inline GameCore::Player::Districts & Districts::EditOwnerDistricts() {
    return EditPlayer().EditDistricts();
}
}
namespace GameCore::City {
inline GameCore::City::Districts::MatchNextFunction Districts::GetMatchContaminated() const {
    return [this](const District::Instance* district) { return IsContaminated(district); };
}
}
namespace GameCore::City {
inline GameCore::City::Districts::MatchNextFunction Districts::GetMatchOccupiedByEnemy() const {
    return [this](const District::Instance* district) { return IsOccupiedByEnemy(district); };
}
}
namespace GameCore::City {
inline AutoVariableString Districts::toString() const {
    AutoVariableString text("m_kDistricts=");
    text << m_kDistricts;
    return text;
}
}
namespace GameCore::City {
inline GameCore::District::Instance * Districts::Create(int iX, int iY, GameCore::DistrictTypes eDistrictType, bool bComplete, bool bOriginalCompletion) {
    return Create(PlotCoord(iX, iY), eDistrictType, bComplete, bOriginalCompletion);
}
}
