#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Districts {

enum InstanceKind { DISTRICTS = -740361780, };

} // namespace GameCore::Rules::Districts

namespace GameCore::District { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Base/Rules_Districts_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

inline uint Instance::GetID() const { return 0xd3def9cc; }
}

namespace GameCore::Rules::Districts { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Districts {

// XP2 declaration 0x2be2b90
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2be2c10
GameCore::Rules::Districts::Instance & Get();

} // namespace GameCore::Rules::Districts
