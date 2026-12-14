#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/modifiers/events/interfaces_objects.hpp"
#include "c6/map/instance.hpp"
#include "c6/congress/congress.hpp"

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

public:
    // XP2 declaration 0x23eac60
    void Destruct();
    // XP2 declaration 0x23eaca0
    // DWARF: virtual std::__1::string GetTypeName() const;
    ::xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23eace0
    // DWARF: virtual std::__1::string GetName() const;
    ::xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23eafa0
    // DWARF: virtual std::__1::string ToString() const;
    ::xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23eb120
    bool operator<(const GameEffects::IModifierObject & rhs) const;
};

} // namespace c6::modifiers::events
