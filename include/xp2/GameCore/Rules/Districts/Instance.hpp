#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Rules/Districts/Shared/Instance.hpp"
#include "xp2/GameCore/Rules/IInstance.hpp"

namespace xp2::GameCore::Rules::Districts {

class Instance : public GameCore::Rules::Districts::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2be2c20
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be2c40
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be2c50
    Instance();
    // XP2 declaration 0x2be2c80
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2be2c90
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2be2cc0
    virtual void Uninitialize();
    // XP2 declaration 0x2be2d50
    virtual ~Instance();
    // XP2 declaration 0x2be2d70
    virtual unsigned int GetID() const;
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace xp2::GameCore::Rules::Districts
