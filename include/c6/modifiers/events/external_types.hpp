#pragma once

#include "c6/congress/congress.hpp"
#include "c6/modifiers/events/effect_owners.hpp"

namespace c6::governors { struct Governors; struct Instance; }
namespace c6::map { struct CityManager; }
namespace c6::modifiers::collections { struct TradeRoster; }

namespace c6::modifiers::events {

Object MakeGameObject(Objects&, Id subtype, Id value);
Object MakeCongressObject(Objects&);
Object MakeObject(Objects&, Id team);
Object MakeObject(Objects&, const ImprovementReference&);
Object MakeObject(Objects&, const collections::AllianceReference&);
Object MakeObject(Objects&, governors::Governors&, const governors::Instance*, Id subtype, Id value);
Object MakeObject(Objects&, const congress::EmergencyStore&, map::CityManager, congress::EmergencyStore::Key);
congress::EmergencyStore::Key MakeEmergencyReference(Id target, Id type, Id start);

// Managers and the owner pool must outlive their bound callbacks and owners.
void BindGameObjects(EventRules&);
void BindCongressObjects(EventRules&, congress::Manager&);
void BindAllianceObjects(Objects&, AllianceEffects&);
void BindRouteObjects(Objects&, collections::TradeRoster&, trade::Manager&);

} // namespace c6::modifiers::events
