#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierCollection.hpp"

namespace xp2::GameEffects::Collections {

class SimpleCollection : public GameEffects::IModifierCollection {
public:
    // XP2 declaration 0x2327210
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x2327220
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x2327230
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x24309e0
    // XP2 declaration 0x2430a20
    virtual ~SimpleCollection();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x18
    GameEffects::Signal m_OnChangedEvent;  // 0x28
    xp2::Type<"GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> m_OnItemsAddedOrRemovedEvent;  // 0x40
};

} // namespace xp2::GameEffects::Collections
