#pragma once

#if 0 // XP2 scaffold
// GameEffects::Objects::ArtifactExtraction
namespace GameEffects::Objects {
class ArtifactExtraction : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface, public GameEffects::IPlotInterface, public GameEffects::IRandomInterface {
public:
    // XP2 declaration 0x23723d0
    ArtifactExtraction(GameCore::PlotCoord iPlotId, int iTurn);
    // XP2 declaration 0x23724a0
    virtual ~ArtifactExtraction();  // virtual slot 0
    // XP2 declaration 0x23724c0
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2372560
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x2372650
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23728e0
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23724e0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x2372520
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23727b0
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x2372860
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;  // virtual slot 24
    // XP2 declaration 0x23728f0  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 26
    // XP2 declaration 0x2372910  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 27
    // XP2 declaration 0x2372930  stock effect-adapter
    virtual const GameEffects::PlotReference GetPlot() const;  // virtual slot 28
    // XP2 declaration 0x2372960  stock effect-adapter
    virtual const GameEffects::PlotIndex GetPlotIndex() const;  // virtual slot 29
    // XP2 declaration 0x2372990  stock effect-adapter
    virtual const GameCore::PlotCoord GetPlotLocation() const;  // virtual slot 30
    // XP2 declaration 0x23729d0
    virtual bool IsFixedLocation() const;  // virtual slot 31
    // XP2 declaration 0x23729f0
    virtual int GetRandomValue(int iIndex) const;  // virtual slot 32
private:
    GameCore::PlotCoord m_PlotID;  // offset 0x110
    int m_Turn;  // offset 0x118
    enum RandNumber { size = 1, };
    int m_RandNumbers[1];  // offset 0x11c
};
}
#endif // XP2 scaffold
