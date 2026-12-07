#include "Assets.hpp"
#include "MEASHeader.hpp"
#include <MoonCore/Filesystem/File.hpp>
#include <MoonCore/Logging/Logger.hpp>

#include "MoonCore/Filesystem/Path.hpp"

namespace MA
{
    enum class ValidationError : u8
    {
        Success,
        WrongEndianness,
        NotAnAsset,
        OutdatedFormat,
        Count
    };

    static constexpr MC::StringView ToString(ValidationError e) noexcept
    {
        switch (e)
        {
            case ValidationError::Success: return "Success";
            case ValidationError::WrongEndianness: return "WrongEndianness";
            case ValidationError::NotAnAsset: return "NotAnAsset";
            case ValidationError::OutdatedFormat: return "OutdatedFormat";
            case ValidationError::Count: return "Count";
            default: return "unknown";
        }
    }

    static constexpr ValidationError ValidateHeader(const AssetHeader& header) noexcept
    {
        if (header.Magic == LittleEndianFourCC) return ValidationError::WrongEndianness;
        if (header.Magic != BigEndianFourCC) return ValidationError::NotAnAsset;
        if (header.HeaderVersion != HEADER_VERSION) return ValidationError::OutdatedFormat;
        return ValidationError::Success;
    }

    MC::Utility::Nullable<AssetMetadata> ReadAssetMetadata(const MC::Filesystem::Path& path) noexcept
    {
        MC::Filesystem::File assetFile(path, MC::Filesystem::Enums::ReadMode::Read);
        if (!assetFile.IsOpened()) return MC::Utility::Null;

        AssetHeader header;
        MC::Memory::ByteSpan data = MC::Memory::AsWritableBytes(header);
        if (!assetFile.Read(data))
        {
            MC::Logging::Logger::Error(MC::Logging::Logger::Module::Client, "Failed to read asset file {0}! File error: {1:d}", 
                path, static_cast<i32>(assetFile.GetFileLastError()));
            return MC::Utility::Null;
        }

        auto result = ValidateHeader(header);
        if (result != ValidationError::Success)
        {
            MC::Logging::Logger::Error(MC::Logging::Logger::Module::Client, "Failed to read asset file {0}! Asset header is corrupt, error code: {1}",
                path, ToString(result));
            return MC::Utility::Null;
        }

        return AssetMetadata{ .Id = header.AssetId, .Type = header.TypeId };
    }
}
