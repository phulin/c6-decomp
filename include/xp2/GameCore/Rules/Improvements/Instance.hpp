#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Rules/IInstance.hpp"
#include "xp2/GameCore/Rules/Improvements/Shared/Instance.hpp"

namespace xp2::GameCore::Rules::Improvements {

class Instance : public GameCore::Rules::Improvements::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bea8c0
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bea8e0
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bea8f0
    Instance();
    // XP2 declaration 0x2bea920
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bea930
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2bea960
    virtual void Uninitialize();
    // XP2 declaration 0x2bec190
    virtual ~Instance();
    // XP2 declaration 0x2bec1b0
    virtual unsigned int GetID() const;
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace xp2::GameCore::Rules::Improvements
