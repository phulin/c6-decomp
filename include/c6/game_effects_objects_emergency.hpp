#pragma once

#include "c6/effect_owners.hpp"
#include "c6/game_effects_interfaces_objects.hpp"
#include "c6/map_instance.hpp"
#include "c6/congress.hpp"

namespace c6::modifiers::events {

struct EmergencyInterface : ObjectInterface {
    virtual congress::EmergencyStore::Key GetEmergency() const = 0;
};

struct EmergencyObject final : ModifierObject, EmergencyInterface, GameInterface, PlayerInterface, CityInterface {
    EmergencyObject(Objects& objects, const congress::EmergencyStore& store,
                    map::CityManager cities, congress::EmergencyStore::Key key);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject& other) const override;
    bool IsTemporary() const;
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    Game* EditGame() override;
    const Game* GetGame() const override;
    congress::EmergencyStore::Key GetEmergency() const override;
    Player* EditPlayer() override;
    const Player* GetPlayer() const override;
    Id GetPlayerId() const override;
    City* EditCity() override;
    City* GetCity() const override;
    Component GetCityComponentId() const override;
private:
    Objects& objects;
    const congress::EmergencyStore& store;
    map::CityManager cities;
    congress::EmergencyStore::Key key;
};

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::Emergency
namespace GameEffects::Objects {
class Emergency : public GameEffects::Objects::ModifierObject, public GameEffects::IEmergencyInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface, public GameEffects::ICityInterface {
public:
    // XP2 declaration 0x23eac60
    virtual ~Emergency();  // virtual slot 0
    // XP2 declaration 0x23eafa0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23eaca0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23eace0
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23eb120
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
private:
    GameEffects::EmergencyReference m_Emergency;  // offset 0x118
};
}
#endif // XP2 scaffold
