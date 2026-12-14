#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Rules/IInstance.hpp"
#include "xp2/GameCore/Rules/Movement/Shared/Instance.hpp"

namespace xp2::GameCore::Rules::Movement {

class Instance : public GameCore::Rules::Movement::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bece70
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bece90
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2becea0
    Instance();
    // XP2 declaration 0x2beced0
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2becee0
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2becf10
    virtual void Uninitialize();
    // XP2 declaration 0x2bed340
    bool IsInEnemyZOC(GameCore::PlayerTypes ePlayer, GameCore::DomainTypes eDomain, GameCore::ReligionTypes eReligion, GameCore::LayeredPlotCoord kLocation, GameCore::PlotCoord kFinalDestinationLocation, bool bWillBeStacked);
    // XP2 declaration 0x2beefe0
    virtual ~Instance();
    // XP2 declaration 0x2bef000
    virtual unsigned int GetID() const;
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace xp2::GameCore::Rules::Movement
