#pragma once
#include <MoonCore/Core.hpp>
#include <MoonCore/Utility/Version.hpp>
#include <MoonCore/Containers/FixedArray.hpp>
#include <MoonCore/Filesystem/Path.hpp>

#if defined(COMPILER_MSVC)
#   define MA_IMPORT_LIBRARY __declspec(dllimport)
#   define MA_EXPORT_LIBRARY __declspec(dllexport)
#endif

#if defined(MOON_ASSET_BUILD)
#   define MAAPI MA_EXPORT_LIBRARY
#else
#   define MAAPI MA_IMPORT_LIBRARY
#endif

namespace MA
{
    using AssetId     = u128;
    using AssetTypeId = u32;

    struct AssetMetadata
    {
        AssetId     Id;
        AssetTypeId Type;
    };
    
    constexpr MC::StringView AssetFormat = TEXT(".meas");

    MAAPI MOON_NODISCARD MC::Utility::Nullable<AssetMetadata> ReadAssetMetadata(const MC::Filesystem::Path& path) noexcept;
}