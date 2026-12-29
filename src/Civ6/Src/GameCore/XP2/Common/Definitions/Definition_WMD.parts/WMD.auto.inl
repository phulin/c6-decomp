#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMDEffects.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::WMD::GetBlastRadius() const {
    return m_BlastRadius;
}
inline void GameCore::Definition::WMD::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::WMD::SetIsAffectBuildings(bool affectBuildings) {
    this->m_AffectBuildings = affectBuildings;
}
inline void GameCore::Definition::WMD::SetIsAffectImprovements(bool affectImprovements) {
    this->m_AffectImprovements = affectImprovements;
}
inline void GameCore::Definition::WMD::SetIsAffectPopulation(bool affectPopulation) {
    this->m_AffectPopulation = affectPopulation;
}
inline void GameCore::Definition::WMD::SetIsAffectResources(bool affectResources) {
    this->m_AffectResources = affectResources;
}
inline void GameCore::Definition::WMD::SetIsAffectRoutes(bool affectRoutes) {
    this->m_AffectRoutes = affectRoutes;
}
inline void GameCore::Definition::WMD::SetIsAffectUnits(bool affectUnits) {
    this->m_AffectUnits = affectUnits;
}
inline void GameCore::Definition::WMD::SetBlastRadius(int32 blastRadius) {
    this->m_BlastRadius = blastRadius;
}
inline void GameCore::Definition::WMD::SetFalloutDuration(int32 falloutDuration) {
    this->m_FalloutDuration = falloutDuration;
}
inline void GameCore::Definition::WMD::SetICBMStrikeRange(int32 iCBMStrikeRange) {
    this->m_ICBMStrikeRange = iCBMStrikeRange;
}
inline void GameCore::Definition::WMD::SetMaintenance(int32 maintenance) {
    this->m_Maintenance = maintenance;
}
inline void GameCore::Definition::WMD::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::WMD::GetTypeHash() const {
    return m_WeaponTypeHash;
}
inline int32 GameCore::Definition::WMD::GetICBMStrikeRange() const {
    return m_ICBMStrikeRange;
}
namespace GameCore::Definition {
inline const char * WMD::GetTypeName() const {
    return m_WeaponType.c_str();
}
}
namespace GameCore::Definition {
inline void WMD::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void WMD::SetWeaponType(const char * weaponType) {
    if (weaponType) {
        m_WeaponType = weaponType;
        m_WeaponTypeHash = GameCore::Utilities::MakeHash(weaponType);
    } else {
        m_WeaponType.Empty();
        m_WeaponTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void WMD::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * WMD::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
}
