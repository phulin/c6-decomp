#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::Player
namespace GameCore::Exports {
class Player : public GameCore::Interfaces::IPlayer1 {
public:
    // XP2 declaration 0x2c8c2e0
    Player(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2c8c340
    Player(const GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x2c8c380
    ~Player();
    // XP2 declaration 0x2c8c3c0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8c560
    virtual int GetScore() const;  // virtual slot 2
    // XP2 declaration 0x2c8c580
    virtual GameCore::EraTypes GetEra() const;  // virtual slot 3
    // XP2 declaration 0x2c8c5a0
    virtual GameCore::CivilizationTypes GetCivilization() const;  // virtual slot 4
    // XP2 declaration 0x2c8c5c0
    virtual GameCore::PlayerTypes GetID() const;  // virtual slot 5
    // XP2 declaration 0x2c8c5e0
    virtual GameCore::TeamTypes GetTeam() const;  // virtual slot 6
    // XP2 declaration 0x2c8c600
    virtual bool IsTurnActive() const;  // virtual slot 7
    // XP2 declaration 0x2c8c620
    virtual bool IsSimultaneousTurns() const;  // virtual slot 8
    // XP2 declaration 0x2c8c640
    virtual bool NeedsTurnActiveUpdate() const;  // virtual slot 9
    // XP2 declaration 0x2c8c660
    virtual bool PreviouslyActiveThisTurn() const;  // virtual slot 10
    // XP2 declaration 0x2c8c680
    virtual bool IsAlive() const;  // virtual slot 11
    // XP2 declaration 0x2c8c6a0
    virtual bool WasEverAlive() const;  // virtual slot 12
    // XP2 declaration 0x2c8c6c0
    virtual bool IsMajor() const;  // virtual slot 13
    // XP2 declaration 0x2c8c6e0
    virtual bool IsMinor() const;  // virtual slot 14
    // XP2 declaration 0x2c8c700
    virtual bool IsHuman() const;  // virtual slot 15
    // XP2 declaration 0x2c8c720
    virtual bool IsBarbarian() const;  // virtual slot 16
    // XP2 declaration 0x2c8c740
    virtual GameCore::FixedPoint GetYieldRate(GameCore::YieldTypes eYield) const;  // virtual slot 17
    // XP2 declaration 0x2c8c770
    virtual GameCore::FixedPoint GetGoldBalance() const;  // virtual slot 18
    // XP2 declaration 0x2c8c7b0
    virtual GameCore::FixedPoint GetFaithBalance() const;  // virtual slot 19
    // XP2 declaration 0x2c8c7f0
    virtual int GetFavor() const;  // virtual slot 20
    // XP2 declaration 0x2c8c810
    virtual GameCore::Interfaces::IPlayerTechs1 * EditTechs();  // virtual slot 21
    // XP2 declaration 0x2c8c860
    virtual const GameCore::Interfaces::IPlayerTechs1 * GetTechs() const;  // virtual slot 22
    // XP2 declaration 0x2c8c8d0
    virtual GameCore::Interfaces::IPlayerCulture1 * EditCulture();  // virtual slot 23
    // XP2 declaration 0x2c8c920
    virtual const GameCore::Interfaces::IPlayerCulture1 * GetCulture() const;  // virtual slot 24
    // XP2 declaration 0x2c8c990
    virtual GameCore::Interfaces::IPlayerDiplomacy1 * EditDiplomacy();  // virtual slot 25
    // XP2 declaration 0x2c8c9e0
    virtual const GameCore::Interfaces::IPlayerDiplomacy1 * GetDiplomacy() const;  // virtual slot 26
    // XP2 declaration 0x2c8cbd0
    virtual GameCore::Interfaces::IPlayerReligion1 * EditReligion();  // virtual slot 27
    // XP2 declaration 0x2c8cc20
    virtual const GameCore::Interfaces::IPlayerReligion1 * GetReligion() const;  // virtual slot 28
    // XP2 declaration 0x2c8ca50
    virtual GameCore::Interfaces::IPlayerTrade1 * EditTrade();  // virtual slot 29
    // XP2 declaration 0x2c8caa0
    virtual const GameCore::Interfaces::IPlayerTrade1 * GetTrade() const;  // virtual slot 30
    // XP2 declaration 0x2c8cb10
    virtual GameCore::Interfaces::IPlayerTreasury1 * EditTreasury();  // virtual slot 31
    // XP2 declaration 0x2c8cb60
    virtual const GameCore::Interfaces::IPlayerTreasury1 * GetTreasury() const;  // virtual slot 32
    // XP2 declaration 0x2c8cc90
    virtual GameCore::Interfaces::IPlayerUnits1 * EditUnits();  // virtual slot 33
    // XP2 declaration 0x2c8cce0
    virtual const GameCore::Interfaces::IPlayerUnits1 * GetUnits() const;  // virtual slot 34
    // XP2 declaration 0x2c8cd50
    virtual GameCore::Interfaces::IPlayerCities1 * EditCities();  // virtual slot 35
    // XP2 declaration 0x2c8cda0
    virtual const GameCore::Interfaces::IPlayerCities1 * GetCities() const;  // virtual slot 36
    // XP2 declaration 0x2c8ce10
    virtual GameCore::Interfaces::IPlayerDistricts1 * EditDistricts();  // virtual slot 37
    // XP2 declaration 0x2c8ce60
    virtual const GameCore::Interfaces::IPlayerDistricts1 * GetDistricts() const;  // virtual slot 38
    // XP2 declaration 0x2c8ced0
    virtual GameCore::Interfaces::IPlayerGreatPeoplePoints1 * EditGreatPeoplePoints();  // virtual slot 39
    // XP2 declaration 0x2c8cf20
    virtual const GameCore::Interfaces::IPlayerGreatPeoplePoints1 * GetGreatPeoplePoints() const;  // virtual slot 40
    // XP2 declaration 0x2c8cf90
    virtual GameCore::Interfaces::IPlayerInfluence1 * EditInfluence();  // virtual slot 41
    // XP2 declaration 0x2c8cfe0
    virtual const GameCore::Interfaces::IPlayerInfluence1 * GetInfluence() const;  // virtual slot 42
    // XP2 declaration 0x2c8d050
    virtual GameCore::Interfaces::IInfluenceMap1 * EditInfluenceMap();  // virtual slot 43
    // XP2 declaration 0x2c8d0a0
    virtual const GameCore::Interfaces::IInfluenceMap1 * GetInfluenceMap() const;  // virtual slot 44
    // XP2 declaration 0x2c8d110
    virtual void FillCache(GameCore::Player::Reflection::Constants1 * pkData) const;  // virtual slot 45
    // XP2 declaration 0x2c8d120
    virtual void FillCache(GameCore::Player::Reflection::Variants1 * pkData, bool bOnlyChanged) const;  // virtual slot 46
    // XP2 declaration 0x2c8d130
    virtual void Push(lua_State * L) const;  // virtual slot 47
protected:
    GameCore::Player::Instance * m_pkPlayer;  // offset 0x8
    const GameCore::Cache::Player::Instance * m_pkCachePlayer;  // offset 0x10
    // XP2 declaration 0x2c8c550
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8d190
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8d200
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8c2c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8c2d0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
