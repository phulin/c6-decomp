#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/City/Operations/Build.hpp"
#include "GameCore/OrderTypes.hpp"

namespace GameCore::City {

struct BuildQueueNode : public GameCore::City::Operations::Build::ClassParameters {
    GameCore::OrderTypes eDirective;
    int iFlags;
    // XP2 declaration 0x285ed00
    BuildQueueNode();
    // XP2 declaration 0x28606e0
    GameCore::OrderTypes GetOrderType() const;
    void SetOrderType(GameCore::OrderTypes);
    // XP2 declaration 0x284d180
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x284d190
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x284d1a0
    virtual bool Read(const ::Data::TypedVariantMap & kParameters);
    // XP2 declaration 0x284d200
    virtual bool Write(::Data::TypedVariantMap & kParameters) const;
    // XP2 declaration 0x284d210
    virtual AutoVariableString toString() const;
};

} // namespace GameCore::City
