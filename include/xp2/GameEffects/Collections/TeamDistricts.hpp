#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class TeamDistricts : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x23a0230
    // XP2 declaration 0x23a02a0
    virtual ~TeamDistricts();
    // XP2 declaration 0x23a02c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a02d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23a02e0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x23a04f0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x23a0630
    void OnDistrictConstructedOrDestroyed();
public:
    // XP2 declaration 0x2570d90
    TeamDistricts();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictConstructed;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictDestroyed;  // 0x68
};

} // namespace xp2::GameEffects::Collections
