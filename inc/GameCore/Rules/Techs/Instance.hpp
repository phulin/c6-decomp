#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Rules/IInstance.hpp"
#include "GameCore/Rules/Techs/Shared/Instance.hpp"
#include "uint.hpp"

namespace GameCore::Rules::Techs {

class Instance : public GameCore::Rules::Techs::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bf2380
    Instance();
    // XP2 declaration 0x2bf2350
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bf2370
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bf2440
    virtual uint GetID() const;
    // XP2 declaration 0x2bf23d0
    virtual void Initialize();
    // XP2 declaration 0x2bf23e0
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bf23f0
    virtual void Uninitialize();
    // XP2 declaration 0x2bf23b0
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bf23c0
    virtual void Write(::Serialization::OStream & stream);
};

} // namespace GameCore::Rules::Techs
