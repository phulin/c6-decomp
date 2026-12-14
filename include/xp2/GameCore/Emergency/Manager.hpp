#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Emergency {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x292a450
    static GameCore::Emergency::Manager * CreateComponent();
    // XP2 declaration 0x292a620
    // XP2 declaration 0x292a680
    virtual ~Manager();
    // XP2 declaration 0x292d0c0
    const GameCore::Game::Instance * GetParent() const;
private:
    // XP2 declaration 0x2931400
    void CheckNuclearStart(const GameCore::Player::Instance * pTarget, const GameCore::PlotCoord &, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x29319a0
    // DWARF: void GetLowestLoyaltyCities(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & sortedCities, uint numCities, GameCore::PlayerTypes ePlayer) const;
    void GetLowestLoyaltyCities(xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & sortedCities, unsigned int numCities, GameCore::PlayerTypes ePlayer) const;
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const uint"> GAME_EMERGENCY_LOGGING;
    xp2::Type<"Types::Vector<GameCore::Message::Handle, Types::LinearAlloc::Default<1, 0> >"> m_scoreHandles;  // 0x18
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerDestroyed;  // 0x30
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStart;  // 0x40
    xp2::Type<"Types::Vector<GameCore::Message::Handle, Types::LinearAlloc::Default<1, 0> >"> m_handles;  // 0x50
    xp2::Type<"GameCore::Emergency::Manager::EmergencyItems"> m_Emergencies;  // 0x68
    xp2::Type<"GameCore::Emergency::Manager::EmergencyItems"> m_tempEmergencies;  // 0x80
    xp2::Type<"GameCore::Emergency::Manager::EmergencySignals"> m_EmergencySignals;  // 0x98
};

} // namespace xp2::GameCore::Emergency
