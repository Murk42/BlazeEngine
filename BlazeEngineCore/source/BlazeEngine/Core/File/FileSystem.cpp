#include "pch.h"
#include "BlazeEngine/Core/File/FileSystem.h"
#include "BlazeEngine/Core/Debug/Logger.h"
#include "BlazeEngine/Core/Time/TimeInterval.h"
#include <filesystem>

#ifndef BLAZE_COMPILER_MSVC
// GetLastWriteTime/SetLastWriteTime copy file_clock ticks directly into FileTimePoint, which relies on
// MSVC's file_clock sharing the FILETIME epoch (1601-01-01 UTC) and 100ns tick period
#error "FileSystem last write time conversion is only implemented for MSVC"
#endif

namespace Blaze
{
    static Path ToPath(const std::filesystem::path& path)
    {
        auto string = path.u8string();
        return u8String(string.data(), string.size());
    }
    static std::filesystem::path ToPath(const Path& path)
    {
        auto string = path.GetString();
        return std::filesystem::path(std::u8string_view((char8_t*)string.Ptr(), string.Count()));
    }

    namespace FileSystem
    {
        Path GetCurrentPath()
        {
            return ToPath(std::filesystem::current_path());
        }
        void CreateDirectory(const Path& path)
        {
            std::error_code ec;
            std::filesystem::create_directory(ToPath(path), ec);
            if (ec)
            {
                auto message = ec.message();
                BLAZE_LOG_ERROR("std::filesystem::create_directory given an path \"{}\" returned a error: \"{}\"", path.GetString(), StringView(message.data(), message.size()) + "\"");
                return;
            }
        }
        void CreateDirectoryRecursive(const Path& path)
        {
            std::error_code ec;
            std::filesystem::create_directories(ToPath(path), ec);
            if (ec)
            {
                auto message = ec.message();
                BLAZE_LOG_ERROR("std::filesystem::create_directory given an path \"{}\" returned a error: \"{}\"", path.GetString(), StringView(message.data(), message.size()) + "\"");
                return;
            }
        }
        void DeleteFile(const Path& path)
        {
            std::error_code ec;
            std::filesystem::remove(ToPath(path), ec);
            if (ec)
            {
                auto message = ec.message();
                BLAZE_LOG_ERROR("std::filesystem::remove given an path \"{}\" returned a error: \"{}\"", path.GetString(), StringView(message.data(), message.size()) + "\"");
                return;
            }
        }
        void ResizeFile(const Path& path, uintMem newSize)
        {
            std::error_code ec;
            std::filesystem::resize_file(ToPath(path), newSize, ec);
            if (ec)
            {
                auto message = ec.message();
                BLAZE_LOG_ERROR("std::filesystem::resize_file given an path \"{}\" returned a error: \"{}\"", path.GetString(), StringView(message.data(), message.size()) + "\"");
                return;
            }
        }
        uintMem FileSize(const Path& path)
        {
            std::error_code ec;
            uintMem size = std::filesystem::file_size(ToPath(path), ec);
            if (ec)
            {
                auto message = ec.message();
                BLAZE_LOG_ERROR("std::filesystem::file_size given an path \"{}\" returned a error: \"{}\"", path.GetString(), StringView(message.data(), message.size()) + "\"");
                return 0;
            }
            return size;
        }

        void DeleteDirectory(const Path& path)
        {
            std::error_code ec;
            std::filesystem::remove_all(ToPath(path), ec);
            if (ec)
            {
                auto message = ec.message();
                BLAZE_LOG_ERROR("std::filesystem::remove_all given an path \"{}\" returned a error: \"{}\"", path.GetString(), StringView(message.data(), message.size()) + "\"");
                return;
            }
        }

        void CopyContents(const Path& dst, const Path& src)
        {
            std::error_code ec;
            std::filesystem::copy_file(ToPath(src), ToPath(dst), ec);
            if (ec)
            {
                auto message = ec.message();
                BLAZE_LOG_ERROR("std::filesystem::copy_file given path \"{}\" as source and \"{}\" as destination returned a error : \"{}\"", src, dst, StringView(message.data(), message.size()));
                return;
            }
        }
        void Copy(const Path& dst, const Path& src, CopyFlags flags)
        {
            std::error_code ec;
            std::filesystem::copy(ToPath(src), ToPath(dst), ec);
            if (ec)
            {
                auto message = ec.message();
                BLAZE_LOG_ERROR("std::filesystem::copy given path \"{}\" as source and \"{}\" as destination returned a error : \"{}\"", src, dst, StringView(message.data(), message.size()));
                return;
            }
        }
        FileTimePoint GetLastWriteTime(const Path& path)
        {
            std::error_code ec;
            auto tp = std::filesystem::last_write_time(ToPath(path), ec);
            if (ec)
            {
                auto message = ec.message();
                BLAZE_LOG_ERROR("std::filesystem::last_write_time given path \"{}\" returned a error: \"{}\"", path, StringView(message.data(), message.size()));
                return FileTimePoint::FromTicks(0);
            }

            // On MSVC, file_clock has the same epoch (1601-01-01 UTC) and tick period (100ns) as FILETIME
            static_assert(std::is_same_v<std::filesystem::file_time_type::period, std::ratio<1, 10'000'000>>, "file_clock tick period is expected to be 100ns");
            return FileTimePoint::FromTicks(static_cast<uint64>(tp.time_since_epoch().count()));
        }
        void SetLastWriteTime(const Path& path, const FileTimePoint& timePoint)
        {
            using FileTime = std::filesystem::file_time_type;
            FileTime tp{ FileTime::duration{ static_cast<FileTime::rep>(timePoint.GetTicks()) } };

            std::error_code ec;
            std::filesystem::last_write_time(ToPath(path), tp, ec);
            if (ec)
            {
                auto message = ec.message();
                BLAZE_LOG_ERROR("std::filesystem::last_write_time given path \"{}\" returned a error: \"{}\"", path, StringView(message.data(), message.size()));
                return;
            }
        }
    }
}