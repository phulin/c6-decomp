#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Rules/IInstance.hpp"
#include "GameCore/Rules/Religions/Shared/Instance.hpp"
#include "uint.hpp"

namespace GameCore::Rules::Religions {

class Instance : public GameCore::Rules::Religions::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bf21f0
    Instance();
    // XP2 declaration 0x2bf21c0
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bf21e0
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bf22b0
    virtual uint GetID() const;
    // XP2 declaration 0x2bf2240
    virtual void Initialize();
    // XP2 declaration 0x2bf2250
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bf2260
    virtual void Uninitialize();
    // XP2 declaration 0x2bf2220
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bf2230
    virtual void Write(::Serialization::OStream & stream);
};

} // namespace GameCore::Rules::Religions
