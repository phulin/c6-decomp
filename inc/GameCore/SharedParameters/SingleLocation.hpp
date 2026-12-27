#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/SharedParameters/Location0.hpp"
#include "uint.hpp"

namespace GameCore::SharedParameters {

struct SingleLocation : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
    // XP2 declaration 0x2d51d20
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d51ce0
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d51d60
    virtual bool Read(const ::Data::TypedVariantMap & kParameters);
    // XP2 declaration 0x2d51df0
    virtual AutoVariableString toString() const;
    // XP2 declaration 0x2d51d80
    static bool Read(const ::Data::TypedVariantMap & kParameters, uint uiXKey, uint uiYKey, GameCore::PlotCoord * pOut);
};

} // namespace GameCore::SharedParameters
