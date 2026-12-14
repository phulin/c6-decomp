#pragma once

#include "c6/auto_archive.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI::Control {

class Factory {
public:
    // XP2 declaration 0x201c950
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    Factory();
    void Initialize();
    GameCore::AI::Control::Handle CreateContract(GameCore::AI::Control::ContractType contractType);
private:
    GameCore::AI::Control::Contract * CreateRawContract(GameCore::AI::Control::ContractType contractType);
public:
    // XP2 declaration 0x201cc00
    // DWARF: static FAutoArchive * CreateContract(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static ::c6::FAutoArchive * CreateContract(::c6::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x201ccb0
    // DWARF: static bool DestroyContract(FAutoArchiveHeader & destroyArchive);
    static bool DestroyContract(::c6::FAutoArchiveHeader & destroyArchive);
private:
    unsigned m_currentContractId;  // 0x0
};

} // namespace GameCore::AI::Control
