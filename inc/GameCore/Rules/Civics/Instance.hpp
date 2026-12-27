#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Rules/Civics/Shared/Instance.hpp"
#include "GameCore/Rules/IInstance.hpp"
#include "uint.hpp"

namespace GameCore::Rules::Civics {

class Instance : public GameCore::Rules::Civics::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bd85c0
    Instance();
    // XP2 declaration 0x2bd8590
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bd85b0
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bd8680
    virtual uint GetID() const;
    // XP2 declaration 0x2bd8610
    virtual void Initialize();
    // XP2 declaration 0x2bd8620
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bd8630
    virtual void Uninitialize();
    // XP2 declaration 0x2bd85f0
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bd8600
    virtual void Write(::Serialization::OStream & stream);
};

} // namespace GameCore::Rules::Civics
