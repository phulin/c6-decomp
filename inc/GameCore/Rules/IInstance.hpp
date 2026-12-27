#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Interfaces/ICore.hpp"
#include "uint.hpp"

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
