#include "GameCore/Definition/Governor.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Governor.hpp"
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
#include "au/GameCore/Definition/Governor.cpp.h"

namespace GameCore::Definition {





// Linux XP2 RVA 0x227c760
// Linux XP2 RVA 0x227c7d0
Governor::~Governor() = default;





















// Linux XP2 RVA 0x21fb400
void Governor::SetGovernorType(const char * governorType) {
    if (governorType) m_GovernorType = governorType;
    else m_GovernorType.Empty();
    m_GovernorTypeHash = governorType ? GameCore::Utilities::MakeHash(governorType) : 0;
}























// Linux XP2 RVA 0x21fb4c0
void Governor::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = ::String::Basic(traitType);
    else m_TraitType.Clear();
    m_TraitTypeHash = traitType ? GameCore::Utilities::MakeHash(traitType) : 0;
}









} // namespace GameCore::Definition
