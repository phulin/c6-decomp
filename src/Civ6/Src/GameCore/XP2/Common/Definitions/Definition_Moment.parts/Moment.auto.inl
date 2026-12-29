#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Moment::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Moment::SetInterestLevel(int32 interestLevel) {
    this->m_InterestLevel = interestLevel;
}
inline int32 GameCore::Definition::Moment::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Moment::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Moment::GetTypeHash() const {
    return m_MomentTypeHash;
}
inline uint32 GameCore::Definition::Moment::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void Moment::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Moment::SetMomentType(const char * momentType) {
    if (momentType) {
        m_MomentType = momentType;
        m_MomentTypeHash = GameCore::Utilities::MakeHash(momentType);
    } else {
        m_MomentType.Empty();
        m_MomentTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Moment::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Moment::SetCommemorationReference(const GameCore::Definition::CommemorationType * commemorationReference) { m_CommemorationReference = commemorationReference; }
}
namespace GameCore::Definition {
inline void Moment::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }
}
namespace GameCore::Definition {
inline void Moment::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }
}
namespace GameCore::Definition {
inline void Moment::SetObsoleteEraReference(const GameCore::Definition::Era * obsoleteEraReference) { m_ObsoleteEraReference = obsoleteEraReference; }
}
namespace GameCore::Definition {
inline void Moment::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Moment::GetTypeName() const {
    return m_MomentType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Moment::GetCommemorationType() const {
    return m_CommemorationType.IsValid() ? m_CommemorationType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * Moment::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * Moment::GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * Moment::GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * Moment::GetObsoleteEraReference() const { return m_ObsoleteEraReference; }
}
namespace GameCore::Definition {
inline const char * Moment::GetInstanceDescription() const { return m_InstanceDescription.IsValid() ? m_InstanceDescription.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Moment::GetDescription() const { return m_Description.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Moment::GetEraScore() const {
    return m_EraScore;
}
}
namespace GameCore::Definition {
inline void Moment::SetEraScore(const GameCore::Optional<int> & eraScore) {
    m_EraScore = eraScore;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Moment::GetRepeatTurnCooldown() const {
    return m_RepeatTurnCooldown;
}
}
namespace GameCore::Definition {
inline void Moment::SetRepeatTurnCooldown(const GameCore::Optional<int> & repeatTurnCooldown) {
    m_RepeatTurnCooldown = repeatTurnCooldown;
}
}
