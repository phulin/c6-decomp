#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Rules {

class IInstance : public GameCore::Interfaces::ICore {
public:
    virtual uint GetID() const = 0;
    virtual void Initialize() = 0;
    // XP2 declaration 0x2bd3e00
    virtual void InitializePostLoad();
    virtual void Uninitialize() = 0;
    virtual void Read(::Serialization::IStream &) = 0;
    virtual void Write(::Serialization::OStream &) = 0;
};

} // namespace GameCore::Rules

inline void GameCore::Rules::IInstance::InitializePostLoad() {
}
