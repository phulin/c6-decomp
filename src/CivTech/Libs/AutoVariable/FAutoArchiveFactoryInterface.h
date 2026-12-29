#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class FAutoArchive;
class FAutoArchiveHeader;
namespace Serialization { class IStream; }

using aaCreatorFunc = FAutoArchive *(*)(FAutoArchiveHeader &, ::Serialization::IStream &);

class FAutoArchiveHeader;

using aaDestructorFunc = bool (*)(FAutoArchiveHeader &);
