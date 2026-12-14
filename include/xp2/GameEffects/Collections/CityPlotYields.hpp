#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class CityPlotYields : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x233f7b0
    // XP2 declaration 0x233f810
    virtual ~CityPlotYields();
    // XP2 declaration 0x233f830
    static const char * GetTypeName();
    // XP2 declaration 0x233f840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x245c440
    CityPlotYields();
private:
    GameEffects::PlotYields * m_PlotYields;  // 0x58
    xp2::Type<"GameCore::Player::ComponentID"> m_CityId;  // 0x60
    xp2::Type<"GameCore::Message::Handle"> m_OnPlotYieldsCollectionItemAddedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
