#pragma once

#include "Libraries.hpp"

class FAutoArchive;
class FAutoArchiveHeader;
namespace Serialization { class IStream; }

using aaCreatorFunc = FAutoArchive *(*)(FAutoArchiveHeader &, ::Serialization::IStream &);
