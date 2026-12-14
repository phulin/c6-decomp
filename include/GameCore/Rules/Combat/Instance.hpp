#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Rules/Combat/Shared/Instance.hpp"
#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Rules::Combat {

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
    // XP2 declaration 0x2bd8950
    virtual void Uninitialize();
    // XP2 declaration 0x2be0030
    bool IsBetterAntiAirThan(const GameCore::Unit::Instance * pNewUnit, const GameCore::Unit::Instance * pExistingUnit, const GameCore::District::Instance * pkAttacker);
    // XP2 declaration 0x2be0dd0
    bool CanDeployWMD(const GameCore::District::Instance * pkAttacker, int iInitialDamage, GameCore::Combat::Results * pkResults);
protected:
    // XP2 declaration 0x2be0e50
    bool CanWMDStrikePlayer(GameCore::PlayerTypes eAttackingPlayer, GameCore::PlayerTypes eDefendingPlayer);
public:
    // XP2 declaration 0x2be0e60
    bool CanWMDStrikePlot(const GameCore::PlayerTypes eAttacker, const GameCore::WMDTypes eWMD, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2be25b0
    virtual ~Instance();
    // XP2 declaration 0x2be25d0
    virtual unsigned int GetID() const;
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace GameCore::Rules::Combat
