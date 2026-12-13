#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayer1
namespace GameCore::Interfaces {
class IPlayer1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d150
    IPlayer1();
    // XP2 declaration 0x2c8d170
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetScore() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::EraTypes GetEra() const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::CivilizationTypes GetCivilization() const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::PlayerTypes GetID() const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::TeamTypes GetTeam() const = 0;  // virtual slot 6
    // No separate body
    virtual bool IsTurnActive() const = 0;  // virtual slot 7
    // No separate body
    virtual bool IsSimultaneousTurns() const = 0;  // virtual slot 8
    // No separate body
    virtual bool NeedsTurnActiveUpdate() const = 0;  // virtual slot 9
    // No separate body
    virtual bool PreviouslyActiveThisTurn() const = 0;  // virtual slot 10
    // No separate body
    virtual bool IsAlive() const = 0;  // virtual slot 11
    // No separate body
    virtual bool WasEverAlive() const = 0;  // virtual slot 12
    // No separate body
    virtual bool IsMajor() const = 0;  // virtual slot 13
    // No separate body
    virtual bool IsMinor() const = 0;  // virtual slot 14
    // No separate body
    virtual bool IsHuman() const = 0;  // virtual slot 15
    // No separate body
    virtual bool IsBarbarian() const = 0;  // virtual slot 16
    // No separate body
    virtual GameCore::FixedPoint GetYieldRate(GameCore::YieldTypes) const = 0;  // virtual slot 17
    // No separate body
    virtual GameCore::FixedPoint GetGoldBalance() const = 0;  // virtual slot 18
    // No separate body
    virtual GameCore::FixedPoint GetFaithBalance() const = 0;  // virtual slot 19
    // No separate body
    virtual int GetFavor() const = 0;  // virtual slot 20
    // No separate body
    virtual GameCore::Interfaces::IPlayerTechs1 * EditTechs() = 0;  // virtual slot 21
    // No separate body
    virtual const GameCore::Interfaces::IPlayerTechs1 * GetTechs() const = 0;  // virtual slot 22
    // No separate body
    virtual GameCore::Interfaces::IPlayerCulture1 * EditCulture() = 0;  // virtual slot 23
    // No separate body
    virtual const GameCore::Interfaces::IPlayerCulture1 * GetCulture() const = 0;  // virtual slot 24
    // No separate body
    virtual GameCore::Interfaces::IPlayerDiplomacy1 * EditDiplomacy() = 0;  // virtual slot 25
    // No separate body
    virtual const GameCore::Interfaces::IPlayerDiplomacy1 * GetDiplomacy() const = 0;  // virtual slot 26
    // No separate body
    virtual GameCore::Interfaces::IPlayerReligion1 * EditReligion() = 0;  // virtual slot 27
    // No separate body
    virtual const GameCore::Interfaces::IPlayerReligion1 * GetReligion() const = 0;  // virtual slot 28
    // No separate body
    virtual GameCore::Interfaces::IPlayerTrade1 * EditTrade() = 0;  // virtual slot 29
    // No separate body
    virtual const GameCore::Interfaces::IPlayerTrade1 * GetTrade() const = 0;  // virtual slot 30
    // No separate body
    virtual GameCore::Interfaces::IPlayerTreasury1 * EditTreasury() = 0;  // virtual slot 31
    // No separate body
    virtual const GameCore::Interfaces::IPlayerTreasury1 * GetTreasury() const = 0;  // virtual slot 32
    // No separate body
    virtual GameCore::Interfaces::IPlayerUnits1 * EditUnits() = 0;  // virtual slot 33
    // No separate body
    virtual const GameCore::Interfaces::IPlayerUnits1 * GetUnits() const = 0;  // virtual slot 34
    // No separate body
    virtual GameCore::Interfaces::IPlayerCities1 * EditCities() = 0;  // virtual slot 35
    // No separate body
    virtual const GameCore::Interfaces::IPlayerCities1 * GetCities() const = 0;  // virtual slot 36
    // No separate body
    virtual GameCore::Interfaces::IPlayerDistricts1 * EditDistricts() = 0;  // virtual slot 37
    // No separate body
    virtual const GameCore::Interfaces::IPlayerDistricts1 * GetDistricts() const = 0;  // virtual slot 38
    // No separate body
    virtual GameCore::Interfaces::IPlayerGreatPeoplePoints1 * EditGreatPeoplePoints() = 0;  // virtual slot 39
    // No separate body
    virtual const GameCore::Interfaces::IPlayerGreatPeoplePoints1 * GetGreatPeoplePoints() const = 0;  // virtual slot 40
    // No separate body
    virtual GameCore::Interfaces::IPlayerInfluence1 * EditInfluence() = 0;  // virtual slot 41
    // No separate body
    virtual const GameCore::Interfaces::IPlayerInfluence1 * GetInfluence() const = 0;  // virtual slot 42
    // No separate body
    virtual GameCore::Interfaces::IInfluenceMap1 * EditInfluenceMap() = 0;  // virtual slot 43
    // No separate body
    virtual const GameCore::Interfaces::IInfluenceMap1 * GetInfluenceMap() const = 0;  // virtual slot 44
    // No separate body
    virtual void FillCache(GameCore::Player::Reflection::Constants1 *) const = 0;  // virtual slot 45
    // No separate body
    virtual void FillCache(GameCore::Player::Reflection::Variants1 *, bool) const = 0;  // virtual slot 46
    // No separate body
    virtual void Push(lua_State *) const = 0;  // virtual slot 47
};
}
#endif // XP2 scaffold
