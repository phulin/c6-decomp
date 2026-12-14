#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Rules/IInstance.hpp"
#include "xp2/GameCore/Rules/Placement/Shared/Instance.hpp"

namespace xp2::GameCore::Rules::Placement {

class Instance : public GameCore::Rules::Placement::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bef0f0
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bef110
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bef120
    Instance();
    // XP2 declaration 0x2bef330
    virtual void Uninitialize();
    // XP2 declaration 0x2bf10a0
    virtual ~Instance();
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace xp2::GameCore::Rules::Placement
