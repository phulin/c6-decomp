#pragma once
#include "GameCore/City/Operations/BaseHandler.hpp"
namespace GameCore::City::Operations {
inline BaseHandler::BaseHandler() noexcept = default;
}
namespace GameCore::City::Operations {
}
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Economic/Shared/Instance.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "Data/ArrayVariant.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Context/Globals.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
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
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
inline uint GameCore::City::Operations::BaseHandler::GetHash() const {
    return m_uiOperationTypeHash;
}
namespace GameCore::City::Operations {
inline GameCore::SharedParameters::Instance * BaseHandler::EditParameters(GameCore::SharedParameters::Instance * p) const {
    return p;
}
}
namespace GameCore::City::Operations {
inline const GameCore::SharedParameters::Instance * BaseHandler::GetParameters(const GameCore::SharedParameters::Instance * p) const {
    return p;
}
}
namespace GameCore::City::Operations {
inline void BaseHandler::Start(GameCore::City::Instance * pkCity, const Request &) {
    if (pkCity->GetOwner() != GameCore::Context::Globals::GetLocalPlayer()) return;
    const GameCore::Reporting::Event::Type event(0xee1daddcu);
    const auto cityID = pkCity->GetComponentID();
    const int operationType = static_cast<int>(GetHash());
    GameCore::Reporting::Event::Send(event, cityID, operationType, 0);
}
}
namespace GameCore::City::Operations {
inline CityOperationTypes BaseHandler::GetType() const {
    return m_eOperationType;
}
}
