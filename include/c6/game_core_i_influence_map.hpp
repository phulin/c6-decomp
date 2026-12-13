#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IInfluenceMap1
namespace GameCore::Interfaces {
class IInfluenceMap1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c89880
    IInfluenceMap1();
    // XP2 declaration 0x2c898a0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int NumCells() const = 0;  // virtual slot 2
    // No separate body
    virtual void FillCells(short *, uint) const = 0;  // virtual slot 3
    // No separate body
    virtual int Find(GameCore::PlotCoord) const = 0;  // virtual slot 4
    // No separate body
    virtual int Find(int) const = 0;  // virtual slot 5
};
}
#endif // XP2 scaffold
