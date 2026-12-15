#pragma once

#include "Serialization/GlobalAiStream.hpp"

#include "FAutoArchive.hpp"
#include "XP2/Types.hpp"

namespace GameCore::AI::Control {

enum class ContractType : int {
    CreateUnit = 0, ResearchTech = 1, ResearchCivic = 2, PurchasePlot = 3, DiplomaticAction = 4
};

class Factory {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Factory&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Factory&);
public:
    // XP2 declaration 0x201c950
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    Factory();
    void Initialize();
    GameCore::AI::Control::Handle CreateContract(GameCore::AI::Control::ContractType contractType);
private:
    friend struct Manager;
    GameCore::AI::Control::Contract * CreateRawContract(GameCore::AI::Control::ContractType contractType);
public:
    // XP2 declaration 0x201cc00
    // DWARF: static FAutoArchive * CreateContract(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static ::FAutoArchive * CreateContract(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x201ccb0
    // DWARF: static bool DestroyContract(FAutoArchiveHeader & destroyArchive);
    static bool DestroyContract(::FAutoArchiveHeader & destroyArchive);
private:
    unsigned m_currentContractId;  // 0x0
};

} // namespace GameCore::AI::Control
