#pragma once
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "Types/VectorLifetime.inl"
#include "FixedPointT.inl"
#include "GameCore/Boost/TriggerType.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/Techs.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/BoostSource.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Message/Signal.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Telemetry/TagData.inl"
namespace GameCore::Boost {
inline void Manager::CheckGoldProfit(PlayerTypes ePlayer, const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(ePlayer);
    if (player.GetTreasury().GetLastIncome().AsInt() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckGreatPersonCount(const GameCore::Unit::Instance* pkUnit,
                                    const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (player.GetStats().GetNumGreatPeopleEarned() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckNumCities(const GameCore::District::Instance* district,
                             const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(district->GetOwner());
    if (static_cast<int>(player.GetCities().GetList().Size()) >= kBoost->GetNumItems())
        TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckNumLandUnits(const GameCore::Unit::Instance* unit,
                                const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(unit->GetOwner());
    if (player.GetStats().GetNumLandUnits() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}
}
namespace GameCore::Boost {
inline void Manager::CheckNumCorps(const GameCore::Unit::Instance* unit,
                            const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(unit->GetOwner());
    if (player.GetStats().GetNumCorps() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}
}
