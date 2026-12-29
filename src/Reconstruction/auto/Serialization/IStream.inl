#pragma once
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
namespace Serialization {
inline void IStream::ReadObject(bool& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(uint& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(char& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(uchar& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(word& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(int16& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(int32& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(int64& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(float& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(double& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
