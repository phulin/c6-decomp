#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Districts::begin() const {
    return m_kDistricts.begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Districts::end() const {
    return m_kDistricts.end();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Districts::Begin() const {
    return m_kDistricts.Begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Districts::End() const {
    return m_kDistricts.End();
}
}
namespace GameCore::Player {
inline void Districts::ChangeEnvoysNonSpecialty(int iDelta) {
    m_iEnvoysNonSpecialty.edit() += iDelta;
}
}
namespace GameCore::Player {
inline void Districts::AddFeatureRequiredForSpecialtyDistricts(GameCore::FeatureTypes eFeature) {
    m_aFeatureRequiredForSpecialtyDistricts.edit()[static_cast<size_t>(eFeature)] += 1;
}
}
namespace GameCore::Player {
inline void Districts::RemoveFeatureRequiredForSpecialtyDistricts(GameCore::FeatureTypes eFeature) {
    m_aFeatureRequiredForSpecialtyDistricts.edit()[static_cast<size_t>(eFeature)] += -1;
}
}
namespace GameCore::Player {
inline void Districts::AddFreeBuildingWhenSpecialtyDistrictConstructed() {
    m_iFreeBuildingWhenSpecialtyDistrictConstructed.edit() += 1;
}
}
namespace GameCore::Player {
inline void Districts::RemoveFreeBuildingWhenSpecialtyDistrictConstructed() {
    m_iFreeBuildingWhenSpecialtyDistrictConstructed.edit() += -1;
}
}
namespace GameCore::Player {
inline void Districts::ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(GameCore::DistrictTypes eDistrict, int iDelta) {
    m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept.edit()[static_cast<size_t>(eDistrict)] += iDelta;
}
}
namespace GameCore::Player {
inline void Districts::AddDistrictCannotBeBuiltAdjacentToCity(GameCore::DistrictTypes eDistrict) {
    m_aDistrictCannotBeBuiltAdjacentToCity.edit()[static_cast<size_t>(eDistrict)] += 1;
}
}
namespace GameCore::Player {
inline void Districts::RemoveDistrictCannotBeBuiltAdjacentToCity(GameCore::DistrictTypes eDistrict) {
    m_aDistrictCannotBeBuiltAdjacentToCity.edit()[static_cast<size_t>(eDistrict)] += -1;
}
}
namespace GameCore::Player {
inline void Districts::ChangeSpecificDistrictGrantEnvoys(GameCore::DistrictTypes eDistrict, int iDelta) {
    m_aSpecificDistrictGrantEnvoys.edit()[static_cast<size_t>(eDistrict)] += iDelta;
}
}
namespace GameCore::Player {
inline uint Districts::GetCount() const {
    return m_kDistricts.Size();
}
}
