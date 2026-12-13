#pragma once

#if 0 // XP2 scaffold
// GameEffects::Objects::CombatResults
namespace GameEffects::Objects {
class CombatResults : public GameEffects::Objects::ModifierObject, public GameEffects::ICombatResultsInterface, public GameEffects::IPlotInterface, public GameEffects::IRandomInterface {
public:
    // XP2 declaration 0x2372b80
    CombatResults(const GameCore::Combat::Results * results);
    // XP2 declaration 0x2372c40
    virtual ~CombatResults();  // virtual slot 0
    // XP2 declaration 0x2372c60
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2372d00
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x2372df0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x2373020
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x2372c80
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x2372cc0
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x2372f30
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x2372fc0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;  // virtual slot 24
    // XP2 declaration 0x2373030  stock effect-adapter
    virtual const GameCore::Combat::Results * GetCombatResults() const;  // virtual slot 26
    // XP2 declaration 0x2373050  stock effect-adapter
    virtual const GameEffects::PlotReference GetPlot() const;  // virtual slot 27
    // XP2 declaration 0x23730a0  stock effect-adapter
    virtual const GameEffects::PlotIndex GetPlotIndex() const;  // virtual slot 28
    // XP2 declaration 0x23730e0  stock effect-adapter
    virtual const GameCore::PlotCoord GetPlotLocation() const;  // virtual slot 29
    // XP2 declaration 0x2434eb0  stock effect-adapter
    virtual bool IsFixedLocation() const;  // virtual slot 30
    // XP2 declaration 0x2373120
    virtual int GetRandomValue(int iIndex) const;  // virtual slot 31
private:
    const GameCore::Combat::Results * m_CombatResults;  // offset 0x110
    enum RandNumber { size = 3, };
    int m_RandNumbers[3];  // offset 0x118
};
}
#endif // XP2 scaffold
