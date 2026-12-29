#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Civilizations {

enum InstanceKind { CIVILIZATIONS = 782656021, };

} // namespace GameCore::Rules::Civilizations

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Base/Rules_Civilizations_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace GameCore::Rules::Civilizations {
inline uint Instance::GetID() const { return 0x2ea66215; }
}

namespace GameCore::Rules::Civilizations { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Civilizations {

// XP2 declaration 0x2bd8690
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd8710
GameCore::Rules::Civilizations::Instance & Get();

} // namespace GameCore::Rules::Civilizations
