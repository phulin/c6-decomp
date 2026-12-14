#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Rules/IInstance.hpp"
#include "xp2/GameCore/Rules/Yields/Shared/Instance.hpp"

namespace xp2::GameCore::Rules::Yields {

class Instance : public GameCore::Rules::Yields::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bf5a00
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf5a20
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf5a30
    Instance();
    // XP2 declaration 0x2bf5a60
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bf5a70
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2bf5aa0
    virtual void Uninitialize();
    // XP2 declaration 0x2bf6880
    int GetAdjacencyYield(const GameCore::Map::Plot::Instance * pkPlot, GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2bf6ba0
    virtual ~Instance();
    // XP2 declaration 0x2bf6bc0
    virtual unsigned int GetID() const;
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace xp2::GameCore::Rules::Yields
