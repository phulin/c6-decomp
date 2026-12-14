#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Rules/Appeal/Shared/Instance.hpp"
#include "xp2/GameCore/Rules/IInstance.hpp"

namespace xp2::GameCore::Rules::Appeal {

class Instance : public GameCore::Rules::Appeal::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bd34f0
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bd3510
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bd3520
    Instance();
    // XP2 declaration 0x2bd3550
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bd3560
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2bd3580
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bd3590
    virtual void Uninitialize();
    // XP2 declaration 0x2bd3dc0
    virtual ~Instance();
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace xp2::GameCore::Rules::Appeal
