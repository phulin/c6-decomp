#pragma once
#include "GameCore/Definition/GovernorCannotAssign.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "String/BasicT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
inline void GameCore::Definition::GovernorCannotAssign::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorCannotAssign::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GovernorCannotAssign::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline GovernorCannotAssign::~GovernorCannotAssign() = default;
}
namespace GameCore::Definition {
inline uint32 GovernorCannotAssign::GetTypeHash() const {
    return m_GovernorTypeHash;
}
}
namespace GameCore::Definition {
inline bool GovernorCannotAssign::IsCannotAssign() const {
    return m_CannotAssign;
}
}
namespace GameCore::Definition {
inline void GovernorCannotAssign::SetIsCannotAssign(bool cannotAssign) {
    m_CannotAssign = cannotAssign;
}
}
namespace GameCore::Definition {
inline uint32 GovernorCannotAssign::GetGovernorTypeHash() const {
    return m_GovernorTypeHash;
}
}
namespace GameCore::Definition {
inline void GovernorCannotAssign::SetGovernorType(const char * governorType) {
    if (governorType) m_GovernorType = governorType;
    else m_GovernorType.Empty();
    m_GovernorTypeHash = governorType ? GameCore::Utilities::MakeHash(governorType) : 0;
}
}
