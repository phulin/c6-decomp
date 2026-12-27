#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class IModifierObject; }

#include "GameCore/FixedPoint.hpp"
#include "GameCore/Message/Signal.hpp"
#include "GameCore/Message/SignalBase/CollectorDefault.hpp"
#include "GameEffects/IModifierCollection.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/Signal.hpp"

namespace GameEffects::Collections {

class SimpleCollection : public GameEffects::IModifierCollection {
    GameEffects::ModifierObjectReference m_Owner;
    GameEffects::Signal m_OnChangedEvent;
    GameCore::Message::Signal<void (std::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > m_OnItemsAddedOrRemovedEvent;
public:
    // XP2 declaration 0x2327030
    SimpleCollection();
    // XP2 declaration 0x24309e0
    // XP2 declaration 0x2430a20
    virtual ~SimpleCollection() = default;
    SimpleCollection(const GameEffects::Collections::SimpleCollection &);
    SimpleCollection(GameEffects::Collections::SimpleCollection &&);
    GameEffects::Collections::SimpleCollection & operator=(const GameEffects::Collections::SimpleCollection &);
    GameEffects::Collections::SimpleCollection & operator=(GameEffects::Collections::SimpleCollection &&);
    // XP2 declaration 0x23270e0
    virtual bool Initialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2327150
    virtual bool IsStreamingCollection() const;
    // XP2 declaration 0x2327160
    virtual bool Items(GameEffects::ModifierObjectReferenceList & items);
    // XP2 declaration 0x2327210
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x2327220
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x2327230
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
    // XP2 declaration 0x2327240
    virtual bool References(const GameEffects::ModifierObjectReference & object) const;
    // XP2 declaration 0x2327270
    virtual void ObjectDestroyed(const GameEffects::ModifierObjectReference & object);
    // XP2 declaration 0x2327280
    virtual GameEffects::Signal & GetOnChanged();
    // XP2 declaration 0x2327290
    virtual GameCore::Message::Signal<void (std::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & GetOnItemsAddedOrRemoved();
    // XP2 declaration 0x2327020
    const GameEffects::ModifierObjectReference & GetOwner() const;
protected:
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList &) = 0;
    // XP2 declaration 0x23272a0
    virtual void AddItem(GameEffects::ModifierObjectReference item);
    // XP2 declaration 0x2327300
    virtual void RemoveItem(GameEffects::ModifierObjectReference item);
    // XP2 declaration 0x2327360
    void Invalidate();
    // XP2 declaration 0x23273b0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
