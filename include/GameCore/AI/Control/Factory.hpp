#pragma once

#include "c6/auto_archive.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI::Control {

class Factory {
public:
    // XP2 declaration 0x201c950
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x201c9a0
    Factory();
    // XP2 declaration 0x201c9b0
    void Initialize();
    // XP2 declaration 0x201c9c0
    GameCore::AI::Control::Handle CreateContract(GameCore::AI::Control::ContractType contractType);
private:
    // XP2 declaration 0x201ca10
    GameCore::AI::Control::Contract * CreateRawContract(GameCore::AI::Control::ContractType contractType);
public:
    // XP2 declaration 0x201cc00
    // DWARF: static FAutoArchive * CreateContract(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static ::c6::FAutoArchive * CreateContract(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x201ccb0
    // DWARF: static bool DestroyContract(FAutoArchiveHeader & destroyArchive);
    static bool DestroyContract(xp2::Type<"FAutoArchiveHeader"> & destroyArchive);
private:
    GameCore::IDType m_currentContractId;  // 0x0
};

} // namespace GameCore::AI::Control
