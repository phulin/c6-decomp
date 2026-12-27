#include "GameCore/Definition/CivicCosts.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Civic.inl"
#include "GameCore/Definition/CivicReferences.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "au/GameCore/Definition/Civic.cpp.h"









namespace GameCore::Definition {













// Linux XP2 RVA 0x22799e0
// Linux XP2 RVA 0x2279ac0
Civic::~Civic() = default;



// Linux XP2 RVA 0x21ef140
void Civic::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = ::String::Basic(advisorType);
    else m_AdvisorType.Clear();
}







// Linux XP2 RVA 0x21ef1a0
void Civic::SetCivicType(const char * civicType) {
    if (civicType) m_CivicType = civicType;
    else m_CivicType.Empty();
    m_CivicTypeHash = civicType ? GameCore::Utilities::MakeHash(civicType) : 0;
}

// Linux XP2 RVA 0x21ef1e0
void Civic::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}







// Linux XP2 RVA 0x21ef240
void Civic::SetEmbarkUnitType(const char * embarkUnitType) {
    if (embarkUnitType) m_EmbarkUnitType = ::String::Basic(embarkUnitType);
    else m_EmbarkUnitType.Clear();
}







































} // namespace GameCore::Definition
