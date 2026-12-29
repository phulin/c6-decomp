#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class TeamDistricts final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnDistrictConstructed;
    GameCore::Message::Handle m_OnDistrictDestroyed;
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
};

} // namespace GameEffects::Collections
