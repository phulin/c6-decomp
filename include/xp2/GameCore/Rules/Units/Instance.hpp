#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Rules/IInstance.hpp"
#include "xp2/GameCore/Rules/Units/Shared/Instance.hpp"

namespace xp2::GameCore::Rules::Units {

class Instance : public GameCore::Rules::Units::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bf3fb0
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf3fd0
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf3fe0
    Instance();
    // XP2 declaration 0x2bf4010
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bf4020
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2bf4040
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bf4050
    virtual void Uninitialize();
    // XP2 declaration 0x2bf56c0
    virtual ~Instance();
    // XP2 declaration 0x2bf56e0
    virtual unsigned int GetID() const;
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace xp2::GameCore::Rules::Units
