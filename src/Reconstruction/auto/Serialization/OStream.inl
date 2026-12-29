#pragma once
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
namespace Serialization {
}
namespace Serialization {
inline void OStream::WriteObject(const bool& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const uint& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const char& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const uchar& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const word& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const int16& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const int32& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const int64& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const float& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const double& value) {
    Write(&value, sizeof(value));
}
}
