#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

class FAutoArchive;
class FAutoArchiveHeader;
namespace Serialization { class IStream; }

// The host owns the factory. XP2 calls the first two entries of the Civ6
// vtable at 0x53cc430 from 0x290cfc0 and 0x290c5d0 respectively.
class FAutoArchiveFactory {
public:
    using Create = FAutoArchive* (*)(FAutoArchiveHeader&, Serialization::IStream&);
    using Destroy = bool (*)(FAutoArchiveHeader&);

    virtual void RegisterAutoArchiveType(AutoVariableString, Create, Destroy) = 0;
    virtual void UnRegisterAutoArchiveType(AutoVariableString) = 0;
    virtual ~FAutoArchiveFactory();
};
