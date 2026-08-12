#ifndef QUANTADB_VERSION_HPP
#define QUANTADB_VERSION_HPP

#include <cinttypes>

enum class PreRelease : uint8_t {
    NOTHING,
    ALPHA,
    BETA,
    RC
};

constexpr uint16_t QUANTADB_VERSION_MAJOR = 0;
constexpr uint16_t QUANTADB_VERSION_MINOR = 0;
constexpr uint16_t QUANTADB_VERSION_PATCH = 1;

constexpr PreRelease QUANTADB_VERSION_PRERELEASE = PreRelease::ALPHA;
constexpr uint16_t QUANTADB_VERSION_PRERELEASE_NUMBER = 0;

#endif