#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::Era::GetTypeHash() const {
    return m_EraTypeHash;
}
inline void GameCore::Definition::Era::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Era::SetChronologyIndex(int32 chronologyIndex) {
    this->m_ChronologyIndex = chronologyIndex;
}
inline void GameCore::Definition::Era::SetEmbarkedUnitStrength(int32 embarkedUnitStrength) {
    this->m_EmbarkedUnitStrength = embarkedUnitStrength;
}
inline void GameCore::Definition::Era::SetEraCivicBackgroundTextureOffsetX(int32 eraCivicBackgroundTextureOffsetX) {
    this->m_EraCivicBackgroundTextureOffsetX = eraCivicBackgroundTextureOffsetX;
}
inline void GameCore::Definition::Era::SetEraTechBackgroundTextureOffsetX(int32 eraTechBackgroundTextureOffsetX) {
    this->m_EraTechBackgroundTextureOffsetX = eraTechBackgroundTextureOffsetX;
}
inline void GameCore::Definition::Era::SetGreatPersonBaseCost(int32 greatPersonBaseCost) {
    this->m_GreatPersonBaseCost = greatPersonBaseCost;
}
inline void GameCore::Definition::Era::SetWarmongerPoints(int32 warmongerPoints) {
    this->m_WarmongerPoints = warmongerPoints;
}
inline int32 GameCore::Definition::Era::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Era::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Era::GetWarmongerPoints() const {
    return m_WarmongerPoints;
}
inline int32 GameCore::Definition::Era::GetGreatPersonBaseCost() const {
    return m_GreatPersonBaseCost;
}
inline int32 GameCore::Definition::Era::GetEmbarkedUnitStrength() const {
    return m_EmbarkedUnitStrength;
}
namespace GameCore::Definition {
inline const char * Era::GetTypeName() const { return m_EraType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Era::GetEraType() const {
    return m_EraType.c_str();
}
}
namespace GameCore::Definition {
inline void Era::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Era::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Era::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Era::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * Era::GetWarmongerLevelDescription() const {
    return m_WarmongerLevelDescription.IsValid() ? m_WarmongerLevelDescription.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline void Era::SetTechTreeLayoutMethod(const GameCore::Optional<int> & techTreeLayoutMethod) {
    m_TechTreeLayoutMethod = techTreeLayoutMethod;
}
}
namespace GameCore::Definition {
inline const BonusMinorStartingUnitReferenceCollection & Era::GetBonusMinorStartingUnitCollection() const {
    return m_BonusMinorStartingUnitCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetBonusMinorStartingUnitCollection(BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    m_BonusMinorStartingUnitCollection = std::move(bonusMinorStartingUnitCollection);
}
}
namespace GameCore::Definition {
inline void Era::SetCivicCollectionReference(CivicReferenceCollection && civicCollectionReference) {
    m_CivicCollectionReference = std::move(civicCollectionReference);
}
}
namespace GameCore::Definition {
inline const MajorStartingUnitReferenceCollection & Era::GetMajorStartingUnitCollection() const {
    return m_MajorStartingUnitCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetMajorStartingUnitCollection(MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    m_MajorStartingUnitCollection = std::move(majorStartingUnitCollection);
}
}
namespace GameCore::Definition {
inline const StartingBuildingReferenceCollection & Era::GetStartingBuildingCollection() const {
    return m_StartingBuildingCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetStartingBuildingCollection(StartingBuildingReferenceCollection && startingBuildingCollection) {
    m_StartingBuildingCollection = std::move(startingBuildingCollection);
}
}
namespace GameCore::Definition {
inline const StartingBoostedCivicReferenceCollection & Era::GetStartingCivicBoostedCollection() const {
    return m_StartingCivicBoostedCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetStartingCivicBoostedCollection(StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection) {
    m_StartingCivicBoostedCollection = std::move(startingCivicBoostedCollection);
}
}
namespace GameCore::Definition {
inline const StartingCivicReferenceCollection & Era::GetStartingCivicCollection() const {
    return m_StartingCivicCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetStartingCivicCollection(StartingCivicReferenceCollection && startingCivicCollection) {
    m_StartingCivicCollection = std::move(startingCivicCollection);
}
}
namespace GameCore::Definition {
inline void Era::SetStartingEraCollection(StartEraReferenceCollection && startingEraCollection) {
    m_StartingEraCollection = std::move(startingEraCollection);
}
}
namespace GameCore::Definition {
inline const StartingGovernmentReferenceCollection & Era::GetStartingGovernmentCollection() const {
    return m_StartingGovernmentCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetStartingGovernmentCollection(StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    m_StartingGovernmentCollection = std::move(startingGovernmentCollection);
}
}
namespace GameCore::Definition {
inline const StartingBoostedTechnologyReferenceCollection & Era::GetStartingTechnologyBoostedCollection() const {
    return m_StartingTechnologyBoostedCollection;
}
}
namespace GameCore::Definition {
inline void Era::SetStartingTechnologyBoostedCollection(StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection) {
    m_StartingTechnologyBoostedCollection = std::move(startingTechnologyBoostedCollection);
}
}
namespace GameCore::Definition {
inline void Era::SetTechCollectionReference(TechnologyReferenceCollection && techCollectionReference) {
    m_TechCollectionReference = std::move(techCollectionReference);
}
}
