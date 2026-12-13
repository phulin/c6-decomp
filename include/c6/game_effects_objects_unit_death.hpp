#pragma once

#if 0 // XP2 scaffold
// GameEffects::Objects::UnitDeath
namespace GameEffects::Objects {
class UnitDeath : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface, public GameEffects::IPlotInterface, public GameEffects::IUnitDeathInterface, public GameEffects::IRandomInterface {
public:
    // XP2 declaration 0x2373150
    UnitDeath(const GameCore::Combat::Results * combatResults, int UniqueID);
    // XP2 declaration 0x2373470
    virtual ~UnitDeath();  // virtual slot 0
    // XP2 declaration 0x2373490
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2373530
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x2373650
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x2373880
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23734b0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23734f0
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x2373790
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x2373820
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;  // virtual slot 24
    // XP2 declaration 0x2373890  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 26
    // XP2 declaration 0x2373460  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 27
    // XP2 declaration 0x23738c0  stock effect-adapter
    virtual const GameEffects::PlotReference GetPlot() const;  // virtual slot 28
    // XP2 declaration 0x23738f0  stock effect-adapter
    virtual const GameEffects::PlotIndex GetPlotIndex() const;  // virtual slot 29
    // XP2 declaration 0x2373920  stock effect-adapter
    virtual const GameCore::PlotCoord GetPlotLocation() const;  // virtual slot 30
    // XP2 declaration 0x2373960
    virtual bool IsFixedLocation() const;  // virtual slot 31
    // XP2 declaration 0x2434ed0
    virtual const GameCore::UnitTypes GetVictimUnitType() const;  // virtual slot 32
    // XP2 declaration 0x2434ee0
    virtual const GameCore::PlayerTypes GetVictimPlayerType() const;  // virtual slot 33
    // XP2 declaration 0x2434ef0
    virtual const GameCore::UnitTypes GetKillerUnitType() const;  // virtual slot 34
    // XP2 declaration 0x2434f00
    virtual const GameCore::DistrictTypes GetKillerDistrictType() const;  // virtual slot 35
    // XP2 declaration 0x2434f10
    virtual const GameCore::PlayerTypes GetKillerPlayerType() const;  // virtual slot 36
    // XP2 declaration 0x2434f20
    virtual const int GetTurnOfDeath() const;  // virtual slot 37
    // XP2 declaration 0x2373980
    virtual int GetRandomValue(int iIndex) const;  // virtual slot 38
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
