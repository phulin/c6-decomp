#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Governments {

enum InstanceKind { GOVERNMENTS = -1081117306, };

} // namespace GameCore::Rules::Governments

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Base/Rules_Governments_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Governments::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Governments {
inline uint Instance::GetID() const { return 0xbf8f7586; }
}
inline void GameCore::Rules::Governments::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Governments {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
