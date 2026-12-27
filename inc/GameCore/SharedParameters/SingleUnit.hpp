#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class UnitID; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/SharedParameters/Unit0.hpp"
#include "uint.hpp"

namespace GameCore::SharedParameters {

struct SingleUnit : public GameCore::SharedParameters::Unit0, public GameCore::SharedParameters::Instance {
    // XP2 declaration 0x2d51e90
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d51e50
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d51fb0
    virtual bool Read(const ::Data::TypedVariantMap & kParameters);
    // XP2 declaration 0x2d51f40
    virtual AutoVariableString toString() const;
    // XP2 declaration 0x2d51ed0
    static bool Read(const ::Data::TypedVariantMap & kParameters, uint uiPlayerKey, uint uiIDKey, GameCore::Player::UnitID * pkOut);
};

} // namespace GameCore::SharedParameters
