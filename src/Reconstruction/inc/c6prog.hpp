#pragma once
#include "Reconstruction/inc/c6defs.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
namespace GameCore::AI::Control { Serialization::OStream& operator<<(Serialization::OStream&, const Contract::ContractProgress&); Serialization::IStream& operator>>(Serialization::IStream&, Contract::ContractProgress&); }
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
namespace Data { Serialization::IStream& operator>>(Serialization::IStream&, VariantMap&); Serialization::OStream& operator<<(Serialization::OStream&, const VariantMap&); }
