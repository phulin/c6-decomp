#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerPlotYields : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2341d50
    // XP2 declaration 0x2341db0
    virtual ~PlayerPlotYields();
    // XP2 declaration 0x2341dd0
    static const char * GetTypeName();
    // XP2 declaration 0x2341de0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24640b0
    PlayerPlotYields();
private:
    GameEffects::PlotYields * m_PlotYields;  // 0x58
    GameCore::PlayerTypes m_ePlayer;  // 0x60
    xp2::Type<"GameCore::Message::Handle"> m_OnPlotYieldsCollectionItemAddedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
