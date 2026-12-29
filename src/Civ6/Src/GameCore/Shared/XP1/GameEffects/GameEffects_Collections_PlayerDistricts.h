#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class PlayerDistricts final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnDistrictBuiltEventHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedEventHandle;
public:
    // XP2 declaration 0x239f430
    // XP2 declaration 0x239f4a0
    virtual ~PlayerDistricts();
    // XP2 declaration 0x239f4c0
    static const char * GetTypeName();
    // XP2 declaration 0x239f4d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239f4e0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239f610
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
