#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Religions {

enum InstanceKind { RELIGIONS = 1682059607, };

} // namespace GameCore::Rules::Religions

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Religions_Shared.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace GameCore::Rules::Religions {
inline uint Instance::GetID() const { return 0x64423157; }
}

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Religions { class Instance; }

namespace GameCore::Rules::Religions {

// XP2 declaration 0x2bf2130
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bf21b0
GameCore::Rules::Religions::Instance & Get();

} // namespace GameCore::Rules::Religions
