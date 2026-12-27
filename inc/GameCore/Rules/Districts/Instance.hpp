#pragma once

#include "Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Rules/Districts/Shared/Instance.hpp"
#include "GameCore/Rules/IInstance.hpp"
#include "uint.hpp"

namespace GameCore::Rules::Districts {

class Instance : public GameCore::Rules::Districts::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2be2c50
    Instance();
    // XP2 declaration 0x2be2c20
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2be2c40
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2be2d70
    virtual uint GetID() const;
    // XP2 declaration 0x2be2ca0
    virtual void Initialize();
    // XP2 declaration 0x2be2cb0
    virtual void InitializePostLoad();
    // XP2 declaration 0x2be2cc0
    virtual void Uninitialize();
    // XP2 declaration 0x2be2c80
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2be2c90
    virtual void Write(::Serialization::OStream & stream);
    // XP2 declaration 0x2be2cf0
    bool IsActive(const GameCore::District::Instance * district);
    // XP2 declaration 0x2be2d20
    bool IsFunctioning(const GameCore::District::Instance * district);
};

} // namespace GameCore::Rules::Districts
