#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Control::Handle
namespace GameCore::AI::Control {
class Handle {
public:
    // XP2 declaration 0x20182e0
    Handle();
    // XP2 declaration 0x20182f0
    ~Handle();
    // XP2 declaration 0x20183c0
    Handle(GameCore::AI::Control::Handle && other);
    // XP2 declaration 0x20183e0
    GameCore::AI::Control::Handle & operator=(GameCore::AI::Control::Handle && rhs);
    // XP2 declaration 0x2018410
    Handle(const GameCore::AI::Control::Handle & other);
    // XP2 declaration 0x2018470
    GameCore::AI::Control::Handle & operator=(const GameCore::AI::Control::Handle & rhs);
    // XP2 declaration 0x20184a0
    void InitializePostLoad();
    // XP2 declaration 0x2018510
    GameCore::AI::Control::Contract * get();
    // XP2 declaration 0x2018550
    const GameCore::AI::Control::Contract * get() const;
    // XP2 declaration 0x1fe3a80
    GameCore::AI::Control::Contract * operator->();
    // XP2 declaration 0x1fe4900
    const GameCore::AI::Control::Contract * operator->() const;
    // XP2 declaration 0x1fe5960
    GameCore::AI::Control::UnitRequestContract * As<GameCore::AI::Control::UnitRequestContract>();
    // XP2 declaration 0x26d16b0
    GameCore::AI::Control::TechResearchContract * As<GameCore::AI::Control::TechResearchContract>();
    // XP2 declaration 0x26d1760
    GameCore::AI::Control::CivicResearchContract * As<GameCore::AI::Control::CivicResearchContract>();
    // XP2 declaration 0x26e0210
    GameCore::AI::Control::PurchasePlotContract * As<GameCore::AI::Control::PurchasePlotContract>();
    // XP2 declaration 0x2702ed0
    GameCore::AI::Control::DiplomaticActionContract * As<GameCore::AI::Control::DiplomaticActionContract>();
    // XP2 declaration 0x1fe4c00
    const GameCore::AI::Control::UnitRequestContract * As<GameCore::AI::Control::UnitRequestContract>() const;
    // XP2 declaration 0x26d1670
    const GameCore::AI::Control::TechResearchContract * As<GameCore::AI::Control::TechResearchContract>() const;
    // XP2 declaration 0x26d1690
    const GameCore::AI::Control::CivicResearchContract * As<GameCore::AI::Control::CivicResearchContract>() const;
    // XP2 declaration 0x26e0200
    const GameCore::AI::Control::PurchasePlotContract * As<GameCore::AI::Control::PurchasePlotContract>() const;
    // XP2 declaration 0x2018430
    void Subscribe(GameCore::AI::Control::Contract * contract);
    // XP2 declaration 0x20184c0
    void Subscribe(GameCore::PlayerTypes player, GameCore::IDType id);
    // XP2 declaration 0x2018310
    void Release();
    // XP2 declaration 0x1fe48b0
    bool operator==(const GameCore::AI::Control::Contract * rhs) const;
    // XP2 declaration 0x1fe48d0
    bool operator!=(const GameCore::AI::Control::Contract * rhs) const;
    // XP2 declaration 0x2018560
    AutoVariableString toString() const;
private:
    GameCore::AI::Control::Contract * m_contract;  // offset 0x0
    GameCore::PlayerTypes m_player;  // offset 0x8
    GameCore::IDType m_id;  // offset 0xc
};
}
#endif // XP2 scaffold
