#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Action/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Action {

class SetEmbassy : public GameCore::Diplomacy::Action::Instance {
protected:
    // XP2 declaration 0x290f3b0
    SetEmbassy(GameCore::Diplomacy::Action::Types::Type eType);
public:
    // XP2 declaration 0x290f3d0
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    virtual void ToVariants(xp2::Type<"Data::TypedVariantMap"> & kMap) const;
    // XP2 declaration 0x290f400
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    virtual void FromVariants(const xp2::Type<"Data::TypedVariantMap"> & kMap);
    // XP2 declaration 0x290f6b0
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290f7e0
    virtual ~SetEmbassy();
private:
    bool m_bState;  // 0x28
};

} // namespace xp2::GameCore::Diplomacy::Action
