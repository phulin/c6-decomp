#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class FeaturePlots {
protected:
    // XP2 declaration 0x2a427c0
    void Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2a42810
    void Read(Serialization::IStream & loadFrom);
public:
    // XP2 declaration 0x2a428c0
    FeaturePlots(GameCore::Map::Instance * pkParent);
    // XP2 declaration 0x2a428e0
    ~FeaturePlots();
    // XP2 declaration 0x2a429b0
    void Clear(int iX, int iY);
    // XP2 declaration 0x2a42aa0
    static const GameCore::Map::FeatureLayout * GetLayout(unsigned int uiIndex);
private:
    bool m_bInitialized;  // 0x0
    GameCore::Map::Instance * m_pkParent;  // 0x8
};

} // namespace xp2::GameCore::Map
