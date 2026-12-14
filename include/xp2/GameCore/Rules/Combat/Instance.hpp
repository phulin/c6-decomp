#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Rules/Combat/Shared/Instance.hpp"
#include "xp2/GameCore/Rules/IInstance.hpp"

namespace xp2::GameCore::Rules::Combat {

class Instance : public GameCore::Rules::Combat::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bd88b0
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bd88d0
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bd88e0
    Instance();
    // XP2 declaration 0x2bd8910
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bd8920
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2bd8940
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bd8950
    virtual void Uninitialize();
    // XP2 declaration 0x2bde1a0
    GameCore::FixedPoint GetPopulationDefenseBoost(int iPopulation);
    // XP2 declaration 0x2be0030
    bool IsBetterAntiAirThan(const GameCore::Unit::Instance * pNewUnit, const GameCore::Unit::Instance * pExistingUnit, const GameCore::District::Instance * pkAttacker);
    // XP2 declaration 0x2be05b0
    bool CanAttackTarget(const GameCore::District::Instance * pkAttacker, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType);
    // XP2 declaration 0x2be0630
    bool CanAttackTarget(GameCore::PlayerTypes eAttacker, const GameCore::Unit::Instance * pkDefender, GameCore::CombatTypes eCombatType);
    // XP2 declaration 0x2be0900
    int CalculateAdditionalPlunder(const GameCore::Unit::Instance * pkAttacker, GameCore::DistrictTypes eDistrict, int iAmount);
    // XP2 declaration 0x2be0dd0
    bool CanDeployWMD(const GameCore::District::Instance * pkAttacker, int iInitialDamage, GameCore::Combat::Results * pkResults);
protected:
    // XP2 declaration 0x2be0e50
    bool CanWMDStrikePlayer(GameCore::PlayerTypes eAttackingPlayer, GameCore::PlayerTypes eDefendingPlayer);
public:
    // XP2 declaration 0x2be0e60
    bool CanWMDStrikePlot(const GameCore::PlayerTypes eAttacker, const GameCore::WMDTypes eWMD, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2be1310
    bool HasRivalUnit(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::ComponentIDFixedVector & kCompareList);
    // XP2 declaration 0x2be15f0
    bool HasRivalUnit(const GameCore::Map::ComponentIDFixedVector & kList1, const GameCore::Map::ComponentIDFixedVector & kList2);
    // XP2 declaration 0x2be25b0
    virtual ~Instance();
    // XP2 declaration 0x2be25d0
    virtual unsigned int GetID() const;
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace xp2::GameCore::Rules::Combat
