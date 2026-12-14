#pragma once

#include "GameCore/Congress/Manager.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

namespace GameCore::Player { struct Governors; }
namespace GameCore::Governor { struct Instance; }
namespace GameCore::City { struct CManager; }
namespace Simulation::Modifiers::Collections { struct TradeRoster; }

namespace Simulation::Modifiers::Events {

Object MakeGameObject(Objects&, Id subtype, Id value);
Object MakeCongressObject(Objects&);
Object MakeObject(Objects&, Id team);
Object MakeObject(Objects&, const GameEffects::ImprovementReference&);
Object MakeObject(Objects&, const Collections::AllianceReference&);
Object MakeObject(Objects&, GameCore::Player::Governors&, const GameCore::Governor::Instance*, Id subtype, Id value);
Object MakeObject(Objects&, const Congress::EmergencyStore&, GameCore::City::CManager, Congress::EmergencyStore::Key);
Congress::EmergencyStore::Key MakeEmergencyReference(Id target, Id type, Id start);

// Managers and the owner pool must outlive their bound callbacks and owners.
void BindCongressObjects(EventRules&, GameCore::Congress::Manager&);
void BindRouteObjects(Objects&, Collections::TradeRoster&, GameCore::Trade::Manager&);

} // namespace Simulation::Modifiers::Events
