#include "FixedPointT.inl"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "Serialization/AutoVariable.inl"
#include "au/Serialization/ContractInstances.cpp.h"

// Linux XP2 RVA 0x20192e0
template Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract> const&);
// Linux XP2 RVA 0x200e570
template Serialization::OStream& operator<< <GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>(Serialization::OStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract> const&);
// Linux XP2 RVA 0x2019280
template Serialization::OStream& operator<< <GameCore::PlayerTypes, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract> const&);
// Linux XP2 RVA 0x2019260
template Serialization::OStream& operator<< <GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract> const&);
// Linux XP2 RVA 0x200ded0
template Serialization::OStream& operator<< <GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>(Serialization::OStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract> const&);
// Linux XP2 RVA 0x200e3e0
template Serialization::OStream& operator<< <GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>(Serialization::OStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract> const&);
// Linux XP2 RVA 0x200df10
template Serialization::OStream& operator<< <bool, GameCore::AI::Control::UnitRequestContract>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract> const&);
// Linux XP2 RVA 0x20192a0
template Serialization::OStream& operator<< <int, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<int, GameCore::AI::Control::Contract> const&);
// Linux XP2 RVA 0x200def0
template Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::UnitRequestContract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract> const&);
// Linux XP2 RVA 0x200e230
template Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::TechResearchContract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract> const&);
// Linux XP2 RVA 0x20192c0
template Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::Contract> const&);
// Linux XP2 RVA 0x2019240
template Serialization::IStream& operator>><FixedPointT<8u>, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>&);
// Linux XP2 RVA 0x200e4f0
template Serialization::IStream& operator>><GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>(Serialization::IStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>&);
// Linux XP2 RVA 0x20191b0
template Serialization::IStream& operator>><GameCore::PlayerTypes, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract>&);
// Linux XP2 RVA 0x200e550
template Serialization::IStream& operator>><GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>(Serialization::IStream&, FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>&);
// Linux XP2 RVA 0x2019190
template Serialization::IStream& operator>><GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>&);
// Linux XP2 RVA 0x200de40
template Serialization::IStream& operator>><GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>(Serialization::IStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>&);
// Linux XP2 RVA 0x200e3c0
template Serialization::IStream& operator>><GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>(Serialization::IStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>&);
// Linux XP2 RVA 0x200e1c0
template Serialization::IStream& operator>><GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&);
// Linux XP2 RVA 0x200de80
template Serialization::IStream& operator>><bool, GameCore::AI::Control::UnitRequestContract>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract>&);
// Linux XP2 RVA 0x20191d0
template Serialization::IStream& operator>><int, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<int, GameCore::AI::Control::Contract>&);
// Linux XP2 RVA 0x200de60
template Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::UnitRequestContract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>&);
// Linux XP2 RVA 0x200e1e0
template Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract>&);
// Linux XP2 RVA 0x2019220
template Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::Contract>&);
