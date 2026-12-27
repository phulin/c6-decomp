#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class IModifierObject; }

#include "GameCore/FixedPoint.hpp"
#include "GameCore/Message/Signal.hpp"
#include "GameCore/Message/SignalBase/CollectorDefault.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/Signal.hpp"

namespace GameEffects {

class IModifierCollection : public std::enable_shared_from_this<GameEffects::IModifierCollection> {
public:
    virtual bool Initialize(const GameEffects::CollectionParameters &) = 0;
    virtual bool IsStreamingCollection() const = 0;
    virtual bool Items(GameEffects::ModifierObjectReferenceList &) = 0;
    virtual GameEffects::Signal & GetOnChanged() = 0;
    virtual GameCore::Message::Signal<void (std::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & GetOnItemsAddedOrRemoved() = 0;
    virtual void PushTextArguments(GameEffects::LocalizedString &) const = 0;
    virtual bool GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const = 0;
    virtual bool GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const = 0;
    virtual bool References(const GameEffects::ModifierObjectReference &) const = 0;
    virtual void ObjectDestroyed(const GameEffects::ModifierObjectReference &) = 0;
};

} // namespace GameEffects
