#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class AllCapturedCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnCityConqueredEventHandle;
public:
    // XP2 declaration 0x233e560
    // XP2 declaration 0x233e5c0
    virtual ~AllCapturedCities();
    // XP2 declaration 0x233e5e0
    static const char * GetTypeName();
    // XP2 declaration 0x233e5f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x233e600
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x233e610
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x233e620
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x233e6e0
    void OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
};

} // namespace GameEffects::Collections
