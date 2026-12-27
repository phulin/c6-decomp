#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Rules/Governments/Shared/Instance.hpp"
#include "GameCore/Rules/IInstance.hpp"
#include "uint.hpp"

namespace GameCore::Rules::Governments {

class Instance : public GameCore::Rules::Governments::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bea760
    Instance();
    // XP2 declaration 0x2bea730
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bea750
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bea820
    virtual uint GetID() const;
    // XP2 declaration 0x2bea7b0
    virtual void Initialize();
    // XP2 declaration 0x2bea7c0
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bea7d0
    virtual void Uninitialize();
    // XP2 declaration 0x2bea790
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bea7a0
    virtual void Write(::Serialization::OStream & stream);
};

} // namespace GameCore::Rules::Governments
