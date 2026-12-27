#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Rules/Civilizations/Shared/Instance.hpp"
#include "GameCore/Rules/IInstance.hpp"
#include "uint.hpp"

namespace GameCore::Rules::Civilizations {

class Instance : public GameCore::Rules::Civilizations::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bd8750
    Instance();
    // XP2 declaration 0x2bd8720
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bd8740
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bd8810
    virtual uint GetID() const;
    // XP2 declaration 0x2bd87a0
    virtual void Initialize();
    // XP2 declaration 0x2bd87b0
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bd87c0
    virtual void Uninitialize();
    // XP2 declaration 0x2bd8780
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bd8790
    virtual void Write(::Serialization::OStream & stream);
};

} // namespace GameCore::Rules::Civilizations
