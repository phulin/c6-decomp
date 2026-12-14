#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class NationalParks : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2a04bf0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a04de0
    // XP2 declaration 0x2a04e10
    virtual ~NationalParks();
    // XP2 declaration 0x2a06ff0
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a07040
    bool RestoreVisibility();
    // XP2 declaration 0x2a07090
    int GetTourismFromParkAt(int plotIndex) const;
    // XP2 declaration 0x2a07260
    // DWARF: void GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * parkPlot, const GameCore::City::Instance * parkCity, Types::Vector<GameCore::City::Instance *, Types::LinearAlloc::Default<1, 0> > & cities) const;
    void GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * parkPlot, const GameCore::City::Instance * parkCity, xp2::Type<"Types::Vector<GameCore::City::Instance *, Types::LinearAlloc::Default<1, 0> >"> & cities) const;
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const uint"> GAME_NATIONAL_PARKS;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::NationalParks>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::ParkData, eastl::allocator>, GameCore::Game::NationalParks>"> m_kParks;  // 0xb0
};

} // namespace xp2::GameCore::Game
