#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

namespace GameCore::City::Operations {

using ResultsType = ::Data::TypedVariantMap;

} // namespace GameCore::City::Operations

namespace Data { class TypedVariantMap; }
namespace GameCore::City { class Instance; }
namespace GameCore::City::Operations { class Manager; }
namespace GameCore::City::Operations { struct Operation; }
namespace GameCore::City::Operations { struct Request; }
namespace GameCore::SharedParameters { struct Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City::Operations {

class BaseHandler {
    friend class Manager;
protected:
    GameCore::CityOperationTypes m_eOperationType;
    uint m_uiOperationTypeHash;
public:
    // XP2 declaration 0x2822940
    BaseHandler() noexcept;
    // XP2 declaration 0x2821690
    // XP2 declaration 0x28216a0
    virtual ~BaseHandler() {}
    // XP2 declaration 0x28216b0
    virtual GameCore::CityOperationTypes GetType() const;
    // XP2 declaration 0x28216c0
    virtual uint GetHash() const;
    virtual bool CanStart(const GameCore::City::Instance *, const GameCore::City::Operations::Operation &, bool, GameCore::City::Operations::ResultsType *) const = 0;
    // XP2 declaration 0x28215f0
    virtual void Start(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request & kRequest) = 0;
    // XP2 declaration 0x2821650
    virtual bool MakeRequest(const ::Data::TypedVariantMap & kParameters, GameCore::City::Operations::Request * pkRequest) const;
    virtual bool Write(::Serialization::OStream &, const GameCore::City::Operations::Operation &) const = 0;
    virtual bool Read(::Serialization::IStream &, GameCore::City::Operations::Operation &) = 0;
    // XP2 declaration 0x28216d0
    virtual GameCore::SharedParameters::Instance * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x28216e0
    virtual const GameCore::SharedParameters::Instance * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const = 0;
protected:
    // XP2 declaration 0x28215e0
    virtual void Register(GameCore::CityOperationTypes eRegistration);
};

inline BaseHandler::BaseHandler() noexcept = default;
}
inline uint GameCore::City::Operations::BaseHandler::GetHash() const {
    return m_uiOperationTypeHash;
}
namespace GameCore::City::Operations {
inline GameCore::SharedParameters::Instance * BaseHandler::EditParameters(GameCore::SharedParameters::Instance * p) const {
    return p;
}
}
namespace GameCore::City::Operations {
inline const GameCore::SharedParameters::Instance * BaseHandler::GetParameters(const GameCore::SharedParameters::Instance * p) const {
    return p;
}
}

namespace GameCore::City::Operations {
inline CityOperationTypes BaseHandler::GetType() const {
    return m_eOperationType;
}
}
