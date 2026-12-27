#pragma once
#include "GameCore/Player/Districts.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Districts.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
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
