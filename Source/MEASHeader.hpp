#pragma once
#include <MoonCore/Core.hpp>
#include <MoonCore/Containers/FixedArray.hpp>

#include "Assets.hpp"

namespace MA
{
    struct FourCC
    {
        constexpr FourCC() noexcept = default;
        constexpr FourCC(char8 a, char8 b, char8 c, char8 d) noexcept
        {
            Integer = static_cast<u32>(static_cast<u8>(a))        | (static_cast<u32>(static_cast<u8>(b)) << 8)
                   | (static_cast<u32>(static_cast<u8>(c)) << 16) | (static_cast<u32>(static_cast<u8>(d)) << 24);
        }
        constexpr FourCC(const FourCC&) noexcept = default;
        constexpr FourCC(FourCC&&) noexcept = default;
        constexpr ~FourCC() noexcept = default;
        constexpr FourCC& operator=(const FourCC&) noexcept = default;
        constexpr FourCC& operator=(FourCC&&) noexcept = default;

        constexpr bool operator==(const FourCC& other) const noexcept { return Integer == other.Integer; }

        u32 Integer;
    };

    inline constexpr FourCC BigEndianFourCC = { 'M', 'E', 'A', 'S' };
    inline constexpr FourCC LittleEndianFourCC = { 'S', 'A', 'E', 'M' };

    using HeaderVersion = MC::Version;

    inline static constexpr HeaderVersion HEADER_VERSION = { 0, 0, 0 };

    struct alignas(sizeof(i128)) AssetHeader
    {
        FourCC Magic;
        MC::Version HeaderVersion;
        AssetTypeId TypeId;

        AssetId AssetId;
    };
}
