#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Techs {

enum InstanceKind { TECHS = -526762180, };

} // namespace GameCore::Rules::Techs

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Techs_Shared.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Rules::Techs {

class Instance : public GameCore::Rules::Techs::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bf2380
    Instance();
    // XP2 declaration 0x2bf2350
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bf2370
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bf2440
    virtual uint GetID() const;
    // XP2 declaration 0x2bf23d0
    virtual void Initialize();
    // XP2 declaration 0x2bf23e0
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bf23f0
    virtual void Uninitialize();
    // XP2 declaration 0x2bf23b0
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bf23c0
    virtual void Write(::Serialization::OStream & stream);
};

} // namespace GameCore::Rules::Techs

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Techs::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Techs {
inline uint Instance::GetID() const { return 0xe09a3f3c; }
}
inline void GameCore::Rules::Techs::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Techs {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
