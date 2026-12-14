#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Rules/Economic/Shared/Instance.hpp"
#include "xp2/GameCore/Rules/IInstance.hpp"

namespace xp2::GameCore::Rules::Economic {

class Instance : public GameCore::Rules::Economic::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2be2de0
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be2e00
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be2e10
    Instance();
    // XP2 declaration 0x2be2e30
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2be2e40
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2be2e70
    virtual void Uninitialize();
    // XP2 declaration 0x2be36f0
    bool IsPopulationDistrict(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2be3930
    int AdjustForGameSpeedInverted(int iStandardSpeedValue);
    // XP2 declaration 0x2be52f0
    int GetFavorForEmergency();
    // XP2 declaration 0x2be5300
    int GetPlayerFavorForMemberSucceedEmergency(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2be5350
    int GetPlayerFavorForTargetSucceedEmergency(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2be5c70
    virtual ~Instance();
    // XP2 declaration 0x2be5c90
    virtual unsigned int GetID() const;
private:
    xp2::Type<"const int"> FAVOR_CONSTANT;
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace xp2::GameCore::Rules::Economic
