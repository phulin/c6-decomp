#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Control::Factory
namespace GameCore::AI::Control {
class Factory {
public:
    // XP2 declaration 0x201c9a0
    Factory();
    // XP2 declaration 0x201c9b0
    void Initialize();
    // XP2 declaration 0x201c9c0
    GameCore::AI::Control::Handle CreateContract(GameCore::AI::Control::ContractType contractType);
    // XP2 declaration 0x201cc00
    static FAutoArchive * CreateContract(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x201ccb0
    static bool DestroyContract(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x201c950
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x201ca10
    GameCore::AI::Control::Contract * CreateRawContract(GameCore::AI::Control::ContractType contractType);
    GameCore::IDType m_currentContractId;  // offset 0x0
};
}
#endif // XP2 scaffold
