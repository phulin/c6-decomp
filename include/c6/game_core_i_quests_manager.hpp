#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IQuestsManager1
namespace GameCore::Interfaces {
class IQuestsManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c92af0
    IQuestsManager1();
    // XP2 declaration 0x2c92b10
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool HasActiveQuestFromPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) = 0;  // virtual slot 2
    // No separate body
    virtual void FillCache(GameCore::QuestsManager::Reflection::Constants1 *) = 0;  // virtual slot 3
    // No separate body
    virtual void FillCache(GameCore::QuestsManager::Reflection::Variants1 *, bool) = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold
