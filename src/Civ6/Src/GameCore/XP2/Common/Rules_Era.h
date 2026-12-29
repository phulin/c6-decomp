#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Era {

enum InstanceKind { ERA = -4643050, };

} // namespace GameCore::Rules::Era

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Era {

class Instance : public GameCore::Rules::Era::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2be6120
    Instance();
    // XP2 declaration 0x2be60f0
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2be6110
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2be61e0
    virtual uint GetID() const;
    // XP2 declaration 0x2be6170
    virtual void Initialize();
    // XP2 declaration 0x2be6180
    virtual void InitializePostLoad();
    // XP2 declaration 0x2be6190
    virtual void Uninitialize();
    // XP2 declaration 0x2be6150
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2be6160
    virtual void Write(::Serialization::OStream & stream);
};

} // namespace GameCore::Rules::Era

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace GameCore::Rules::Era {
inline uint Instance::GetID() const { return 0xffb92716; }
}

namespace GameCore::Rules::Era { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Era {

// XP2 declaration 0x2be6060
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2be60e0
GameCore::Rules::Era::Instance & Get();

} // namespace GameCore::Rules::Era
