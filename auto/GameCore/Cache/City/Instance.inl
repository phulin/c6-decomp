#pragma once
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/PlotCoord.hpp"
namespace GameCore::Cache::City {
inline GameCore::Player::CityID Instance::GetComponentID() const {
    return {m_kValues.m_kVariants.m_eOwner, m_kValues.m_kConstants.m_id};
}
}
namespace GameCore::Cache::City {
inline GameCore::PlayerTypes Instance::GetOwner() const {
    return m_kValues.m_kVariants.m_eOwner;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Districts & Instance::EditDistricts() {
    return m_kDistricts;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Buildings & Instance::GetBuildings() const {
    return m_kBuildings;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Buildings & Instance::EditBuildings() {
    return m_kBuildings;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::BuildQueue & Instance::EditBuildQueue() {
    return m_kBuildQueue;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Citizens & Instance::EditCitizens() {
    return m_kCitizens;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Gold & Instance::EditGold() {
    return m_kGold;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Growth & Instance::EditGrowth() {
    return m_kGrowth;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Culture & Instance::EditCulture() {
    return m_kCulture;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Religion & Instance::EditReligion() {
    return m_kReligion;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Trade & Instance::EditTrade() {
    return m_kTrade;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::AI::CityBuild & Instance::EditCityAi() {
    return m_kCityAi;
}
}
namespace GameCore::Cache::City {
inline const ::Data::TypedVariantMap & Instance::GetProperties() const {
    return m_kProperties;
}
}
namespace GameCore::Cache::City {
inline uint Instance::GetID() const {
    return m_kValues.m_kConstants.m_id;
}
}
namespace GameCore::Cache::City {
inline GameCore::PlayerTypes Instance::GetOriginalOwner() const {
    return m_kValues.m_kConstants.m_eOriginalOwner;
}
}
namespace GameCore::Cache::City {
inline GameCore::PlayerTypes Instance::GetOwnerBeforeOccupation() const {
    return m_kValues.m_kVariants.m_eOwnerBeforeOccupation;
}
}
namespace GameCore::Cache::City {
inline int Instance::GetPopulation() const {
    return m_kValues.m_kVariants.m_iPopulation;
}
}
namespace GameCore::Cache::City {
inline bool Instance::IsCapital() const {
    return m_kValues.m_kVariants.m_bCapital;
}
}
namespace GameCore::Cache::City {
inline bool Instance::IsOriginalCapital() const {
    return m_kValues.m_kConstants.m_bOriginalCapital;
}
}
namespace GameCore::Cache::City {
inline bool Instance::IsOccupied() const {
    return m_kValues.m_kVariants.m_bOccupied;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Districts & Instance::GetDistricts() const {
    return m_kDistricts;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::BuildQueue & Instance::GetBuildQueue() const {
    return m_kBuildQueue;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Citizens & Instance::GetCitizens() const {
    return m_kCitizens;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Growth & Instance::GetGrowth() const {
    return m_kGrowth;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Culture & Instance::GetCulture() const {
    return m_kCulture;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Gold & Instance::GetGold() const {
    return m_kGold;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Religion & Instance::GetReligion() const {
    return m_kReligion;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Power & Instance::GetPower() {
    return m_kPower;
}
}
namespace GameCore::Cache::City {
inline int Instance::GetX() const {
    return m_kValues.m_kConstants.m_kLocation.x;
}
}
namespace GameCore::Cache::City {
inline int Instance::GetY() const {
    return m_kValues.m_kConstants.m_kLocation.y;
}
}
namespace GameCore::Cache::City {
inline GameCore::PlotCoord Instance::GetLocation() const {
    return m_kValues.m_kConstants.m_kLocation;
}
}
namespace GameCore::Cache::City {
inline char * Instance::GetName() const {
    return const_cast<char*>(m_kValues.m_kVariants.m_szName.c_str());
}
}
