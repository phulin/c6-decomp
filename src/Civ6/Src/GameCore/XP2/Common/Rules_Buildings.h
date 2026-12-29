#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Buildings {

enum InstanceKind { BUILDINGS = 560748471, };

} // namespace GameCore::Rules::Buildings

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Base/Rules_Buildings_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Buildings {

class Instance : public GameCore::Rules::Buildings::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bd3f80
    Instance();
    // XP2 declaration 0x2bd3f50
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bd3f70
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bd4040
    virtual uint GetID() const;
    // XP2 declaration 0x2bd3fd0
    virtual void Initialize();
    // XP2 declaration 0x2bd3fe0
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bd3ff0
    virtual void Uninitialize();
    // XP2 declaration 0x2bd3fb0
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bd3fc0
    virtual void Write(::Serialization::OStream & stream);
};

} // namespace GameCore::Rules::Buildings

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace GameCore::Rules::Buildings {
inline uint Instance::GetID() const { return 0x216c57b7; }
}

namespace GameCore::Rules::Buildings { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Buildings {

// XP2 declaration 0x2bd3ec0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd3f40
GameCore::Rules::Buildings::Instance & Get();

} // namespace GameCore::Rules::Buildings
