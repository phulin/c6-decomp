#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"

#include <string>

namespace Simulation::Modifiers::Events {

struct EmergencyInterface : ObjectInterface {
    virtual Congress::EmergencyStore::Key GetEmergency() const = 0;
};

}

namespace GameEffects::Objects {

struct Emergency final : ModifierObject, Simulation::Modifiers::Events::EmergencyInterface, Simulation::Modifiers::Events::GameInterface, Simulation::Modifiers::Events::PlayerInterface, Simulation::Modifiers::Events::CityInterface {
    Emergency(Simulation::Modifiers::Events::Objects& objects, const Simulation::Congress::EmergencyStore& store,
                    GameCore::City::CManager cities, Simulation::Congress::EmergencyStore::Key key);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject& other) const override;
    bool IsTemporary() const;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report);
    Simulation::Modifiers::Events::Game* EditGame() override;
    const Simulation::Modifiers::Events::Game* GetGame() const override;
    Simulation::Congress::EmergencyStore::Key GetEmergency() const override;
    Simulation::Modifiers::Events::Player* EditPlayer() override;
    const Simulation::Modifiers::Events::Player* GetPlayer() const override;
    GameCore::PlayerTypes GetPlayerId() const override;
    Simulation::Modifiers::Events::City* EditCity() override;
    const Simulation::Modifiers::Events::City* GetCity() const override;
    Simulation::Modifiers::Events::Component GetCityComponentId() const override;
private:
    Simulation::Modifiers::Events::Objects& objects;
    const Simulation::Congress::EmergencyStore& store;
    GameCore::City::CManager cities;
    Simulation::Congress::EmergencyStore::Key key;

public:
    // XP2 declaration 0x23eac60
    void Destruct();
    // XP2 declaration 0x23eaca0
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const;
    // XP2 declaration 0x23eace0
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const;
    // XP2 declaration 0x23eafa0
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23eb120
    bool operator<(const GameEffects::IModifierObject & rhs) const;
};

} // namespace GameEffects::Objects
