#include "String/BasicT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/GovernorCannotAssign.hpp"
#include "Database/IDatabaseQuery1.hpp"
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

// Linux XP2 RVA 0x2236c40
void GameCore::Definition::GovernorCannotAssign::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22d50b0
void GameCore::Definition::GovernorCannotAssign::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c560
void GovernorCannotAssign::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c590
const char * GovernorCannotAssign::GetTypeName() const {
    return m_GovernorType.c_str();
}

// Linux XP2 RVA 0x2236c00
GovernorCannotAssign::GovernorCannotAssign() = default;

// Linux XP2 RVA 0x227c850
// Linux XP2 RVA 0x227c880
GovernorCannotAssign::~GovernorCannotAssign() = default;

// Linux XP2 RVA 0x21d7130
uint32 GovernorCannotAssign::GetTypeHash() const {
    return m_GovernorTypeHash;
}

// Linux XP2 RVA 0x21d5c90
bool GovernorCannotAssign::IsCannotAssign() const {
    return m_CannotAssign;
}

// Linux XP2 RVA 0x2236c50
void GovernorCannotAssign::SetIsCannotAssign(bool cannotAssign) {
    m_CannotAssign = cannotAssign;
}

// Linux XP2 RVA 0x242fac0
uint32 GovernorCannotAssign::GetGovernorTypeHash() const {
    return m_GovernorTypeHash;
}

// Linux XP2 RVA 0x21fb740
void GovernorCannotAssign::SetGovernorType(const char * governorType) {
    if (governorType) m_GovernorType = governorType;
    else m_GovernorType.Empty();
    m_GovernorTypeHash = governorType ? GameCore::Utilities::MakeHash(governorType) : 0;
}

} // namespace GameCore::Definition
