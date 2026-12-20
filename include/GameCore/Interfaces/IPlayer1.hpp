#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayer1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8d150
    IPlayer1();
    // XP2 declaration 0x2c8d170
    static ::Types::GUID GetInterfaceId();

    virtual int GetScore() const = 0;
    virtual GameCore::EraTypes GetEra() const = 0;
    virtual GameCore::CivilizationTypes GetCivilization() const = 0;
    virtual GameCore::PlayerTypes GetID() const = 0;
    virtual GameCore::TeamTypes GetTeam() const = 0;
    virtual bool IsTurnActive() const = 0;
    virtual bool IsSimultaneousTurns() const = 0;
    virtual bool NeedsTurnActiveUpdate() const = 0;
    virtual bool PreviouslyActiveThisTurn() const = 0;
    virtual bool IsAlive() const = 0;
    virtual bool WasEverAlive() const = 0;
    virtual bool IsMajor() const = 0;
    virtual bool IsMinor() const = 0;
    virtual bool IsHuman() const = 0;
    virtual bool IsBarbarian() const = 0;
    virtual GameCore::FixedPoint GetYieldRate(GameCore::YieldTypes) const = 0;
    virtual GameCore::FixedPoint GetGoldBalance() const = 0;
    virtual GameCore::FixedPoint GetFaithBalance() const = 0;
    virtual int GetFavor() const = 0;
    virtual IPlayerTechs1* EditTechs() = 0;
    virtual const IPlayerTechs1* GetTechs() const = 0;
    virtual IPlayerCulture1* EditCulture() = 0;
    virtual const IPlayerCulture1* GetCulture() const = 0;
    virtual IPlayerDiplomacy1* EditDiplomacy() = 0;
    virtual const IPlayerDiplomacy1* GetDiplomacy() const = 0;
    virtual IPlayerReligion1* EditReligion() = 0;
    virtual const IPlayerReligion1* GetReligion() const = 0;
    virtual IPlayerTrade1* EditTrade() = 0;
    virtual const IPlayerTrade1* GetTrade() const = 0;
    virtual IPlayerTreasury1* EditTreasury() = 0;
    virtual const IPlayerTreasury1* GetTreasury() const = 0;
    virtual IPlayerUnits1* EditUnits() = 0;
    virtual const IPlayerUnits1* GetUnits() const = 0;
    virtual IPlayerCities1* EditCities() = 0;
    virtual const IPlayerCities1* GetCities() const = 0;
    virtual IPlayerDistricts1* EditDistricts() = 0;
    virtual const IPlayerDistricts1* GetDistricts() const = 0;
    virtual IPlayerGreatPeoplePoints1* EditGreatPeoplePoints() = 0;
    virtual const IPlayerGreatPeoplePoints1* GetGreatPeoplePoints() const = 0;
    virtual IPlayerInfluence1* EditInfluence() = 0;
    virtual const IPlayerInfluence1* GetInfluence() const = 0;
    virtual IInfluenceMap1* EditInfluenceMap() = 0;
    virtual const IInfluenceMap1* GetInfluenceMap() const = 0;
    virtual void FillCache(GameCore::Player::Reflection::Constants1*) const = 0;
    virtual void FillCache(GameCore::Player::Reflection::Variants1*, bool) const = 0;
    virtual void Push(lua_State*) const = 0;
};

} // namespace GameCore::Interfaces
