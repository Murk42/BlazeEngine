#include "pch.h"
#include "BlazeEngine/Core/Time/FileTimePoint.h"
#include <chrono>
#include <format>
#include <string>

#ifdef BLAZE_PLATFORM_WINDOWS
#include "BlazeEngine/Core/Platform/Windows.h"
#endif

namespace Blaze
{
	FileTimePoint::FileTimePoint()
		: value(0)
	{
		FILETIME fileTime;
		GetSystemTimePreciseAsFileTime(&fileTime);

		ULARGE_INTEGER uli;
		uli.LowPart = fileTime.dwLowDateTime;
		uli.HighPart = fileTime.dwHighDateTime;

		value = uli.QuadPart;

	}
	uint64 FileTimePoint::GetTicks() const
	{
		return value;
	}
	FileTimePoint& FileTimePoint::SetTicks(uint64 tick)
	{
		value = tick;
		return *this;
	}
	String FileTimePoint::Format(StringView specifiers) const
	{
		using namespace std::chrono;

		try
		{
			// On MSVC, file_clock has the same epoch (1601-01-01 UTC) and tick period (100ns) as FILETIME
			file_clock::time_point fileTime{ file_clock::duration{ static_cast<file_clock::rep>(value) } };
			zoned_time zonedTime{ current_zone(), clock_cast<system_clock>(fileTime) };
			auto formatArgs = std::make_format_args(zonedTime);

			// Literal '{' and '}' aren't allowed inside a chrono format spec, so the
			// specifiers are formatted in segments split on braces, and braces are copied as-is.
			std::string result;
			std::string formatString;
			const char* it = specifiers.Ptr();
			const char* end = it + specifiers.Count();

			while (it != end)
			{
				const char* segmentEnd = it;
				while (segmentEnd != end && *segmentEnd != '{' && *segmentEnd != '}')
					++segmentEnd;

				if (segmentEnd != it)
				{
					formatString.assign("{:");
					formatString.append(it, segmentEnd);
					formatString.push_back('}');
					std::vformat_to(std::back_inserter(result), formatString, formatArgs);
				}

				if (segmentEnd != end)
				{
					result.push_back(*segmentEnd);
					++segmentEnd;
				}

				it = segmentEnd;
			}

			return {result.data(), result.size()};
		}
		catch (const std::format_error&)
		{
			Debug::Logger::LogError("BlazeEngineCore", "Invalid format specifiers passed to FileTimePoint::Format");
		}
		catch (const std::runtime_error&)
		{
			Debug::Logger::LogError("BlazeEngineCore", "Failed to determine the current time zone in FileTimePoint::Format");
		}

		return {};
	}
	FileTimePoint FileTimePoint::FromTicks(uint64 ticks)
	{
		return { ticks };
	}
	FileTimePoint::FileTimePoint(uint64 ticks)
		: value(ticks)
	{
	}
}
