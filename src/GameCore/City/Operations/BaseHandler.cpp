#include "Data/ArrayVariant.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Operations/BaseHandler.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/City/Operations/XP2/Build.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Economic/Shared/Instance.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "au/GameCore/City/Operations/BaseHandler.cpp.h"



namespace GameCore::City::Operations {





} // namespace GameCore::City::Operations

namespace GameCore::City::Operations {





// Linux XP2 RVA 0x28215e0
void BaseHandler::Register(CityOperationTypes eRegistration) {
    m_eOperationType = eRegistration;
}

// Linux XP2 RVA 0x2821650
bool BaseHandler::MakeRequest(const ::Data::TypedVariantMap & kParameters, Request * pkRequest) const {
    pkRequest->eOperation = GetType();
    if (const auto *flags = Utilities::FindVariant(kParameters, 0xc65a8ea6u)) {
        pkRequest->iFlags = flags->GetValue().m_iValue;
    }
    return true;
}





} // namespace GameCore::City::Operations
