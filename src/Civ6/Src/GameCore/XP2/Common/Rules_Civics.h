#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Civics {

enum InstanceKind { CIVICS = 705291807, };

} // namespace GameCore::Rules::Civics

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Base/Rules_Civics_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace GameCore::Rules::Civics {
inline uint Instance::GetID() const { return 0x2a09e61f; }
}

namespace GameCore::Rules::Civics { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Civics {

// XP2 declaration 0x2bd8500
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd8580
GameCore::Rules::Civics::Instance & Get();

} // namespace GameCore::Rules::Civics
