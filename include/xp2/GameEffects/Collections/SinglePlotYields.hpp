#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class SinglePlotYields : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2342310
    // XP2 declaration 0x2342370
    virtual ~SinglePlotYields();
    // XP2 declaration 0x2342390
    static const char * GetTypeName();
    // XP2 declaration 0x23423a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2465240
    SinglePlotYields();
private:
    GameEffects::PlotYields * m_PlotYields;  // 0x58
    GameEffects::PlotIndex m_PlotIndex;  // 0x60
    xp2::Type<"GameCore::Message::Handle"> m_OnPlotYieldsCollectionItemAddedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
