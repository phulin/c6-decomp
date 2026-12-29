#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class Owner final : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2326fa0
    static const char * GetTypeName();
    // XP2 declaration 0x2326fb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2326fc0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
};

} // namespace GameEffects::Collections
