#pragma once

#include "c6/game_effects_interfaces_objects.hpp"
#include "c6/combat_results.hpp"

namespace c6::modifiers::events {

struct UnitDeathInterface : ObjectInterface {
    virtual Id GetVictimUnitType() const = 0;
    virtual Id GetVictimPlayerType() const = 0;
    virtual Id GetKillerUnitType() const = 0;
    virtual Id GetKillerDistrictType() const = 0;
    virtual Id GetKillerPlayerType() const = 0;
    virtual Id GetTurnOfDeath() const = 0;
};

struct UnitDeathObject final : ModifierObject, PlotInterface, GameInterface, UnitDeathInterface, RandomInterface {
    UnitDeathObject(Objects& objects, const ranged_operations::Results* results, Id unique_id);
    ObjectTypeId GetTypeId() const override;
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    bool IsTemporary() const;
    bool Less(const ModifierObject& other) const override;
    bool Equal(const ModifierObject& other) const override;
    Game* EditGame() override;
    const Game* GetGame() const override;
    const Map::Plot* GetPlot() const override;
    Id GetPlotIndex() const override;
    PlotCoord GetPlotLocation() const override;
    bool IsFixedLocation() const;
    Id GetVictimUnitType() const override;
    Id GetVictimPlayerType() const override;
    Id GetKillerUnitType() const override;
    Id GetKillerDistrictType() const override;
    Id GetKillerPlayerType() const override;
    Id GetTurnOfDeath() const override;
    Id GetRandomValue(Id index) const override;
private:
    Objects& objects;
    Id unique_id;
    Id victim_unit = -1, victim_player = -1, killer_player = -1, killer_unit = -1, killer_district = -1;
    PlotCoord location = PlotCoord::Default();
    Id turn = -1;
    std::array<Id, 3> rolls{100, 100, 100};
};

Object MakeObject(Objects& objects, const ranged_operations::Results* results, Id unique_id);

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::UnitDeath
namespace GameEffects::Objects {
class UnitDeath : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface, public GameEffects::IPlotInterface, public GameEffects::IUnitDeathInterface, public GameEffects::IRandomInterface {
public:
    // XP2 declaration 0x2373470
    virtual ~UnitDeath();  // virtual slot 0
    // XP2 declaration 0x2373650
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23734b0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23734f0
    virtual std::__1::string GetName() const;  // virtual slot 7
private:
    int m_UniqueID;  // offset 0x118
    GameCore::UnitTypes m_VictimUnit;  // offset 0x11c
    GameCore::PlayerTypes m_VictimPlayer;  // offset 0x120
    GameCore::PlayerTypes m_KillingPlayer;  // offset 0x124
    GameCore::UnitTypes m_KillingUnit;  // offset 0x128
    GameCore::DistrictTypes m_KillingDistrict;  // offset 0x12c
    GameCore::PlotCoord m_PlotID;  // offset 0x130
    int m_Turn;  // offset 0x138
    enum RandNumber { size = 3, };
    int m_RandNumbers[3];  // offset 0x13c
};
}
#endif // XP2 scaffold
