#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Rules/Diplomacy/Shared/Instance.hpp"
#include "xp2/GameCore/Rules/IInstance.hpp"

namespace xp2::GameCore::Rules::Diplomacy {

class Instance : public GameCore::Rules::Diplomacy::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2be2680
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be26a0
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be26e0
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2be26f0
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2be2720
    virtual void Uninitialize();
    // XP2 declaration 0x2be2b60
    virtual ~Instance();
    // XP2 declaration 0x2be2b80
    virtual unsigned int GetID() const;
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace xp2::GameCore::Rules::Diplomacy
