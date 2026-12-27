#include "GameCore/Definition/TechnologyCosts.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definition/TechnologyReferences.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "au/GameCore/Definition/Technology.cpp.h"









namespace GameCore::Definition {

















// Linux XP2 RVA 0x2280a80
// Linux XP2 RVA 0x2280b60
Technology::~Technology() = default;



// Linux XP2 RVA 0x22194c0
void Technology::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = ::String::Basic(advisorType);
    else m_AdvisorType.Clear();
}







// Linux XP2 RVA 0x2219520
void Technology::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}







// Linux XP2 RVA 0x2219580
void Technology::SetEmbarkUnitType(const char * embarkUnitType) {
    if (embarkUnitType) m_EmbarkUnitType = ::String::Basic(embarkUnitType);
    else m_EmbarkUnitType.Clear();
}















// Linux XP2 RVA 0x2219620
void Technology::SetTechnologyType(const char * technologyType) {
    if (technologyType) m_TechnologyType = technologyType;
    else m_TechnologyType.Empty();
    m_TechnologyTypeHash = technologyType ? GameCore::Utilities::MakeHash(technologyType) : 0;
}































} // namespace GameCore::Definition
